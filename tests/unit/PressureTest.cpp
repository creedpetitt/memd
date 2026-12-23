#include <gtest/gtest.h>

#include <string_view>

#include "telemetry/Pressure.hpp"

namespace {

constexpr std::string_view SAMPLE_PRESSURE = "some avg10=1.25 avg60=2.50 avg300=3.75 total=123456\n"
                                             "full avg10=0.10 avg60=0.20 avg300=0.30 total=7890\n";

constexpr std::string_view SAMPLE_CPU_PRESSURE_NO_FULL =
    "some avg10=0.26 avg60=0.23 avg300=0.24 total=58149029\n";

TEST(PressureTest, ParsesSomeAndFullLinesIndependently) {
    const memd::ResourcePressure pressure = memd::parse_pressure(SAMPLE_PRESSURE);

    ASSERT_TRUE(pressure.some.has_value());
    EXPECT_DOUBLE_EQ(pressure.some->avg10, 1.25);
    EXPECT_DOUBLE_EQ(pressure.some->avg60, 2.50);
    EXPECT_DOUBLE_EQ(pressure.some->avg300, 3.75);
    EXPECT_EQ(pressure.some->total_us, 123456U);

    ASSERT_TRUE(pressure.full.has_value());
    EXPECT_DOUBLE_EQ(pressure.full->avg10, 0.10);
    EXPECT_DOUBLE_EQ(pressure.full->avg60, 0.20);
    EXPECT_DOUBLE_EQ(pressure.full->avg300, 0.30);
    EXPECT_EQ(pressure.full->total_us, 7890U);
}

TEST(PressureTest, AllowsMissingFullLineWithoutFailure) {
    const memd::ResourcePressure pressure = memd::parse_pressure(SAMPLE_CPU_PRESSURE_NO_FULL);

    ASSERT_TRUE(pressure.some.has_value());
    EXPECT_DOUBLE_EQ(pressure.some->avg10, 0.26);
    EXPECT_DOUBLE_EQ(pressure.some->avg60, 0.23);
    EXPECT_DOUBLE_EQ(pressure.some->avg300, 0.24);
    EXPECT_EQ(pressure.some->total_us, 58149029U);

    EXPECT_FALSE(pressure.full.has_value());
}

} // namespace
