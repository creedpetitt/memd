#include <gtest/gtest.h>

#include <string_view>

#include "telemetry/MemInfo.hpp"

namespace {

constexpr std::string_view SAMPLE_MEMINFO = R"(MemTotal:       16384000 kB
MemFree:         2048000 kB
MemAvailable:    8192000 kB
Buffers:          512000 kB
Cached:          4096000 kB
SwapCached:         1024 kB
Active:          6000000 kB
Inactive:        3000000 kB
Active(anon):    4000000 kB
Inactive(anon):   500000 kB
Active(file):    2000000 kB
Inactive(file):  2500000 kB
Unevictable:           0 kB
Mlocked:               0 kB
SwapTotal:       2097152 kB
SwapFree:        2097152 kB
Zswap:               128 kB
Zswapped:            256 kB
Dirty:                64 kB
Writeback:             0 kB
AnonPages:       4200000 kB
Mapped:           800000 kB
Shmem:            300000 kB
KReclaimable:     400000 kB
Slab:             600000 kB
SReclaimable:     400000 kB
SUnreclaim:       200000 kB
KernelStack:       16384 kB
PageTables:        49152 kB
CommitLimit:    10289152 kB
Committed_AS:    9000000 kB
VmallocTotal:   34359738367 kB
VmallocUsed:       65536 kB
VmallocChunk:          0 kB
Percpu:            12288 kB
DirectMap4k:      500000 kB
DirectMap2M:    16000000 kB
)";

TEST(MemInfoTest, ParsesCoreAndOptionalFields) {
    const memd::MemInfo info = memd::parse_mem_info(SAMPLE_MEMINFO);

    EXPECT_EQ(info.mem_total_kb, 16384000U);
    EXPECT_EQ(info.mem_free_kb, 2048000U);
    EXPECT_EQ(info.mem_available_kb, 8192000U);
    EXPECT_EQ(info.cached_kb, 4096000U);
    EXPECT_EQ(info.swap_cached_kb, 1024U);
    EXPECT_EQ(info.active_anon_kb, 4000000U);
    EXPECT_EQ(info.active_file_kb, 2000000U);
    EXPECT_EQ(info.committed_as_kb, 9000000U);
    EXPECT_EQ(info.percpu_kb, 12288U);

    ASSERT_TRUE(info.zswap_kb.has_value());
    EXPECT_EQ(*info.zswap_kb, 128U);
    ASSERT_TRUE(info.kreclaimable_kb.has_value());
    EXPECT_EQ(*info.kreclaimable_kb, 400000U);
}

TEST(MemInfoTest, DoesNotCollideSubstringsOrCrashOnMissingFields) {
    constexpr std::string_view partial = "SwapCached: 1024 kB\n";
    const memd::MemInfo info = memd::parse_mem_info(partial);

    EXPECT_EQ(info.swap_cached_kb, 1024U);
    EXPECT_EQ(info.cached_kb, 0U);
    EXPECT_EQ(info.mem_total_kb, 0U);
    EXPECT_FALSE(info.zswap_kb.has_value());
    EXPECT_FALSE(info.kreclaimable_kb.has_value());
}

} // namespace
