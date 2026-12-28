#include <gtest/gtest.h>

#include <string_view>

#include "telemetry/LoadAvg.hpp"

namespace {

TEST(LoadAvgTest, ParsesLoadAveragesAndThreadCounts) {
    const memd::LoadAvg la = memd::parse_loadavg("1.15 1.67 1.65 4/1592 25\n");

    EXPECT_DOUBLE_EQ(la.load1, 1.15);
    EXPECT_DOUBLE_EQ(la.load5, 1.67);
    EXPECT_DOUBLE_EQ(la.load15, 1.65);
    EXPECT_EQ(la.running_threads, 4);
    EXPECT_EQ(la.total_threads, 1592);
}

TEST(LoadAvgTest, ParsesMultiDigitRunningThreads) {
    const memd::LoadAvg la = memd::parse_loadavg("0.05 0.12 0.08 12/345 9999\n");

    EXPECT_DOUBLE_EQ(la.load1, 0.05);
    EXPECT_DOUBLE_EQ(la.load5, 0.12);
    EXPECT_DOUBLE_EQ(la.load15, 0.08);
    EXPECT_EQ(la.running_threads, 12);
    EXPECT_EQ(la.total_threads, 345);
}

} // namespace
