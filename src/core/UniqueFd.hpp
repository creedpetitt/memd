#pragma once

#include <unistd.h>
#include <utility>

namespace memd {

class UniqueFd {
  public:
    explicit UniqueFd(const int fd = -1) : fd_(fd) {}
    ~UniqueFd() { reset(); }

    UniqueFd(const UniqueFd&) = delete;
    auto operator=(const UniqueFd&) -> UniqueFd& = delete;

    UniqueFd(UniqueFd&& other) noexcept : fd_(std::exchange(other.fd_, -1)) {}
    auto operator=(UniqueFd&& other) noexcept -> UniqueFd& {
        if (this != &other) {
            reset(std::exchange(other.fd_, -1));
        }
        return *this;
    }

    auto get() const -> int { return fd_; }
    explicit operator bool() const { return fd_ >= 0; }

    auto reset(const int new_fd = -1) -> void {
        if (fd_ >= 0) {
            close(fd_);
        }
        fd_ = new_fd;
    }

  private:
    int fd_ = -1;
};

} // namespace memd
