#include "net/Epoll.hpp"

#include <cerrno>
#include <utility>

namespace memd::net {

Epoll::Epoll(UniqueFd epoll_fd) : epoll_fd_(std::move(epoll_fd)) {}

auto Epoll::create() -> std::expected<Epoll, NetError> {
    UniqueFd epoll_fd(epoll_create1(EPOLL_CLOEXEC));
    if (!epoll_fd) {
        return std::unexpected{NetError::EpollCreateFailed};
    }
    return Epoll(std::move(epoll_fd));
}

auto Epoll::add(const int fd, const uint32_t events) const -> std::expected<void, NetError> {
    epoll_event ev{.events = events, .data = {.fd = fd}};
    if (epoll_ctl(epoll_fd_.get(), EPOLL_CTL_ADD, fd, &ev) == -1) {
        return std::unexpected{NetError::EpollCtlFailed};
    }
    return {};
}

auto Epoll::modify(const int fd, const uint32_t events) const -> std::expected<void, NetError> {
    epoll_event ev{.events = events, .data = {.fd = fd}};
    if (epoll_ctl(epoll_fd_.get(), EPOLL_CTL_MOD, fd, &ev) == -1) {
        return std::unexpected{NetError::EpollCtlFailed};
    }
    return {};
}

auto Epoll::remove(const int fd) const -> std::expected<void, NetError> {
    if (epoll_ctl(epoll_fd_.get(), EPOLL_CTL_DEL, fd, nullptr) == -1) {
        return std::unexpected{NetError::EpollCtlFailed};
    }
    return {};
}

auto Epoll::wait(const std::span<epoll_event> events, const int timeout_ms) const
    -> std::expected<std::span<epoll_event>, NetError> {
    for (;;) {
        const int fds =
            epoll_wait(epoll_fd_.get(), events.data(), static_cast<int>(events.size()), timeout_ms);

        if (fds == -1) {
            if (errno == EINTR) {
                continue;
            }
            return std::unexpected{NetError::EpollWaitFailed};
        }
        return events.first(static_cast<size_t>(fds));
    }
}

} // namespace memd::net
