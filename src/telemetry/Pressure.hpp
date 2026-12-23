#pragma once

#include <cstdint>
#include <expected>
#include <optional>
#include <string_view>

#include "core/Error.hpp"

namespace memd {

enum class PressureType {
    Cpu,
    Mem,
    Io,
};

constexpr std::string_view PSI_CPU_PATH = "/proc/pressure/cpu";
constexpr std::string_view PSI_MEM_PATH = "/proc/pressure/memory";
constexpr std::string_view PSI_IO_PATH = "/proc/pressure/io";

struct PsiMetrics {
    double avg10{0.0};
    double avg60{0.0};
    double avg300{0.0};
    std::uint64_t total_us{0};
};

struct ResourcePressure {
    std::optional<PsiMetrics> some;
    std::optional<PsiMetrics> full;
};

auto parse_pressure(std::string_view data) -> ResourcePressure;
auto load_pressure(PressureType p) -> std::expected<ResourcePressure, FileError>;

} // namespace memd
