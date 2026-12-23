#pragma once

#include <cstdint>
#include <expected>
#include <optional>
#include <string_view>

#include "core/Error.hpp"

namespace memd {

constexpr std::string_view MEM_INFO_PATH = "/proc/meminfo";

struct MemInfo {
    uint64_t mem_total_kb = 0;
    uint64_t mem_free_kb = 0;
    uint64_t mem_available_kb = 0;
    uint64_t buffers_kb = 0;
    uint64_t cached_kb = 0;
    uint64_t swap_cached_kb = 0;
    uint64_t active_kb = 0;
    uint64_t inactive_kb = 0;
    uint64_t active_anon_kb = 0;
    uint64_t inactive_anon_kb = 0;
    uint64_t active_file_kb = 0;
    uint64_t inactive_file_kb = 0;
    uint64_t unevictable_kb = 0;
    uint64_t mlocked_kb = 0;
    uint64_t swap_total_kb = 0;
    uint64_t swap_free_kb = 0;
    uint64_t dirty_kb = 0;
    uint64_t writeback_kb = 0;
    uint64_t anon_pages_kb = 0;
    uint64_t mapped_kb = 0;
    uint64_t shmem_kb = 0;
    uint64_t slab_kb = 0;
    uint64_t sreclaimable_kb = 0;
    uint64_t sunreclaim_kb = 0;
    uint64_t kernel_stack_kb = 0;
    uint64_t page_tables_kb = 0;
    uint64_t commit_limit_kb = 0;
    uint64_t committed_as_kb = 0;
    uint64_t percpu_kb = 0;

    std::optional<uint64_t> zswap_kb;
    std::optional<uint64_t> zswapped_kb;
    std::optional<uint64_t> kreclaimable_kb;
};

auto parse_mem_info(std::string_view data) -> MemInfo;
auto load_mem_info() -> std::expected<MemInfo, FileError>;

} // namespace memd
