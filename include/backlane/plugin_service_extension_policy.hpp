#pragma once
#include <abc/ue5/plugin_capabilities.hpp>
namespace backlane {
inline void RegisterProductPluginCapabilities(abc::PluginCapabilityPolicyBuilder& builder) {
    abc::ue5::RegisterUe5PluginCapabilities(builder);
}
[[nodiscard]] inline std::shared_ptr<const abc::PluginCapabilityPolicy> CreateProductPluginCapabilityPolicy() {
    abc::PluginCapabilityPolicyBuilder builder;
    RegisterProductPluginCapabilities(builder);
    return builder.Build();
}
} // namespace backlane
