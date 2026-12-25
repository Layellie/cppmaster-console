#pragma once

#include <chrono>

// Days since 1970-01-01 in the learner's *local* calendar. Review intervals
// and the daily goal both think in calendar days rather than 24-hour spans:
// a question answered at 20:00 yesterday must already be due at 09:00 today.
[[nodiscard]] int localDayNumber(std::chrono::system_clock::time_point when);
[[nodiscard]] int currentLocalDay();
