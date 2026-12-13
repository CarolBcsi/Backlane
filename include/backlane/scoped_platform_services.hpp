#pragma once

#include <abc/scoped_platform_services.hpp>
#include "backlane/pattern_service.hpp"
#include "backlane/plugin_scope.hpp"
#include "backlane/hook_manager.hpp"

namespace backlane {
using abc::ScopedPluginServiceOwner;
using abc::ScopedPlatformResourceCounts;
using abc::ScopedPlatformDiagnosticsView;
using abc::ScopedPlatformRevokePhase;
using abc::ScopedGameStopCleanup;
using abc::ScopedPlatformServices;
}
