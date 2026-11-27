#ifndef ROMM_SETTINGS_HPP
#define ROMM_SETTINGS_HPP

#include <filesystem>
#include <nlohmann/json.hpp>

namespace romm {

using Settings = nlohmann::json;

Settings default_settings();
Settings normalize_settings(const Settings& values);

class SettingsStore {
  public:
    explicit SettingsStore(std::filesystem::path path);

    Settings load() const;
    Settings save(const Settings& values) const;

  private:
    std::filesystem::path path_;
};

} // namespace romm

#endif
