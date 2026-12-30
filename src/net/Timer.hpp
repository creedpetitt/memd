#pragma once

#include <expected>

#include "core/Error.hpp"
#include "core/UniqueFd.hpp"

namespace memd::net {

auto create_timer(int interval_ms) -> std::expected<UniqueFd, NetError>;

} // namespace memd::net
