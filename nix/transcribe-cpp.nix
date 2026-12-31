# TODO: use the nixpkgs package once https://github.com/NixOS/nixpkgs/pull/606318 is available
{
  lib,
  stdenv,
  fetchFromGitHub,
  cmake,
  ninja,
  shaderc,
  spirv-headers,
  vulkan-headers,
  vulkan-loader,
  vulkanSupport ? stdenv.hostPlatform.isLinux,
}:
stdenv.mkDerivation (finalAttrs: {
  pname = "transcribe-cpp";
  version = "0.6.0";

  src = fetchFromGitHub {
    owner = "handy-computer";
    repo = "transcribe.cpp";
    tag = "v${finalAttrs.version}";
    hash = "sha256-ExSBAUURQoSt5wpiyPzTqJWJgsoa3u36v8/FHhbw3nY=";
  };

  strictDeps = true;

  nativeBuildInputs =
    [
      cmake
      ninja
    ]
    ++ lib.optionals vulkanSupport [shaderc];

  buildInputs = lib.optionals vulkanSupport [
    spirv-headers
    vulkan-headers
    vulkan-loader
  ];

  cmakeFlags = [
    (lib.cmakeBool "TRANSCRIBE_BUILD_SHARED" true)
    (lib.cmakeBool "TRANSCRIBE_BUILD_TESTS" false)
    (lib.cmakeBool "TRANSCRIBE_BUILD_EXAMPLES" false)
    (lib.cmakeBool "TRANSCRIBE_VULKAN" vulkanSupport)
    # -march=native would make builds non-deterministic
    (lib.cmakeBool "GGML_NATIVE" false)
    # the Metal compiler is not available in the sandbox, so shaders are compiled at runtime
    (lib.cmakeBool "GGML_METAL_EMBED_LIBRARY" stdenv.hostPlatform.isDarwin)
  ];

  meta = {
    description = "Offline speech recognition library based on ggml";
    homepage = "https://github.com/handy-computer/transcribe.cpp";
    license = lib.licenses.mit;
    platforms = lib.platforms.unix;
  };
})
