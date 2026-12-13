#pragma once
#include "backlane/pak_mod_policy.hpp"
namespace backlane {
using abc::ue5::ModGroupLanguage;
class ModGroupNames final:public abc::ue5::ModGroupNames {
public: ModGroupNames():abc::ue5::ModGroupNames(ProductModGroupFamilies()){}
};
}
