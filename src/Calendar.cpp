#include "Calendar.h"

#include <ctime>

int localDayNumber(std::chrono::system_clock::time_point when) {
    const std::time_t time = std::chrono::system_clock::to_time_t(when);
    std::tm local{};
#ifdef _WIN32
    if (localtime_s(&local, &time) != 0) {
#else
    if (localtime_r(&time, &local) == nullptr) {
#endif
        // No usable time zone data: fall back to the UTC day.
        return static_cast<int>(
            std::chrono::floor<std::chrono::days>(when).time_since_epoch().count());
    }
    const std::chrono::year_month_day date{
        std::chrono::year{local.tm_year + 1900},
        std::chrono::month{static_cast<unsigned>(local.tm_mon + 1)},
        std::chrono::day{static_cast<unsigned>(local.tm_mday)}};
    return static_cast<int>(std::chrono::sys_days{date}.time_since_epoch().count());
}

int currentLocalDay() {
    return localDayNumber(std::chrono::system_clock::now());
}
