#pragma once

#include <expected>
#include <span>
#include <string_view>

#include "core/Error.hpp"

namespace memd {

auto read_file(std::string_view path, std::span<char> buffer)
    -> std::expected<std::string_view, FileError>;

} // namespace memd
