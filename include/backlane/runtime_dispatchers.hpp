#pragma once

#include "backlane/dispatcher.hpp"
#include <abc/runtime_dispatchers.hpp>

namespace backlane {

using abc::ExecutionDomain;
using abc::InvocationTimeoutPolicy;
using abc::ExecutionDomainName;
using abc::IsPumpedDomain;
using abc::DomainTaskHandle;
using abc::RuntimeDispatchersOptions;
using abc::RuntimeDispatchers;

}  // namespace backlane
