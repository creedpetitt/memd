#pragma once

#include <expected>
#include <string_view>

#include "core/Error.hpp"

namespace memd {
constexpr std::string_view LOAD_AVG_PATH = "/proc/loadavg";

struct LoadAvg {
    double load1;
    double load5;
    double load15;
    int running_threads;
    int total_threads;
};

auto parse_loadavg(std::string_view data) -> LoadAvg;
auto load_loadavg() -> std::expected<LoadAvg, FileError>;
} // namespace memd