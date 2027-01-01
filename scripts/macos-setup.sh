#!/usr/bin/env bash
# Install Vicinae build + deploy dependencies.
# Qt comes from the official binaries (via aqtinstall) rather than homebrew
set -euo pipefail

[[ "$(uname -s)" == "Darwin" ]] || { echo "You need to be on a Mac to run this script" >&2; exit 1; }
command -v brew >/dev/null || { echo "install Homebrew first: https://brew.sh" >&2; exit 1; }

QT_VERSION="${QT_VERSION:-6.11.1}"
QT_DIR="$HOME/Qt/$QT_VERSION/macos"
OPENSSL_VERSION="3.5.10"
OPENSSL_SHA256="809c73022dfbda5dc7c6c6908cb838d59cbbace61c02f4e6b5cbf0b3c456ca03"
OPENSSL_DIR="$HOME/Qt/openssl/$OPENSSL_VERSION"

brew install \
  cmake \
  ninja \
  pkg-config \
  clang-format \
  pipx \
  dylibbundler \
  ccache	\
  extra-cmake-modules \
  catch2

# keyed on the newest module we need so older installs get upgraded
if [[ ! -d "$QT_DIR/lib/QtMultimedia.framework" ]]; then
  echo "==> installing official Qt $QT_VERSION to ~/Qt"
  pipx run --spec aqtinstall aqt install-qt mac desktop "$QT_VERSION" clang_64 -m qtshadertools qtimageformats qtmultimedia -O "$HOME/Qt"
fi

if [[ ! -f "$OPENSSL_DIR/lib/libssl.3.dylib" ]]; then
  echo "==> building OpenSSL $OPENSSL_VERSION to ~/Qt/openssl"
  mkdir -p "$HOME/Qt/openssl"
  OPENSSL_WORK="$(mktemp -d "$HOME/Qt/openssl/.build.XXXXXX")"
  trap 'rm -rf "$OPENSSL_WORK"' EXIT
  curl -fsSL -o "$OPENSSL_WORK/openssl.tar.gz" \
    "https://github.com/openssl/openssl/releases/download/openssl-$OPENSSL_VERSION/openssl-$OPENSSL_VERSION.tar.gz"
  echo "$OPENSSL_SHA256  $OPENSSL_WORK/openssl.tar.gz" | shasum -a 256 -c -
  mkdir "$OPENSSL_WORK/src"
  tar -xzf "$OPENSSL_WORK/openssl.tar.gz" -C "$OPENSSL_WORK/src" --strip-components 1
  # clean env so the caller's CC/CFLAGS/LDFLAGS can't swap in another toolchain
  apple_env=(env -i PATH=/usr/bin:/bin:/usr/sbin:/sbin MACOSX_DEPLOYMENT_TARGET=14.4)
  (
    cd "$OPENSSL_WORK/src"
    "${apple_env[@]}" ./Configure darwin64-arm64-cc shared no-tests no-autoload-config \
      --prefix="$OPENSSL_DIR" --openssldir=/etc/ssl
    "${apple_env[@]}" make -j"$(sysctl -n hw.ncpu)"
    "${apple_env[@]}" make install_sw DESTDIR="$OPENSSL_WORK/stage"
  )
  # staged then moved so an interrupted build never leaves a partial prefix
  rm -rf "$OPENSSL_DIR"
  mv "$OPENSSL_WORK/stage$OPENSSL_DIR" "$OPENSSL_DIR"
fi
