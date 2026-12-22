#pragma once

#include "core/UniqueFd.hpp"

#include <expected>
#include <fcntl.h>
#include <span>
#include <unistd.h>

namespace memd {

inline auto read_file(const std::string_view path, std::span<char> buffer)
    -> std::expected<std::string_view, FileError> {
    const UniqueFd fd(open(path.data(), O_RDONLY | O_CLOEXEC));
    if (!fd) {
        return std::unexpected{FileError::FileOpenError};
    }

    const ssize_t bytes_read = read(fd.get(), buffer.data(), buffer.size());
    if (bytes_read <= 0) {
        return std::unexpected{FileError::FileIoError};
    }

    return std::string_view{buffer.data(), static_cast<size_t>(bytes_read)};
}

} // namespace memd
