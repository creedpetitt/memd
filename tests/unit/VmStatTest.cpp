#include <gtest/gtest.h>

#include <string_view>

#include "telemetry/VmStat.hpp"

namespace {

constexpr std::string_view SAMPLE_VMSTAT = R"(nr_free_pages 323666
nr_dirty 2501
pgpgin 21206514
pgpgout 44057182
pswpin 1056563
pswpout 2464180
pgfault 211617047
pgmajfault 1161796
oom_kill 3
pgsteal_kswapd 7231901
pgsteal_direct 481580
pgscan_kswapd 10112923
pgscan_direct 773782
)";

TEST(VmStatTest, ParsesVmCountersAndIgnoresOtherKeys) {
    const memd::VmStat vm = memd::parse_vmstat(SAMPLE_VMSTAT);

    EXPECT_EQ(vm.pgpgin, 21206514U);
    EXPECT_EQ(vm.pgpgout, 44057182U);
    EXPECT_EQ(vm.pswpin, 1056563U);
    EXPECT_EQ(vm.pswpout, 2464180U);
    EXPECT_EQ(vm.pgfault, 211617047U);
    EXPECT_EQ(vm.pgmajfault, 1161796U);
    EXPECT_EQ(vm.oom_kill, 3U);
    EXPECT_EQ(vm.pgsteal_kswapd, 7231901U);
    EXPECT_EQ(vm.pgsteal_direct, 481580U);
    EXPECT_EQ(vm.pgscan_kswapd, 10112923U);
    EXPECT_EQ(vm.pgscan_direct, 773782U);
}

TEST(VmStatTest, DefaultsMissingFieldsToZero) {
    const memd::VmStat vm = memd::parse_vmstat("pgfault 123\n");

    EXPECT_EQ(vm.pgfault, 123U);
    EXPECT_EQ(vm.pgmajfault, 0U);
    EXPECT_EQ(vm.oom_kill, 0U);
}

} // namespace
