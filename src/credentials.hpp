#ifndef ROMM_CREDENTIALS_HPP
#define ROMM_CREDENTIALS_HPP

#include <filesystem>
#include <string>

namespace romm {

struct ConnectionProfile {
    std::string server;
    std::string username;
    std::string password;
    bool allow_http = false;
};

class CredentialVault {
  public:
    explicit CredentialVault(std::filesystem::path directory);

    bool exists() const;

    void save(const ConnectionProfile& profile) const;
    ConnectionProfile load() const;
    void forget() const;

  private:
    std::filesystem::path directory_;
};

} // namespace romm

#endif
