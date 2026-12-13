#pragma once
#include "backlane/build_profile.hpp"
#include "backlane/hook_manager.hpp"
#include "backlane/pattern_service.hpp"
#include "backlane/signature_updater.hpp"
#include <utility>
#include <abc/ue5/symbol_resolver.hpp>
namespace backlane {
using abc::ue5::SymbolMemoryRegion;
using abc::ue5::SymbolMemory;
using abc::ue5::LiveSymbolMemory;
using abc::ue5::SelectProfileLayout;
using abc::ue5::SymbolValidationResult;
using abc::ue5::SymbolValidatorRegistry;
using abc::ue5::SymbolResolutionState;
using abc::ue5::ResolvedSymbol;
using abc::ue5::FeatureResolution;
using abc::ue5::ProfileResolutionState;
using abc::ue5::ProfileResolutionSnapshot;
using abc::ue5::FeatureValidationResult;
using abc::ue5::SymbolResolverOptions;
using abc::ue5::FeatureLayoutValidatorRegistry;
using abc::ue5::SymbolResolver;
}
