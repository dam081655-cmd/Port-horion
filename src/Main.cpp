#include <array>
#include <pl/Mod.hpp>
#include <pl/ModMenu.hpp>
#include <pl/memory/Signature.hpp>

#include "GameConfig.hpp"

namespace {

constexpr const char *kWatermarkId = "horion_port.watermark";

class HorionPort {
public:
  HorionPort() : mSelf(*ll::mod::NativeMod::current()) {}

  bool load() {
    mSelf.getLogger().info("Horion Port loaded, target 1.26.70");
    return true;
  }

  bool enable() {
    const bool registered =
        pl::modmenu::ModuleBuilder(kWatermarkId, "Watermark")
            .description("Horion port watermark")
            .modId(mSelf.getId())
            .defaultEnabled(true)
            .registerModule();
    if (!registered) {
      mSelf.getLogger().error("Watermark registration failed");
      return false;
    }
    submitWatermark();
    probeGamma();
    return true;
  }

  bool disable() {
    pl::modmenu::unregisterModule(kWatermarkId);
    return true;
  }

private:
  static void submitWatermark() {
    pl::modmenu::DrawCommand text;
    text.type = pl::modmenu::DrawCommandType::Text;
    text.x = 24.0f;
    text.y = 48.0f;
    text.color = 0xFF55FFAAu;
    text.size = 28.0f;
    text.text = "Horion Port 0.1";
    const std::array commands{text};
    pl::modmenu::submitDrawCommands(kWatermarkId, commands);
  }

  // Read-only: reports where the signature matches. No hook until the
  // function's identity and prototype are confirmed on this build.
  void probeGamma() const {
    using horion::game::kGammaGetterSignature;
    if (kGammaGetterSignature.empty()) {
      mSelf.getLogger().warn("Fullbright unavailable: gamma signature unset");
      return;
    }
    const auto address = pl::memory::resolveSignature(
        kGammaGetterSignature, horion::game::kModuleName);
    if (address == 0) {
      mSelf.getLogger().error("Gamma signature not found");
      return;
    }
    mSelf.getLogger().info("Gamma signature matched at VA {:#x}", address);
  }

  ll::mod::NativeMod &mSelf;
};

} // namespace

PL_REGISTER_MOD(HorionPort, HorionPort{});