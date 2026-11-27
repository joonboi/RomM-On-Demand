#include "storage.hpp"

#include <stdexcept>
#include <string>
#include <vector>
#include <openssl/rand.h>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <cerrno>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#endif

namespace romm {
namespace {

std::string random_suffix() {
    unsigned char bytes[16];

    if (RAND_bytes(bytes, sizeof(bytes)) != 1)
        throw std::runtime_error("Unable to generate temporary filename");

    static constexpr char hex[] = "0123456789abcdef";
    std::string result;

    for (auto byte : bytes) {
        result += hex[byte >> 4];
        result += hex[byte & 15];
    }

    return result;
}

} // namespace

void atomic_write(const std::filesystem::path& destination, std::string_view data) {
    if (destination.empty() || destination.filename().empty())
        throw std::invalid_argument("Destination filename required");

    auto parent = destination.parent_path();

    if (parent.empty())
        parent = ".";

    std::filesystem::create_directories(parent);

    auto temporary = destination;
    temporary += ".tmp-" + random_suffix();

#ifdef _WIN32

    HANDLE file = CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                              FILE_ATTRIBUTE_NORMAL, nullptr);

    if (file == INVALID_HANDLE_VALUE)
        throw std::runtime_error("Unable to create temporary file");

    try {
        std::size_t offset = 0;

        while (offset < data.size()) {
            const auto remaining = data.size() - offset;

            const DWORD chunk = static_cast<DWORD>(remaining > 1048576 ? 1048576 : remaining);

            DWORD written = 0;

            if (!WriteFile(file, data.data() + offset, chunk, &written, nullptr) || written == 0)
                throw std::runtime_error("Unable to write temporary file");

            offset += written;
        }

        if (!FlushFileBuffers(file))
            throw std::runtime_error("Unable to synchronize temporary file");

        const auto closed = CloseHandle(file);
        file = INVALID_HANDLE_VALUE;

        if (!closed)
            throw std::runtime_error("Unable to close temporary file");

        if (!MoveFileExW(temporary.c_str(), destination.c_str(),
                         MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
            throw std::runtime_error("Unable to replace destination file");

    } catch (...) {
        if (file != INVALID_HANDLE_VALUE)
            CloseHandle(file);

        DeleteFileW(temporary.c_str());
        throw;
    }

#else

    int fd = ::open(temporary.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, S_IRUSR | S_IWUSR);

    if (fd < 0)
        throw std::runtime_error("Unable to create temporary file");

    try {
        if (::fchmod(fd, S_IRUSR | S_IWUSR) != 0)
            throw std::runtime_error("Unable to restrict file permissions");

        std::size_t offset = 0;

        while (offset < data.size()) {
            const auto remaining = data.size() - offset;

            const auto chunk = remaining > 1048576 ? 1048576 : remaining;

            const auto written = ::write(fd, data.data() + offset, chunk);

            if (written < 0 && errno == EINTR)
                continue;

            if (written <= 0)
                throw std::runtime_error("Unable to write temporary file");

            offset += static_cast<std::size_t>(written);
        }

        int synced;

        do {
            synced = ::fsync(fd);
        } while (synced < 0 && errno == EINTR);

        if (synced != 0)
            throw std::runtime_error("Unable to synchronize temporary file");

        const int closed = ::close(fd);
        fd = -1;

        if (closed != 0)
            throw std::runtime_error("Unable to close temporary file");

        std::filesystem::rename(temporary, destination);

    } catch (...) {
        if (fd >= 0)
            ::close(fd);

        std::error_code ignored;
        std::filesystem::remove(temporary, ignored);
        throw;
    }

#endif
}

} // namespace romm
