#include "LoadAvg.hpp"

#include <charconv>
#include <string_view>

#include "core/FileReader.hpp"

namespace memd {
auto parse_loadavg(const std::string_view data) -> LoadAvg {

    double load1 = 0.0;
    double load5 = 0.0;
    double load15 = 0.0;
    int running_threads = 0.0;
    int total_threads = 0.0;

    const char* const end = data.data() + data.size();

    auto [p1, ec1] = std::from_chars(data.data(), end, load1);
    if (ec1 != std::errc{} || p1 >= end) { /* handle error */
    }

    auto [p5, ec5] = std::from_chars(p1 + 1, end, load5);
    if (ec5 != std::errc{} || p5 >= end) { /* handle error */
    }

    auto [p15, ec15] = std::from_chars(p5 + 1, end, load15);
    if (ec15 != std::errc{}) { /* handle error */
    }

    auto [p_rt, ec_rt] = std::from_chars(p15 + 1, end, running_threads);
    if (ec_rt != std::errc{}) { /* handle error */
    }

    auto [_, ec_tt] = std::from_chars(p_rt + 1, end, total_threads);
    if (ec_tt != std::errc{}) { /* handle error */
    }

    return LoadAvg{
        .load1 = load1,
        .load5 = load5,
        .load15 = load15,
        .running_threads = running_threads,
        .total_threads = total_threads,
    };
}

auto load_loadavg() -> std::expected<LoadAvg, FileError> {
    std::array<char, 64> uptime_buf{};

    const auto data = read_file(LOAD_AVG_PATH, uptime_buf);
    return data ? std::expected<LoadAvg, FileError>{parse_loadavg(*data)}
                : std::unexpected{data.error()};
}
} // namespace memd