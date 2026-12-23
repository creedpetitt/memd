#include "telemetry/MemInfo.hpp"

#include <array>
#include <charconv>

#include "core/FileReader.hpp"

namespace memd {

auto parse_mem_info(const std::string_view data) -> MemInfo {
    MemInfo info{};

    for (std::size_t start = 0; start < data.size();) {
        const std::size_t end = data.find('\n', start);
        const std::string_view line =
            end == std::string_view::npos ? data.substr(start) : data.substr(start, end - start);
        start = end == std::string_view::npos ? data.size() : end + 1;

        const std::size_t colon = line.find(':');
        if (colon == std::string_view::npos) {
            continue;
        }

        const std::string_view key = line.substr(0, colon);
        std::size_t pos = colon + 1;
        while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t')) {
            ++pos;
        }

        uint64_t val = 0;
        auto [ptr, ec] = std::from_chars(line.data() + pos, line.data() + line.size(), val);
        if (ec != std::errc{}) {
            continue;
        }

        if (key == "MemTotal")
            info.mem_total_kb = val;
        else if (key == "MemFree")
            info.mem_free_kb = val;
        else if (key == "MemAvailable")
            info.mem_available_kb = val;
        else if (key == "Buffers")
            info.buffers_kb = val;
        else if (key == "Cached")
            info.cached_kb = val;
        else if (key == "SwapCached")
            info.swap_cached_kb = val;
        else if (key == "Active")
            info.active_kb = val;
        else if (key == "Inactive")
            info.inactive_kb = val;
        else if (key == "Active(anon)")
            info.active_anon_kb = val;
        else if (key == "Inactive(anon)")
            info.inactive_anon_kb = val;
        else if (key == "Active(file)")
            info.active_file_kb = val;
        else if (key == "Inactive(file)")
            info.inactive_file_kb = val;
        else if (key == "Unevictable")
            info.unevictable_kb = val;
        else if (key == "Mlocked")
            info.mlocked_kb = val;
        else if (key == "SwapTotal")
            info.swap_total_kb = val;
        else if (key == "SwapFree")
            info.swap_free_kb = val;
        else if (key == "Dirty")
            info.dirty_kb = val;
        else if (key == "Writeback")
            info.writeback_kb = val;
        else if (key == "AnonPages")
            info.anon_pages_kb = val;
        else if (key == "Mapped")
            info.mapped_kb = val;
        else if (key == "Shmem")
            info.shmem_kb = val;
        else if (key == "Slab")
            info.slab_kb = val;
        else if (key == "SReclaimable")
            info.sreclaimable_kb = val;
        else if (key == "SUnreclaim")
            info.sunreclaim_kb = val;
        else if (key == "KernelStack")
            info.kernel_stack_kb = val;
        else if (key == "PageTables")
            info.page_tables_kb = val;
        else if (key == "CommitLimit")
            info.commit_limit_kb = val;
        else if (key == "Committed_AS")
            info.committed_as_kb = val;
        else if (key == "Percpu")
            info.percpu_kb = val;
        else if (key == "Zswap")
            info.zswap_kb = val;
        else if (key == "Zswapped")
            info.zswapped_kb = val;
        else if (key == "KReclaimable")
            info.kreclaimable_kb = val;
    }

    return info;
}

auto load_mem_info() -> std::expected<MemInfo, FileError> {
    std::array<char, 1024 * 4> info{};
    const auto data = read_file(MEM_INFO_PATH, info);
    return data ? std::expected<MemInfo, FileError>{parse_mem_info(*data)}
                : std::unexpected{data.error()};
}

} // namespace memd
