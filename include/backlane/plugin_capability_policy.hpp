#pragma once

#include "backlane/plugin_manifest.hpp"
#include "backlane/plugin_service_extension_policy.hpp"
#include <abc/plugin_capability_policy.hpp>
#include <utility>

namespace backlane {

using abc::PluginCapabilityAuditCode;
using abc::PluginCapabilityAudit;
using abc::PluginServiceAuthorization;
using abc::PluginCapabilityPolicy;
using abc::PluginCapabilityPolicyBuilder;
using abc::PluginCapabilityGrant;

using abc::ResolvePluginCapabilityGrant;
[[nodiscard]] inline PluginCapabilityGrant ResolvePluginCapabilityGrant(const PluginManifest* manifest) {
    return abc::ResolvePluginCapabilityGrant(manifest, CreateProductPluginCapabilityPolicy());
}

}  // namespace backlane
