# We compile our own version of QT because Vicinae makes usage of newer QT features.
# Note that we don't link to QT statically, the main goal of this is so that the AppImage can be bundled with these QT
# shared libraries.

# Note: In order for linuxqtdeploy to work, the docker environment needs to be passed the fuse device.
# Typically done like so: docker run --cap-add SYS_ADMIN --device /dev/fuse <image_name>

FROM ubuntu:22.04 as base-builder

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get -y update &&	\
	apt-get -y upgrade && 	\
    apt-get -y install 		\
    build-essential			\
    ninja-build				\
    cmake					\
    git						\
    perl					\
    python3					\
    libwayland-dev			\
    libssl-dev				\
    libgl1-mesa-dev			\
    '^libxcb.*-dev'			\
    libx11-xcb-dev			\
    libglu1-mesa-dev		\
    libxrender-dev			\
    libxi-dev				\
    libxkbcommon-dev		\
    libxkbcommon-x11-dev	\
    libfontconfig1-dev		\
    libfreetype6-dev		\
    libglib2.0-dev			\
    libx11-dev				\
    libxext-dev				\
    libxfixes-dev			\
    libxi-dev				\
    libxrender-dev			\
    libxcb1-dev				\
    libxcb-cursor-dev		\
    libxcb-glx0-dev			\
    libxcb-keysyms1-dev		\
    libxcb-image0-dev		\
    libxcb-shm0-dev			\
    libxcb-icccm4-dev		\
    libxcb-sync-dev			\
    libxcb-xfixes0-dev		\
    libxcb-shape0-dev		\
    libxcb-randr0-dev		\
    libxcb-render-util0-dev \
    libxcb-xinerama0-dev	\
    libxcb-xkb-dev			\
    libpulse-dev			\
    pkg-config				\
	wget

FROM base-builder AS gcc-builder

RUN wget 'https://ftp.fu-berlin.de/unix/languages/gcc/releases/gcc-15.2.0/gcc-15.2.0.tar.gz' \
    && tar xzf gcc-15.2.0.tar.gz \
    && rm gcc-15.2.0.tar.gz

WORKDIR /gcc-15.2.0
RUN ./contrib/download_prerequisites \
    && mkdir build \
    && cd build \
    && ../configure \
        --prefix=/opt/gcc \
        --disable-multilib \
        --enable-languages=c,c++ \
        --disable-bootstrap \
        --disable-libstdcxx-pch \
        --enable-default-pie \
    && make -j$(nproc) \
    && make install \
    && cd / \
    && rm -rf /gcc-15.2.0


# Build QT
FROM gcc-builder AS qt-builder

ENV PATH="/opt/gcc/bin:${PATH}"
ENV LD_LIBRARY_PATH="/opt/gcc/lib64:${PATH}"
ENV CC=/opt/gcc/bin/gcc
ENV CXX=/opt/gcc/bin/g++
ARG QT_VERSION=6.10.1
ARG INSTALL_DIR=/usr/local

# Ubuntu 22.04's libfreetype6-dev is 2.11.1. Qt only compiles its COLRv1
# painter (QFONTENGINE_FT_SUPPORT_COLRV1) when the FreeType headers are
# >= 2.13. Build a shared 2.13.3 with the optional decompressors disabled so
# this stage needs no extra dev packages. mkappimage.sh bundles the library;
# linuxdeploy's excludelist would otherwise leave the host's 2.11.1.
RUN git clone --depth 1 --branch VER-2-13-3 https://gitlab.freedesktop.org/freetype/freetype.git /freetype \
	&& cmake -S /freetype -B /freetype/build \
		-DCMAKE_BUILD_TYPE=Release \
		-DBUILD_SHARED_LIBS=ON \
		-DCMAKE_INSTALL_PREFIX=/opt/freetype \
		-DCMAKE_INSTALL_LIBDIR=lib \
		-DFT_DISABLE_HARFBUZZ=ON \
		-DFT_DISABLE_PNG=ON \
		-DFT_DISABLE_BROTLI=ON \
		-DFT_DISABLE_BZIP2=ON \
		-DFT_DISABLE_ZLIB=ON \
	&& cmake --build /freetype/build --parallel "$(nproc)" \
	&& cmake --install /freetype/build \
	&& test -f /opt/freetype/lib/pkgconfig/freetype2.pc \
	&& test -e /opt/freetype/lib/libfreetype.so.6 \
	&& rm -rf /freetype

RUN git clone --branch v${QT_VERSION} https://code.qt.io/qt/qt5.git /qt6
WORKDIR /qt6

RUN perl init-repository --module-subset=qtbase,qtsvg,qtwayland,qtdeclarative,qttools,qtmultimedia

# -feature-glib is needed for qtkeychain libsecret backend to not timeout
# no-direct-extern-access: Qt exports its data with protected visibility and
# propagates -mno-direct-extern-access to consumers via Qt6::Platform, so
# executables can never take copy relocations on Qt globals (which Qt binds
# locally and never interposes — the #1841 startup crash). The linker rejects
# any violation at build time. x86_64 only: aarch64 GCC lacks the flag and
# doesn't need it (-fPIE already uses GOT access for extern data there).
# Move the distro freetype2.pc aside for this configure only. pkg-config
# would otherwise keep FreeType 2.11.1 even with Freetype_ROOT set.
RUN distro_pc="$(pkg-config --variable=pcfiledir freetype2)/freetype2.pc" \
	&& mv "$distro_pc" "${distro_pc}.aside" \
	&& PKG_CONFIG_PATH=/opt/freetype/lib/pkgconfig \
	./configure					\
    -release					\
    -ltcg						\
    -reduce-exports				\
    $([ "$(uname -m)" = "x86_64" ] && echo "-feature-no_direct_extern_access" || true) \
    -prefix ${INSTALL_DIR}		\
    -xcb						\
    -feature-glib				\
    -feature-wayland-client		\
    -no-feature-wayland-server	\
    -feature-sql				\
    -feature-sql-sqlite			\
    -no-sql-mysql				\
    -no-sql-psql				\
    -no-sql-odbc				\
    -skip qtlanguageserver		\
    -D Freetype_ROOT=/opt/freetype \
	&& mv "${distro_pc}.aside" "$distro_pc"

RUN cmake --build . --parallel $(nproc) \
    && cmake --install . \
    && cd / \
    && rm -rf /qt6

# COLRv1 support is a compile-time FreeType version check. Refuse a libQt6Gui
# that lacks it, and drop any /opt/freetype RPATH/RUNPATH entry: that prefix
# exists only in this builder, not on user machines. Keep $ORIGIN entries.
RUN set -eu; \
	apt-get update && apt-get install -y patchelf; \
	qtgui=$(find "${INSTALL_DIR}" -name 'libQt6Gui.so.6' | head -n 1); \
	if [ -z "$qtgui" ]; then echo "libQt6Gui.so.6 not found under ${INSTALL_DIR}" >&2; exit 1; fi; \
	qtgui=$(readlink -f "$qtgui"); \
	if ! nm -D "$qtgui" | grep -F -q loadColrv1Glyph; then \
		echo "libQt6Gui does not export loadColrv1Glyph" >&2; \
		exit 1; \
	fi; \
	if ! strings "$qtgui" | grep -F -q 'qt.text.font.colrv1'; then \
		echo "libQt6Gui is missing qt.text.font.colrv1" >&2; \
		exit 1; \
	fi; \
	old_rpath=$(patchelf --print-rpath "$qtgui"); \
	new_rpath=""; \
	rest="$old_rpath"; \
	while [ -n "$rest" ]; do \
		case "$rest" in \
			*:*) entry=${rest%%:*}; rest=${rest#*:} ;; \
			*) entry=$rest; rest="" ;; \
		esac; \
		case "$entry" in \
			*"/opt/freetype"*) ;; \
			*) \
				if [ -z "$new_rpath" ]; then new_rpath=$entry; else new_rpath=$new_rpath:$entry; fi ;; \
		esac; \
	done; \
	if [ "$old_rpath" != "$new_rpath" ]; then \
		if [ -z "$new_rpath" ]; then patchelf --remove-rpath "$qtgui"; \
		else patchelf --set-rpath "$new_rpath" "$qtgui"; fi; \
	fi; \
	if readelf -d "$qtgui" | grep -E 'RPATH|RUNPATH' | grep -F -q '/opt/freetype'; then \
		echo "libQt6Gui still has /opt/freetype in RPATH/RUNPATH" >&2; \
		readelf -d "$qtgui" >&2; \
		exit 1; \
	fi

# other dep builders
FROM qt-builder AS deps-builder
ARG NODE_VERSION=22.19.0

RUN apt-get update && apt-get install -y python3-pip libxml2-dev
RUN pip install meson

# extra vicinae deps
RUN git clone https://gitlab.freedesktop.org/wayland/wayland && cd wayland && meson build/ -Ddocumentation=false --prefix=/usr/local && ninja -C build/ install

RUN git clone https://gitlab.freedesktop.org/wayland/wayland-protocols && cd wayland-protocols && meson build/ --prefix=/usr/local && ninja -C build/ install

RUN git clone --branch v6.22.0 https://github.com/KDE/extra-cmake-modules ecm &&	\
	cd ecm			\
	&& mkdir build	\
	&& cmake 		\
	-DBUILD_DOC=OFF	\
	-DBUILD_TESTING=OFF	\
	-B build			\
	&& cmake --build build	\
	&& cmake --install build	\
	&& rm -rf /ecm


# we install latest cmake cause we depend on some newer features
RUN git clone https://github.com/Kitware/CMake --branch v4.1.2 &&	\
	cd CMake &&									\
	mkdir build &&								\
	cmake										\
	-B build && 								\
	cmake --build build --parallel $(nproc)	&&	\
	cmake --install build &&					\
	rm -rf /CMake

RUN git clone https://github.com/KDE/layer-shell-qt --branch v6.6.0 &&	\
	cd layer-shell-qt &&						\
	mkdir build &&								\
	cmake										\
	-DLAYER_SHELL_QT_DECLARATIVE=OFF			\
	-B build && 								\
	cmake --build build --parallel $(nproc) &&	\
	cmake --install build &&					\
	rm -rf /layer-shell-qt

RUN git clone https://github.com/protocolbuffers/protobuf.git --branch v32.0 &&	\
	cd protobuf &&																\
	mkdir build &&								\
	cmake										\
	-Dprotobuf_BUILD_TESTS=OFF					\
	-B build && 								\
	cmake --build build --parallel $(nproc) &&	\
	cmake --install build &&					\
	rm -rf /protobuf

RUN git clone https://github.com/github/cmark-gfm --branch 0.29.0.gfm.13 &&	\
	cd cmark-gfm &&															\
	mkdir build &&															\
	cmake																	\
	-DCMAKE_POLICY_VERSION_MINIMUM=3.5										\
	-DCMARK_TESTS=OFF														\
	-B build && 															\
	cmake --build build --parallel $(nproc) &&								\
	cmake --install build &&												\
	rm -rf /cmark-gfm

RUN git clone https://github.com/zlib-ng/minizip-ng --branch 4.0.10 &&	\
	cd minizip-ng &&													\
	mkdir build &&														\
	cmake																\
	-B build && 														\
	cmake --build build --parallel $(nproc) &&							\
	cmake --install build &&											\
	rm -rf /minizip-ng

# compile modern libqalculate version, system one would be too old for us

RUN apt-get update && apt-get install -y	\
	autotools-dev		\
	autoconf			\
	libtool				\
	autopoint			\
	libcurl4-openssl-dev	\
	libmpfr-dev			\
	gettext				\
	libxml2-dev

RUN git clone https://github.com/Qalculate/libqalculate --branch v5.9.0
RUN cd libqalculate && ./autogen.sh && ./configure --disable-static --enable-compiled-definitions && make -j$(nproc) && make install

RUN git clone https://github.com/fcitx/xcb-imdkit.git && cd xcb-imdkit && cmake . && cmake --build . && cmake --install .

RUN apt-get update && apt-get install -y libdbus-1-dev libuv1-dev libcairo2-dev libxkbfile-dev iso-codes nlohmann-json3-dev libpango1.0-dev libgdk-pixbuf-2.0-dev

RUN git clone https://github.com/fcitx/fcitx5 && cd fcitx5 && git checkout 4c7e571a84908839af13e566bd2a8df36ab480b6 && cmake \
	-DENABLE_WAYLAND=ON . \
	-DEVENT_LOOP_BACKEND=none	\
	-DENABLE_SERVER=OFF			\
	-DENABLE_TEST=OFF			\
	-DENABLE_TESTING_ADDONS=OFF	\
	-DENABLE_ENCHANT=OFF		\
	-DBUILD_SPELL_DICT=OFF		\
	-DENABLE_XDGAUTOSTART=OFF	\
	&& cmake --build . --parallel $(nproc) && cmake --install . 

RUN git clone --recursive https://github.com/fcitx/fcitx5-qt
RUN cd fcitx5-qt && mkdir build && \
	/usr/bin/cmake -B build \
	-DCMAKE_POLICY_VERSION_MINIMUM=3.5	\
	-DBUILD_ONLY_PLUGIN=ON 	\
	-DENABLE_QT4=OFF 	\
	-DENABLE_QT5=OFF	\
	-DENABLE_QT6=ON 	&& \
	/usr/bin/cmake --build build --parallel $(nproc) && \
	/usr/bin/cmake --install build

RUN git clone --recursive https://github.com/KDE/syntax-highlighting --branch v6.18.0
RUN cd syntax-highlighting && /usr/bin/cmake -B build -DKSYNTAXHIGHLIGHTING_USE_GUI=OFF && /usr/bin/cmake --build build --parallel $(nproc) && /usr/bin/cmake --install build

# Prebuilt so AppImage builds don't compile ggml's Vulkan shaders. Same version and CPU baseline as
# the fetch in src/server/CMakeLists.txt. ggml's Vulkan backend needs glslc and recent Vulkan headers,
# which 22.04 doesn't package and LunarG only offers for amd64. They stay out of /usr/local so they
# don't end up in the final image.
RUN apt-get update && apt-get install -y libvulkan-dev

RUN git clone --depth 1 --branch vulkan-sdk-1.4.363.0 https://github.com/KhronosGroup/Vulkan-Headers && \
	cmake -S Vulkan-Headers -B Vulkan-Headers/build -DCMAKE_INSTALL_PREFIX=/opt/vulkan && \
	cmake --install Vulkan-Headers/build && \
	rm -rf Vulkan-Headers

RUN git clone --depth 1 --branch v2026.4 https://github.com/google/shaderc && \
	cd shaderc && \
	./utils/git-sync-deps && \
	cmake -B build -G Ninja					\
	-DCMAKE_BUILD_TYPE=Release				\
	-DCMAKE_INSTALL_PREFIX=/opt/vulkan		\
	-DSHADERC_SKIP_TESTS=ON					\
	-DSHADERC_SKIP_EXAMPLES=ON				\
	-DSPIRV_SKIP_TESTS=ON					\
	&& cmake --build build --parallel $(nproc) --target glslc_exe && \
	install -Dm755 build/glslc/glslc /opt/vulkan/bin/glslc && \
	cmake -S third_party/spirv-headers -B spirv-headers-build -DCMAKE_INSTALL_PREFIX=/opt/vulkan && \
	cmake --install spirv-headers-build && \
	cd / && rm -rf /shaderc

RUN git clone --depth 1 --branch v0.6.0 https://github.com/handy-computer/transcribe.cpp && \
	cmake -S transcribe.cpp -B transcribe.cpp/build -G Ninja	\
	-DCMAKE_BUILD_TYPE=Release							\
	-DCMAKE_INSTALL_LIBDIR=lib							\
	-DGGML_NATIVE=OFF									\
	-DTRANSCRIBE_BUILD_SHARED=ON						\
	-DTRANSCRIBE_VULKAN=ON								\
	-DCMAKE_PREFIX_PATH=/opt/vulkan						\
	-DVulkan_INCLUDE_DIR=/opt/vulkan/include			\
	-DVulkan_GLSLC_EXECUTABLE=/opt/vulkan/bin/glslc		\
	-DTRANSCRIBE_BUILD_TESTS=OFF						\
	-DTRANSCRIBE_BUILD_EXAMPLES=OFF						\
	$([ "$(uname -m)" = "x86_64" ] && echo "-DGGML_SSE42=ON -DGGML_AVX=ON -DGGML_AVX2=ON -DGGML_FMA=ON -DGGML_F16C=ON -DGGML_BMI2=ON -DGGML_AVX512=OFF" || true) \
	&& cmake --build transcribe.cpp/build --parallel $(nproc) && \
	cmake --install transcribe.cpp/build && \
	rm -rf transcribe.cpp

# install node 22 (used to build the main vicinae binary and bundled in the app image)
ARG TARGETARCH
RUN case "${TARGETARCH}" in \
        amd64) NODE_ARCH=x64 ;; \
        arm64) NODE_ARCH=arm64 ;; \
        *) echo "unsupported TARGETARCH: ${TARGETARCH}" >&2; exit 1 ;; \
    esac && \
    wget "https://nodejs.org/dist/v${NODE_VERSION}/node-v${NODE_VERSION}-linux-${NODE_ARCH}.tar.xz" && \
    mkdir /opt/node && \
    tar -xf "node-v${NODE_VERSION}-linux-${NODE_ARCH}.tar.xz" --strip-components=1 -C /opt/node && \
    rm -rf *.tar.xz

FROM ubuntu:22.04 AS runtime

ENV DEBIAN_FRONTEND=noninteractive

# Install only runtime dependencies
RUN apt-get update \
    && apt-get install -y \
		make			\
		cmake			\
		ninja-build		\
		git				\
		zlib1g-dev		\
		libwayland-dev	\
        libgl1-mesa-glx \
    	libgl1-mesa-dev	\
        libglu1-mesa \
        libxrender1 \
        libxi6 \
		libxkbcommon-dev	\
        libxkbcommon0 \
        libxkbcommon-x11-0 \
        libxkbcommon-x11-dev \
        libfontconfig1 \
        libfreetype6 \
        libx11-6 \
        libxext6 \
        libxfixes3 \
        libxcb1 \
        libxcb1-dev \
        libxcb-cursor0 \
        libxcb-glx0 \
        libxcb-keysyms1 \
        libxcb-keysyms1-dev \
        libxcb-image0 \
        libxcb-shm0 \
        libxcb-icccm4 \
        libxcb-sync1 \
        libxcb-xfixes0 \
        libxcb-shape0 \
        libxcb-randr0 \
        libxcb-render-util0 \
        libxcb-xinerama0 \
        libxcb-xkb1 \
        libxcb-xkb-dev \
        libwayland-client0 \
        libwayland-egl1 \
    	libssl-dev		\
        wayland-protocols \
        fuse \
        file \
        ca-certificates \
		curl				\
		wget				\
		qtkeychain-qt6-dev	\
		libsecret-1-dev		\
		libminizip-dev		\
		squashfs-tools		\
		ccache				\
		wayland-protocols	\
		libicu-dev			\
		libxml2-dev			\
		libgmp3-dev			\
		libmpfr-dev			\
		vim					\
		libudev-dev			\
		libvulkan1			\
		libpulse0			\
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/*

COPY --from=deps-builder /opt/gcc /opt/gcc
COPY --from=deps-builder /usr/local /usr/local
COPY --from=deps-builder /opt/node /opt/node
COPY --from=deps-builder /opt/freetype /opt/freetype

ARG TARGETARCH
RUN case "${TARGETARCH}" in \
        amd64) DEPLOY_ARCH=x86_64 ;; \
        arm64) DEPLOY_ARCH=aarch64 ;; \
        *) echo "unsupported TARGETARCH: ${TARGETARCH}" >&2; exit 1 ;; \
    esac && \
    wget -O /usr/local/bin/linuxdeploy \
        "https://github.com/linuxdeploy/linuxdeploy/releases/download/1-alpha-20251107-1/linuxdeploy-${DEPLOY_ARCH}.AppImage" && \
    chmod +x /usr/local/bin/linuxdeploy && \
    wget -O /usr/local/bin/linuxdeploy-plugin-qt \
        "https://github.com/linuxdeploy/linuxdeploy-plugin-qt/releases/download/1-alpha-20250213-1/linuxdeploy-plugin-qt-${DEPLOY_ARCH}.AppImage" && \
    chmod +x /usr/local/bin/linuxdeploy-plugin-qt

ENV PATH="/opt/gcc/bin:/opt/node/bin:${PATH}"
ENV LD_LIBRARY_PATH="/opt/gcc/lib64:/usr/local/lib:/usr/local/lib/x86_64-linux-gnu:/usr/local/lib/aarch64-linux-gnu:${LD_LIBRARY_PATH}"
ENV CC=/opt/gcc/bin/gcc
ENV CXX=/opt/gcc/bin/g++

RUN git config --global --add safe.directory /work

WORKDIR /work

ENTRYPOINT ["/bin/bash"]
