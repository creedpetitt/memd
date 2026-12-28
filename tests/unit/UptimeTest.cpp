#include <gtest/gtest.h>

#include <string_view>

#include "telemetry/Uptime.hpp"

namespace {

TEST(UptimeTest, ParsesUptimeAndIdleSeconds) {
    const memd::Uptime u = memd::parse_uptime("38051.11 285154.07\n");

    EXPECT_DOUBLE_EQ(u.uptime_sec, 38051.11);
    EXPECT_DOUBLE_EQ(u.idle_sec, 285154.07);
}

TEST(UptimeTest, ParsesZeroValues) {
    const memd::Uptime u = memd::parse_uptime("0.00 0.00\n");

    EXPECT_DOUBLE_EQ(u.uptime_sec, 0.0);
    EXPECT_DOUBLE_EQ(u.idle_sec, 0.0);
}

} // namespace
