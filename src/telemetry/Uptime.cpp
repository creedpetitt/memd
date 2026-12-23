#include "Uptime.hpp"

#include <charconv>
#include <string_view>

#include "core/FileReader.hpp"

namespace memd {
auto parse_uptime(const std::string_view data) -> Uptime {
    double uptime_t = 0;

    const char* const end = data.data() + data.size();
    auto [ptr, ec] = std::from_chars(data.data(), end, uptime_t);

    double idle_t = 0;
    std::from_chars(ptr + 1, end, idle_t);

    return Uptime{
        .uptime_sec = uptime_t,
        .idle_sec = idle_t,
    };
}

auto load_uptime() -> std::expected<Uptime, FileError> {
    std::array<char, 64> uptime_buf{};

    const auto data = read_file(UPTIME_PATH, uptime_buf);
    return data ? std::expected<Uptime, FileError>{parse_uptime(*data)}
                : std::unexpected{data.error()};
}
} // namespace memd
