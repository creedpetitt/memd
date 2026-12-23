#pragma once

#include <expected>
#include <string_view>

#include "core/Error.hpp"

namespace memd {

constexpr std::string_view UPTIME_PATH = "/proc/uptime";

struct Uptime {
    double uptime_sec;
    double idle_sec;
};

auto parse_uptime(std::string_view data) -> Uptime;
auto load_uptime() -> std::expected<Uptime, FileError>;
} // namespace memd