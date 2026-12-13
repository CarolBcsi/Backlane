#pragma once
#include <abc/ue5/pak_mod_runtime.hpp>
#include "backlane/structured_logger.hpp"
#include "backlane/ue5_pak.hpp"
#include "backlane/pak_mod_policy.hpp"
namespace backlane {
using abc::ue5::kPakModRuntimeServiceId;
using abc::ue5::kPakModConfigName;
using abc::ue5::kPakModStatusName;
using abc::ue5::PakModState;
using abc::ue5::PakModEntrySnapshot;
using abc::ue5::PakModMountOutcome;
using abc::ue5::PakModPrimeOutcome;
using abc::ue5::PakModRuntimeOptions;
class PakModRuntime final : public abc::ue5::PakModRuntime {
public:
    explicit PakModRuntime(PakModRuntimeOptions options)
        : abc::ue5::PakModRuntime(Configure(std::move(options))) {}
private:
    static PakModRuntimeOptions Configure(PakModRuntimeOptions options) {
        options.catalog_policy = ProductPakModPolicy();
        options.startup_selection_mode = abc::ue5::PakModStartupSelectionMode::PersistVerifiedOverlays;
        options.reserve_overlay_priority = false;
        options.fingerprint_secondary_partitions = false;
        return options;
    }
};
}
