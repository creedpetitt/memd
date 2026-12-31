#include "net/Http.hpp"

#include <algorithm>
#include <cctype>

namespace memd::net {
namespace {

auto trim_whitespace(std::string_view s) -> std::string_view {
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) {
        s.remove_prefix(1);
    }
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t')) {
        s.remove_suffix(1);
    }
    return s;
}

auto iequals(const std::string_view a, const std::string_view b) -> bool {
    return std::ranges::equal(a, b, [](const unsigned char ca, const unsigned char cb) -> bool {
        return std::tolower(ca) == std::tolower(cb);
    });
}

auto has_token_ci(std::string_view header_val, const std::string_view target) -> bool {
    while (!header_val.empty()) {
        const std::size_t comma = header_val.find(',');
        const std::string_view tok = trim_whitespace(
            comma == std::string_view::npos ? header_val : header_val.substr(0, comma));
        if (iequals(tok, target)) {
            return true;
        }
        if (comma == std::string_view::npos) {
            break;
        }
        header_val.remove_prefix(comma + 1);
    }
    return false;
}

auto next_line(std::string_view& rest) -> std::string_view {
    const std::size_t nl = rest.find('\n');
    std::string_view line = nl == std::string_view::npos ? rest : rest.substr(0, nl);
    rest = nl == std::string_view::npos ? std::string_view{} : rest.substr(nl + 1);
    if (!line.empty() && line.back() == '\r') {
        line.remove_suffix(1);
    }
    return line;
}

} // namespace

auto create_http_response(const std::string_view json, const bool keep_alive) -> std::string {
    const std::string len = std::to_string(json.size());
    const std::string_view conn = keep_alive ? "keep-alive" : "close";

    std::string res;
    res.reserve(96 + len.size() + conn.size() + json.size());
    res.append("HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nContent-Length: ");
    res.append(len);
    res.append("\r\nConnection: ");
    res.append(conn);
    res.append("\r\n\r\n");
    res.append(json);
    return res;
}

auto not_found_response(const bool keep_alive) -> std::string_view {
    return keep_alive
               ? "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\nConnection: keep-alive\r\n\r\n"
               : "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
}

auto parse_http_request(std::string_view raw) -> HttpRequest {
    const std::string_view req_line = next_line(raw);
    constexpr std::string_view prefix = "GET ";
    if (!req_line.starts_with(prefix)) {
        return {};
    }

    const std::size_t path_end = req_line.find(' ', prefix.size());
    if (path_end == std::string_view::npos || path_end == prefix.size()) {
        return {};
    }

    const std::string_view path = req_line.substr(prefix.size(), path_end - prefix.size());
    const std::string_view version = trim_whitespace(req_line.substr(path_end + 1));
    bool keep_alive = version.starts_with("HTTP/1.1");

    while (!raw.empty()) {
        const std::string_view line = next_line(raw);
        if (line.empty()) {
            break;
        }
        const std::size_t colon = line.find(':');
        if (colon == std::string_view::npos) {
            continue;
        }
        if (iequals(line.substr(0, colon), "connection")) {
            const std::string_view val = line.substr(colon + 1);
            if (has_token_ci(val, "close")) {
                keep_alive = false;
            } else if (has_token_ci(val, "keep-alive")) {
                keep_alive = true;
            }
        }
    }

    return HttpRequest{.path = path, .keep_alive = keep_alive};
}

} // namespace memd::net
