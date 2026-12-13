#pragma once

#include <abc/platform_host_page_provider.hpp>
#include "backlane/platform_ui_model.hpp"

namespace backlane {
class Ue5Adapter;

[[nodiscard]] std::shared_ptr<abc::IPlatformHostPageProvider> CreateProductPlatformHostPageProvider(
    std::function<Ue5CompatibilitySnapshot()> compatibility = {});
[[nodiscard]] abc::PlatformHostGameTickSource CreateProductGameTickSource(std::shared_ptr<Ue5Adapter> adapter);

}  // namespace backlane
