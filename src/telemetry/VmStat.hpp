#pragma once

#include <cstdint>
#include <expected>
#include <string_view>

#include "core/Error.hpp"

namespace memd {

constexpr std::string_view VMSTAT_PATH = "/proc/vmstat";

struct VmStat {
    uint64_t pgpgin = 0;
    uint64_t pgpgout = 0;
    uint64_t pswpin = 0;
    uint64_t pswpout = 0;
    uint64_t pgfault = 0;
    uint64_t pgmajfault = 0;
    uint64_t oom_kill = 0;
    uint64_t pgsteal_kswapd = 0;
    uint64_t pgsteal_direct = 0;
    uint64_t pgscan_kswapd = 0;
    uint64_t pgscan_direct = 0;
};

auto parse_vmstat(std::string_view data) -> VmStat;
auto load_vmstat() -> std::expected<VmStat, FileError>;

} // namespace memd
