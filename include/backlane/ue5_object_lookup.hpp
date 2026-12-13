#pragma once
#include <abc/ue5/object_lookup.hpp>
#include "backlane/symbol_resolver.hpp"
namespace backlane {
using abc::ue5::Ue5ObjectLookup;
using abc::ue5::kUe5ObjectFindFeature;
using abc::ue5::kUe5StaticFindObjectAbiValidator;
using abc::ue5::kUe5StaticFindObjectSymbol;
inline void RegisterUe5ObjectLookupValidator(FeatureLayoutValidatorRegistry& validators) { abc::ue5::RegisterUe5ObjectLookupValidator(validators, abc::ue5::Ue5EnginePolicy{}); }
inline Ue5ObjectLookup CreateUe5ObjectLookup(const BuildProfile& profile, const ProfileResolutionSnapshot& resolution, const SymbolMemory& memory) { return abc::ue5::CreateUe5ObjectLookup(profile,resolution,memory,abc::ue5::Ue5EnginePolicy{}); }
}
