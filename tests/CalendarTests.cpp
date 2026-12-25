#include "Calendar.h"

#include <chrono>
#include <ctime>

#include "TestRunner.h"

TEST_CASE(Calendar_DayChangesAtLocalMidnightNotAfterTwentyFourHours) {
    std::tm evening{};
    evening.tm_year = 126;  // 2026
    evening.tm_mon = 2;
    evening.tm_mday = 10;
    evening.tm_hour = 23;
    evening.tm_min = 30;
    evening.tm_isdst = -1;
    const auto lateEvening = std::chrono::system_clock::from_time_t(std::mktime(&evening));
    const int day = localDayNumber(lateEvening);
    CHECK(localDayNumber(lateEvening - std::chrono::hours{20}) == day);
    CHECK(localDayNumber(lateEvening + std::chrono::hours{1}) == day + 1);

    const auto expected = std::chrono::sys_days{std::chrono::year{2026} / 3 / 10};
    CHECK(day == static_cast<int>(expected.time_since_epoch().count()));
}
