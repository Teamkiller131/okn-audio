#pragma once

#include <okn/core/api/types.hpp>

namespace okn::audio {

class DrmManager {
public:
    DrmManager();
    ~DrmManager();

    [[nodiscard]] auto is_encrypted(const okn::core::u8* data, okn::core::usize size) const -> bool;
    auto decrypt(const okn::core::u8* src, okn::core::usize size, okn::core::u8* dst, okn::core::usize dst_size) -> bool;
    auto set_key(const okn::core::u8* key, okn::core::usize key_size) -> void;
    [[nodiscard]] auto is_licensed() const -> bool { return licensed_; }

private:
    bool licensed_ = false;
    okn::core::u8 key_[32] = {};
    okn::core::usize key_size_ = 0;
};

} // namespace okn::audio
