#include "telemetry/Stat.hpp"

#include <array>
#include <charconv>

#include "core/FileReader.hpp"

namespace memd {
namespace {

auto next_u64(std::string_view& rest) -> uint64_t {
    while (!rest.empty() && (rest.front() == ' ' || rest.front() == '\t')) {
        rest.remove_prefix(1);
    }
    uint64_t val = 0;
    const auto [ptr, ec] = std::from_chars(rest.data(), rest.data() + rest.size(), val);
    if (ec != std::errc{}) {
        return 0;
    }
    rest.remove_prefix(static_cast<std::size_t>(ptr - rest.data()));
    return val;
}

} // namespace

auto parse_stat(const std::string_view data) -> SystemStat {
    SystemStat stat{};

    for (std::size_t start = 0; start < data.size();) {
        const std::size_t end = data.find('\n', start);
        const std::string_view line =
            end == std::string_view::npos ? data.substr(start) : data.substr(start, end - start);
        start = end == std::string_view::npos ? data.size() : end + 1;

        if (line.starts_with("cpu ")) {
            std::string_view rest = line.substr(4);
            stat.cpu.user = next_u64(rest);
            stat.cpu.nice = next_u64(rest);
            stat.cpu.system = next_u64(rest);
            stat.cpu.idle = next_u64(rest);
            stat.cpu.iowait = next_u64(rest);
            stat.cpu.irq = next_u64(rest);
            stat.cpu.softirq = next_u64(rest);
            stat.cpu.steal = next_u64(rest);
        } else if (line.starts_with("ctxt ")) {
            std::string_view rest = line.substr(5);
            stat.ctxt = next_u64(rest);
        } else if (line.starts_with("btime ")) {
            std::string_view rest = line.substr(6);
            stat.boot_time = next_u64(rest);
        } else if (line.starts_with("processes ")) {
            std::string_view rest = line.substr(10);
            stat.processes = next_u64(rest);
        } else if (line.starts_with("procs_running ")) {
            std::string_view rest = line.substr(14);
            stat.procs_running = next_u64(rest);
        } else if (line.starts_with("procs_blocked ")) {
            std::string_view rest = line.substr(14);
            stat.procs_blocked = next_u64(rest);
        }
    }

    return stat;
}

auto load_stat() -> std::expected<SystemStat, FileError> {
    std::array<char, 16384> buf{};
    const auto data = read_file(STAT_PATH, buf);
    return data ? std::expected<SystemStat, FileError>{parse_stat(*data)}
                : std::unexpected{data.error()};
}

} // namespace memd
