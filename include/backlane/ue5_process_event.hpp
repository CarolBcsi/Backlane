#pragma once
#include <abc/ue5/process_event.hpp>
#include "backlane/symbol_resolver.hpp"
namespace backlane {
using abc::ue5::Ue5ProcessEventInvoker;
using abc::ue5::kUe5ActorProcessEventAbiValidator;
using abc::ue5::kUe5ActorProcessEventFeature;
using abc::ue5::kUe5ActorProcessEventSymbol;
using abc::ue5::kUe5ProcessEventAbiValidator;
using abc::ue5::kUe5ProcessEventFeature;
using abc::ue5::kUe5ProcessEventSymbol;
inline FeatureLayoutValidatorRegistry Ue5FeatureLayoutValidators() { FeatureLayoutValidatorRegistry validators; abc::ue5::RegisterUe5FeatureLayoutValidators(validators,abc::ue5::Ue5EnginePolicy{}); return validators; }
inline Ue5ProcessEventInvoker CreateUe5ProcessEventInvoker(const BuildProfile& profile, const ProfileResolutionSnapshot& resolution, const SymbolMemory& memory) { return abc::ue5::CreateUe5ProcessEventInvoker(profile,resolution,memory,abc::ue5::Ue5EnginePolicy{}); }
}
