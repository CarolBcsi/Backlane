#include "platform_host.hpp"
#include <abc/render/embedded_host.hpp>
#include <abc/render/dx12/renderer.hpp>

namespace ue5mem {
void RunEmbeddedPlatform(const std::filesystem::path &root, const AnalyzerConfig &config,
                         std::stop_token stop_token, backlane::CoreMemoryServices memory_services,
                         std::shared_ptr<backlane::Ue5Adapter> adapter,
                         PlatformDiagnostics diagnostics, std::shared_ptr<PluginManager> plugins) {
    static_cast<void>(memory_services);
    auto common = ConvertProductPlatformDiagnostics(std::move(diagnostics), plugins);
    if (!common.game_tick_source)
        common.game_tick_source = backlane::CreateProductGameTickSource(std::move(adapter));
    const abc::PlatformHostConfig host_config{config.platform_visible, config.platform_toggle_key,
                                              config.platform_hide_all_key,
                                              config.platform_attach_to_process_window};
    abc::render::RunEmbeddedPlatform(root, host_config, stop_token, std::move(common),
                                     std::move(plugins), abc::render::dx12::CreateRenderer());
}
bool PlatformHostQuarantined(const PluginManager *owner) noexcept {
    return abc::render::PlatformHostQuarantined(owner);
}
} // namespace ue5mem
