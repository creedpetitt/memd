#pragma once

#include <string>
#include <string_view>

namespace memd::net {

struct HttpRequest {
    std::string_view path;
    bool keep_alive = false;
};

auto create_http_response(std::string_view json, bool keep_alive = false) -> std::string;
auto not_found_response(bool keep_alive = false) -> std::string_view;
auto parse_http_request(std::string_view raw) -> HttpRequest;

} // namespace memd::net
