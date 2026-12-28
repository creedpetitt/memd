#include <gtest/gtest.h>

#include <string_view>

#include "telemetry/Stat.hpp"

namespace {

constexpr std::string_view SAMPLE_STAT = R"(cpu  1400485 364011 434718 29267023 58318 0 41276 0 0 0
cpu0 165592 41969 59005 3635905 8049 0 19995 0 0 0
cpu1 176944 45472 53486 3651649 8195 0 4459 0 0 0
intr 211369548 0 6
ctxt 400953982
btime 1797870312
processes 116022
procs_running 4
procs_blocked 2
softirq 110541341 8079313
)";

TEST(StatTest, ParsesAggregateCpuAndSystemCounters) {
    const memd::SystemStat stat = memd::parse_stat(SAMPLE_STAT);

    EXPECT_EQ(stat.cpu.user, 1400485U);
    EXPECT_EQ(stat.cpu.nice, 364011U);
    EXPECT_EQ(stat.cpu.system, 434718U);
    EXPECT_EQ(stat.cpu.idle, 29267023U);
    EXPECT_EQ(stat.cpu.iowait, 58318U);
    EXPECT_EQ(stat.cpu.irq, 0U);
    EXPECT_EQ(stat.cpu.softirq, 41276U);
    EXPECT_EQ(stat.cpu.steal, 0U);

    EXPECT_EQ(stat.ctxt, 400953982U);
    EXPECT_EQ(stat.boot_time, 1797870312U);
    EXPECT_EQ(stat.processes, 116022U);
    EXPECT_EQ(stat.procs_running, 4U);
    EXPECT_EQ(stat.procs_blocked, 2U);
}

TEST(StatTest, DefaultsMissingFieldsToZero) {
    const memd::SystemStat stat = memd::parse_stat("ctxt 42\n");

    EXPECT_EQ(stat.cpu.user, 0U);
    EXPECT_EQ(stat.ctxt, 42U);
    EXPECT_EQ(stat.procs_running, 0U);
}

} // namespace
