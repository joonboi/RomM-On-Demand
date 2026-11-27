#ifndef ROMM_PROTOCOL_HPP
#define ROMM_PROTOCOL_HPP

#include <string>

namespace romm {

enum class ProtocolStatus { HttpsAvailable, HttpApprovalRequired, CertificateFailure, Unavailable };

struct ProtocolResult {
    ProtocolStatus status;
    std::string server;
};

ProtocolResult resolve_protocol(const std::string& address);

} // namespace romm

#endif
