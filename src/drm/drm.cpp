#include <okn/audio/drm/drm.hpp>

namespace okn::audio {
using okn::core::u8; using okn::core::usize;
DrmManager::DrmManager() = default;
DrmManager::~DrmManager() = default;
auto DrmManager::is_encrypted(const u8*, usize) const -> bool { return false; }
auto DrmManager::decrypt(const u8*, usize, u8*, usize) -> bool { return false; }
auto DrmManager::set_key(const u8* key, usize key_size) -> void {
    key_size_ = key_size < 32 ? key_size : 32;
    for (usize i = 0; i < key_size_; ++i) { key_[i] = key[i]; }
    licensed_ = key_size_ > 0;
}
} // namespace okn::audio
