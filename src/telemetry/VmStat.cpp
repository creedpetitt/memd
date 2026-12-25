#include "telemetry/VmStat.hpp"

#include <array>
#include <charconv>

#include "core/FileReader.hpp"

namespace memd {

auto parse_vmstat(const std::string_view data) -> VmStat {
    VmStat vm{};

    for (std::size_t start = 0; start < data.size();) {
        const std::size_t end = data.find('\n', start);
        const std::string_view line =
            end == std::string_view::npos ? data.substr(start) : data.substr(start, end - start);
        start = end == std::string_view::npos ? data.size() : end + 1;

        const std::size_t sep = line.find(' ');
        if (sep == std::string_view::npos) {
            continue;
        }

        const std::string_view key = line.substr(0, sep);
        std::size_t pos = sep + 1;
        while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t')) {
            ++pos;
        }

        uint64_t val = 0;
        auto [ptr, ec] = std::from_chars(line.data() + pos, line.data() + line.size(), val);
        if (ec != std::errc{}) {
            continue;
        }

        if (key == "pgpgin")
            vm.pgpgin = val;
        else if (key == "pgpgout")
            vm.pgpgout = val;
        else if (key == "pswpin")
            vm.pswpin = val;
        else if (key == "pswpout")
            vm.pswpout = val;
        else if (key == "pgfault")
            vm.pgfault = val;
        else if (key == "pgmajfault")
            vm.pgmajfault = val;
        else if (key == "oom_kill")
            vm.oom_kill = val;
        else if (key == "pgsteal_kswapd")
            vm.pgsteal_kswapd = val;
        else if (key == "pgsteal_direct")
            vm.pgsteal_direct = val;
        else if (key == "pgscan_kswapd")
            vm.pgscan_kswapd = val;
        else if (key == "pgscan_direct")
            vm.pgscan_direct = val;
    }

    return vm;
}

auto load_vmstat() -> std::expected<VmStat, FileError> {
    std::array<char, 8192> buf{};
    const auto data = read_file(VMSTAT_PATH, buf);
    return data ? std::expected<VmStat, FileError>{parse_vmstat(*data)}
                : std::unexpected{data.error()};
}

} // namespace memd
