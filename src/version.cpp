#include <romm/romm.h>

extern "C" {

uint32_t romm_abi_version(void) {
    return ROMM_ABI_VERSION;
}

const char* romm_version_string(void) {
    return "1.0.0";
}

const char* romm_result_string(romm_result_t result) {
    switch (result) {
    case ROMM_OK:
        return "Success";
    case ROMM_ERROR_INVALID_ARGUMENT:
        return "Invalid argument";
    case ROMM_ERROR_INVALID_STATE:
        return "Invalid state";
    case ROMM_ERROR_NOT_FOUND:
        return "Not found";
    case ROMM_ERROR_AUTHENTICATION:
        return "Authentication failed";
    case ROMM_ERROR_NETWORK:
        return "Network failure";
    case ROMM_ERROR_CONTENT_UNAVAILABLE:
        return "Content unavailable";
    case ROMM_ERROR_REMOTE_CHANGED:
        return "Remote content changed";
    case ROMM_ERROR_INTEGRITY:
        return "Integrity validation failed";
    case ROMM_ERROR_CANCELLED:
        return "Operation cancelled";
    case ROMM_ERROR_STORAGE:
        return "Storage failure";
    case ROMM_ERROR_INTERNAL:
        return "Internal error";
    case ROMM_ERROR_BUFFER_TOO_SMALL:
        return "Buffer too small";
    case ROMM_ERROR_INVALID_HANDLE:
        return "Invalid handle";
    case ROMM_ERROR_PROTOCOL:
        return "Protocol error";
    default:
        return "Unknown result";
    }
}
}
