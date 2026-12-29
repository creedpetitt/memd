#pragma once

#include <expected>
#include <netinet/in.h>
#include <optional>
#include <string_view>

#include "core/Error.hpp"
#include "core/UniqueFd.hpp"

namespace memd::net {

auto set_nonblocking(int fd) -> std::expected<void, NetError>;
auto tcp_socket_init() -> std::expected<UniqueFd, NetError>;
auto tcp_bind(int fd, const sockaddr_in& addr) -> std::expected<void, NetError>;
auto tcp_listen(int fd) -> std::expected<void, NetError>;
auto tcp_accept(int fd, sockaddr_in* addr = nullptr)
    -> std::expected<std::optional<UniqueFd>, NetError>;
auto tcp_receive(int fd, void* buf, size_t size) -> std::expected<std::optional<size_t>, NetError>;
auto tcp_send(int fd, std::string_view data) -> std::expected<size_t, NetError>;
auto address_init(const char* host, uint16_t port) -> std::expected<sockaddr_in, NetError>;
auto tcp_start(uint16_t port, const char* host = "127.0.0.1") -> std::expected<UniqueFd, NetError>;

} // namespace memd::net
