#pragma once

#include <expected>
#include <span>
#include <sys/epoll.h>

#include "core/Error.hpp"
#include "core/UniqueFd.hpp"

namespace memd::net {

class Epoll {
  public:
    static auto create() -> std::expected<Epoll, NetError>;

    auto add(int fd, uint32_t events) const -> std::expected<void, NetError>;
    auto modify(int fd, uint32_t events) const -> std::expected<void, NetError>;
    auto remove(int fd) const -> std::expected<void, NetError>;
    auto wait(std::span<epoll_event> events, int timeout_ms = -1) const
        -> std::expected<std::span<epoll_event>, NetError>;

  private:
    explicit Epoll(UniqueFd epoll_fd);

    UniqueFd epoll_fd_;
};

} // namespace memd::net
