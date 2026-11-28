#ifndef ROMM_STORAGE_HPP
#define ROMM_STORAGE_HPP

#include <filesystem>
#include <string_view>

namespace romm {

void atomic_write(const std::filesystem::path& destination, std::string_view data);

} // namespace romm

#endif
