#pragma once

#include <cstdint>
#include <expected>
#include <string_view>

#include "core/Error.hpp"

namespace memd {

constexpr std::string_view STAT_PATH = "/proc/stat";

struct CpuTimes {
    uint64_t user = 0;
    uint64_t nice = 0;
    uint64_t system = 0;
    uint64_t idle = 0;
    uint64_t iowait = 0;
    uint64_t irq = 0;
    uint64_t softirq = 0;
    uint64_t steal = 0;
};

struct SystemStat {
    CpuTimes cpu;
    uint64_t ctxt = 0;
    uint64_t boot_time = 0;
    uint64_t processes = 0;
    uint64_t procs_running = 0;
    uint64_t procs_blocked = 0;
};

auto parse_stat(std::string_view data) -> SystemStat;
auto load_stat() -> std::expected<SystemStat, FileError>;

} // namespace memd
