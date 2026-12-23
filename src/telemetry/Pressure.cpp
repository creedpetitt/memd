#include "telemetry/Pressure.hpp"

#include <array>
#include <charconv>

#include "core/FileReader.hpp"

namespace memd {
namespace {

template <typename T>
auto parse_field(const std::string_view line, const std::string_view key) -> std::optional<T> {
    const std::size_t pos = line.find(key);
    if (pos == std::string_view::npos || (pos > 0 && line[pos - 1] != ' ')) {
        return std::nullopt;
    }
    T val{};
    const auto [ptr, ec] =
        std::from_chars(line.data() + pos + key.size(), line.data() + line.size(), val);
    return ec == std::errc{} ? std::optional<T>{val} : std::nullopt;
}

auto parse_psi_line(const std::string_view line) -> std::optional<PsiMetrics> {
    const auto a10 = parse_field<double>(line, "avg10=");
    const auto a60 = parse_field<double>(line, "avg60=");
    const auto a300 = parse_field<double>(line, "avg300=");
    const auto tot = parse_field<std::uint64_t>(line, "total=");
    if (!a10 && !a60 && !a300 && !tot) {
        return std::nullopt;
    }
    return PsiMetrics{.avg10 = a10.value_or(0.0),
                      .avg60 = a60.value_or(0.0),
                      .avg300 = a300.value_or(0.0),
                      .total_us = tot.value_or(0)};
}

} // namespace

auto parse_pressure(const std::string_view data) -> ResourcePressure {
    ResourcePressure pressure{};
    for (std::size_t start = 0; start < data.size();) {
        const std::size_t end = data.find('\n', start);
        const std::string_view line =
            end == std::string_view::npos ? data.substr(start) : data.substr(start, end - start);
        start = end == std::string_view::npos ? data.size() : end + 1;

        if (line.starts_with("some ")) {
            pressure.some = parse_psi_line(line);
        } else if (line.starts_with("full ")) {
            pressure.full = parse_psi_line(line);
        }
    }
    return pressure;
}

auto load_pressure(const PressureType p) -> std::expected<ResourcePressure, FileError> {
    const std::string_view path = p == PressureType::Cpu   ? PSI_CPU_PATH
                                  : p == PressureType::Mem ? PSI_MEM_PATH
                                                           : PSI_IO_PATH;
    std::array<char, 1024> info{};
    const auto data = read_file(path, info);
    return data ? std::expected<ResourcePressure, FileError>{parse_pressure(*data)}
                : std::unexpected{data.error()};
}

} // namespace memd
