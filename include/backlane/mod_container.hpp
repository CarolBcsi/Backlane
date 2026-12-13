#pragma once
#include "backlane/pak_mod_policy.hpp"
namespace backlane {
using abc::ue5::ModContainerPart;
class ModContainerView final {
 abc::ue5::ModContainerView view_;
public:
 explicit ModContainerView(const std::filesystem::path& path):view_(path,ProductPakModPolicy().container_format){}
 std::span<const std::uint8_t> Bytes(ModContainerPart part) const{return view_.Bytes(part);}
};
}
