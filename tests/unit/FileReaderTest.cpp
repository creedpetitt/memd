#include <gtest/gtest.h>

#include <array>
#include <cstdio>
#include <string>
#include <unistd.h>

#include "core/Error.hpp"
#include "core/FileReader.hpp"

namespace {

TEST(FileReaderTest, ReturnsOpenErrorForMissingFile) {
    std::array<char, 64> buffer{};
    const auto result = memd::read_file("/tmp/memd_nonexistent_test_file_12345", buffer);

    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error(), memd::FileError::FileOpenError);
}

TEST(FileReaderTest, ReadsFileContentsIntoCallerBuffer) {
    char path[] = "/tmp/memd_file_reader_test_XXXXXX";
    const int fd = mkstemp(path);
    ASSERT_GE(fd, 0);

    constexpr std::string_view expected = "hello memd\nline2\n";
    ASSERT_EQ(write(fd, expected.data(), expected.size()), static_cast<ssize_t>(expected.size()));
    close(fd);

    std::array<char, 128> buffer{};
    const auto result = memd::read_file(path, buffer);
    std::remove(path);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, expected);
}

} // namespace
