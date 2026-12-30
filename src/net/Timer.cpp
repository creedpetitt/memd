#include "net/Timer.hpp"

#include <sys/timerfd.h>

namespace memd::net {

auto create_timer(const int interval_ms) -> std::expected<UniqueFd, NetError> {
    UniqueFd tfd(timerfd_create(CLOCK_MONOTONIC, TFD_NONBLOCK | TFD_CLOEXEC));
    if (!tfd) {
        return std::unexpected{NetError::TimerCreateFailed};
    }

    itimerspec ts{};
    ts.it_interval.tv_sec = interval_ms / 1000;
    ts.it_interval.tv_nsec = (interval_ms % 1000) * 1'000'000;
    ts.it_value = ts.it_interval;

    if (timerfd_settime(tfd.get(), 0, &ts, nullptr) == -1) {
        return std::unexpected{NetError::TimerSetFailed};
    }

    return tfd;
}

} // namespace memd::net
