#pragma once
#include <string_view>

// Every game-build dependent value lives here. Target build: 1.26.70 (arm64-v8a).
namespace horion::game {
inline constexpr std::string_view kModuleName = "libminecraftpe.so";
// AOB of the gamma getter in libminecraftpe.so. Empty = unset (not yet found).
inline constexpr std::string_view kGammaGetterSignature = "";
}