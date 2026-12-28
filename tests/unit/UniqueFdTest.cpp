#include <gtest/gtest.h>

#include <fcntl.h>
#include <unistd.h>
#include <utility>

#include "core/UniqueFd.hpp"

namespace {

TEST(UniqueFdTest, DefaultConstructedIsInvalid) {
    const memd::UniqueFd fd;
    EXPECT_FALSE(fd);
    EXPECT_EQ(fd.get(), -1);
}

TEST(UniqueFdTest, ClosesOwnedFdOnDestruction) {
    int pipe_fds[2]{-1, -1};
    ASSERT_EQ(pipe(pipe_fds), 0);
    const int read_fd = pipe_fds[0];
    const int write_fd = pipe_fds[1];

    {
        const memd::UniqueFd owned_read(read_fd);
        EXPECT_TRUE(owned_read);
        EXPECT_EQ(owned_read.get(), read_fd);
        EXPECT_NE(fcntl(read_fd, F_GETFD), -1);
    }

    EXPECT_EQ(fcntl(read_fd, F_GETFD), -1);
    close(write_fd);
}

TEST(UniqueFdTest, MoveTransfersOwnership) {
    int pipe_fds[2]{-1, -1};
    ASSERT_EQ(pipe(pipe_fds), 0);

    memd::UniqueFd first(pipe_fds[0]);
    const int raw_fd = first.get();

    memd::UniqueFd second(std::move(first));
    EXPECT_FALSE(first);
    EXPECT_EQ(first.get(), -1);
    EXPECT_TRUE(second);
    EXPECT_EQ(second.get(), raw_fd);

    memd::UniqueFd third;
    third = std::move(second);
    EXPECT_FALSE(second);
    EXPECT_TRUE(third);
    EXPECT_EQ(third.get(), raw_fd);

    third.reset();
    EXPECT_FALSE(third);
    EXPECT_EQ(fcntl(raw_fd, F_GETFD), -1);
    close(pipe_fds[1]);
}

} // namespace
