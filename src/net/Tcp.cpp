#include "net/Tcp.hpp"

#include <arpa/inet.h>
#include <cerrno>
#include <fcntl.h>
#include <sys/socket.h>
#include <utility>

namespace memd::net {

auto set_nonblocking(const int fd) -> std::expected<void, NetError> {
    const int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1) {
        return std::unexpected{NetError::SetNonblockingFailed};
    }
    if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1) {
        return std::unexpected{NetError::SetNonblockingFailed};
    }
    return {};
}

auto tcp_socket_init() -> std::expected<UniqueFd, NetError> {
    UniqueFd fd(socket(AF_INET, SOCK_STREAM, 0));
    if (!fd) {
        return std::unexpected{NetError::SocketCreateFailed};
    }

    if (const auto res = set_nonblocking(fd.get()); !res) {
        return std::unexpected{res.error()};
    }
    return fd;
}

auto tcp_bind(const int fd, const sockaddr_in& addr) -> std::expected<void, NetError> {
    if (bind(fd, reinterpret_cast<const struct sockaddr*>(&addr), sizeof(addr)) == -1) {
        return std::unexpected{NetError::BindFailed};
    }
    return {};
}

auto tcp_listen(const int fd) -> std::expected<void, NetError> {
    if (listen(fd, SOMAXCONN) == -1) {
        return std::unexpected{NetError::ListenFailed};
    }
    return {};
}

auto tcp_accept(const int fd, sockaddr_in* addr)
    -> std::expected<std::optional<UniqueFd>, NetError> {
    for (;;) {
        socklen_t addr_len = sizeof(struct sockaddr_in);
        UniqueFd client_fd(accept4(fd, reinterpret_cast<struct sockaddr*>(addr),
                                   addr != nullptr ? &addr_len : nullptr,
                                   SOCK_NONBLOCK | SOCK_CLOEXEC));

        if (!client_fd) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                return std::optional<UniqueFd>{std::nullopt};
            }
            if (errno == EINTR || errno == ECONNABORTED) {
                continue;
            }
            return std::unexpected{NetError::AcceptFailed};
        }

        return std::optional{std::move(client_fd)};
    }
}

auto tcp_receive(const int fd, void* buf, const size_t size)
    -> std::expected<std::optional<size_t>, NetError> {
    for (;;) {
        const ssize_t received = recv(fd, buf, size, 0);
        if (received == -1) {
            if (errno == EINTR) {
                continue;
            }
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                return std::optional<size_t>{std::nullopt};
            }
            return std::unexpected{NetError::ReceiveFailed};
        }
        return std::optional{static_cast<size_t>(received)};
    }
}

auto tcp_send(const int fd, const std::string_view data) -> std::expected<size_t, NetError> {
    const ssize_t sent = send(fd, data.data(), data.size(), MSG_NOSIGNAL);
    if (sent == -1) {
        return std::unexpected{NetError::SendFailed};
    }
    return static_cast<size_t>(sent);
}

auto address_init(const char* host, const uint16_t port) -> std::expected<sockaddr_in, NetError> {
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    if (host == nullptr) {
        addr.sin_addr.s_addr = htonl(INADDR_ANY);
    } else if (inet_pton(AF_INET, host, &addr.sin_addr) <= 0) {
        return std::unexpected{NetError::InvalidAddress};
    }
    return addr;
}

auto tcp_start(const uint16_t port, const char* host) -> std::expected<UniqueFd, NetError> {
    auto fd = tcp_socket_init();
    if (!fd) {
        return std::unexpected{fd.error()};
    }

    constexpr int opt = 1;
    if (setsockopt(fd->get(), SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
        return std::unexpected{NetError::SocketOptionFailed};
    }

    const auto addr = address_init(host, port);
    if (!addr) {
        return std::unexpected{addr.error()};
    }

    if (const auto res = tcp_bind(fd->get(), *addr); !res) {
        return std::unexpected{res.error()};
    }

    if (const auto res = tcp_listen(fd->get()); !res) {
        return std::unexpected{res.error()};
    }

    return fd;
}

} // namespace memd::net
