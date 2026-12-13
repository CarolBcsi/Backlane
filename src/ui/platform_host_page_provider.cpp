#include "platform_host.hpp"
#include "backlane/embedded_artwork.hpp"
#include "backlane/platform_host_page_provider.hpp"
#include "backlane/adapter_service_registry.hpp"
#include "backlane/ue5_adapter.hpp"
#include "backlane/platform_notice.hpp"
#include <abc/platform_notice.hpp>

#include <abc/ue5/platform_host_page_provider.hpp>
#include <array>
#include <utility>

namespace backlane {
namespace {
constexpr std::array<std::string_view, 4> kRequiredFeatures{"ue5.framework", "ue5.world", "ue5.names", "ue5.objects"};
}

Ue5CompatibilitySnapshot BuildUe5CompatibilitySnapshot(
    std::optional<BuildFingerprint> fingerprint, std::optional<BuildProfile> profile,
    std::optional<ProfileResolutionSnapshot> resolution,
    std::vector<AvailableServiceVersion> services) {
    return abc::ue5::BuildCompatibilitySnapshot(std::move(fingerprint), std::move(profile),
        std::move(resolution), std::move(services), kRequiredFeatures);
}

std::shared_ptr<abc::IPlatformHostPageProvider> CreateProductPlatformHostPageProvider(
    std::function<Ue5CompatibilitySnapshot()> compatibility) {
    abc::ue5::CompatibilityPageOptions options;
    options.labels = {MessageId::ShellRouteUe5Compatibility, MessageId::DeveloperPanelUe5Profile,
        {MessageId::CommonUnknown, MessageId::Ue5LevelCoreOnly,
            MessageId::Ue5LevelPartial, MessageId::Ue5LevelSupported}};
    for (const auto feature : kRequiredFeatures) options.required_features.emplace_back(feature);
    options.missing_provider_reason = "UE5 compatibility provider is not published by this host";
    options.features_table_id = "PlatformNteFeatures";
    options.build_table_id = "PlatformNteBuild";
    options.columns_table_id = "PlatformDeveloperNteColumns";
    options.compatibility = std::move(compatibility);
    return abc::ue5::CreateUe5PlatformHostPageProvider(std::move(options));
}

abc::PlatformHostGameTickSource CreateProductGameTickSource(std::shared_ptr<Ue5Adapter> adapter) {
    if (!adapter) return {};
    return {[adapter](std::function<void(double)> callback) { adapter->SetTickCallback(std::move(callback)); },
        [adapter](std::chrono::milliseconds timeout) { return adapter->ClearTickCallback(timeout); }};
}

abc::NoticeSourceConfig CreateProductNoticeSource() {
    return {"https://raw.githubusercontent.com/BacklaneSP/Backlane/refs/heads/main/notices/", L"Backlane/1.0", {}};
}

}  // namespace backlane

namespace ue5mem {

abc::PlatformDiagnostics ConvertProductPlatformDiagnostics(
    PlatformDiagnostics diagnostics, const std::shared_ptr<PluginManager>& plugin_owner) {
    static_assert(static_cast<unsigned>(PlatformUiPerformanceStage::Count) ==
        static_cast<unsigned>(abc::PlatformUiPerformanceStage::Count));
    auto compatibility = std::move(diagnostics.ue5_compatibility);
    auto performance_probe = std::move(diagnostics.performance_probe);
    abc::PlatformDiagnostics common = std::move(diagnostics);
    if (!common.page_provider)
        common.page_provider = backlane::CreateProductPlatformHostPageProvider(
            std::move(compatibility));
    if (common.logo_bytes.empty()) common.logo_bytes = backlane::artwork::kPlatformLogo;
    if (common.notice_source.remote_base_url.empty())
        common.notice_source = backlane::CreateProductNoticeSource();
    common.features.notice_behavior = abc::PlatformHostNoticeBehavior::SessionAcceptance;
    common.features.fill_standalone_client = false;
    common.features.plugin_window_occlusion = true;
    if (performance_probe) {
        common.performance_probe = [probe = std::move(performance_probe)](
            abc::PlatformUiPerformanceStage stage, std::chrono::steady_clock::duration elapsed) {
            probe(static_cast<PlatformUiPerformanceStage>(stage), elapsed);
        };
    }
    static_cast<void>(plugin_owner);
    return common;
}

}  // namespace ue5mem
