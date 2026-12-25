#include "ActivityTracker.h"

#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <system_error>
#include <utility>

#include "AtomicFileWrite.h"
#include "ParseUtil.h"

namespace {

constexpr std::size_t kRecentWindow = 20;
constexpr std::size_t kMinimumRecentAnswers = 5;
constexpr int kWeakBelowPercent = 70;

bool isOutcomeString(const std::string& text) {
    return text.size() <= kRecentWindow &&
           std::ranges::all_of(text, [](char outcome) { return outcome == '0' || outcome == '1'; });
}

bool countersAreValid(int answered, int correct) {
    return answered > 0 && correct >= 0 && correct <= answered;
}

bool parseTopicLine(std::istringstream& line, std::map<int, TopicStats>& target) {
    std::string idText;
    std::string answeredText;
    std::string correctText;
    TopicStats stats;
    line >> idText >> answeredText >> correctText >> stats.recent;
    int topicId = 0;
    if (!tryParseInt(idText, topicId) || !tryParseInt(answeredText, stats.answered) ||
        !tryParseInt(correctText, stats.correct) ||
        !countersAreValid(stats.answered, stats.correct) || !isOutcomeString(stats.recent)) {
        return false;
    }
    target[topicId] = std::move(stats);
    return true;
}

bool parseDayLine(std::istringstream& line, std::map<int, DayActivity>& target) {
    std::string dayText;
    std::string answeredText;
    std::string correctText;
    std::string goalText;
    line >> dayText >> answeredText >> correctText >> goalText;
    int day = 0;
    DayActivity activity;
    if (!tryParseInt(dayText, day) || !tryParseInt(answeredText, activity.answered) ||
        !tryParseInt(correctText, activity.correct) ||
        !countersAreValid(activity.answered, activity.correct) ||
        (goalText != "0" && goalText != "1")) {
        return false;
    }
    activity.goalMet = goalText == "1";
    target[day] = activity;
    return true;
}

}  // namespace

int percentOf(int part, int whole) {
    if (whole <= 0) {
        return 0;
    }
    return static_cast<int>((static_cast<double>(part) / static_cast<double>(whole)) * 100.0);
}

int recentPercentOf(const TopicStats& stats) {
    const auto correct = std::ranges::count(stats.recent, '1');
    return percentOf(static_cast<int>(correct), static_cast<int>(stats.recent.size()));
}

bool ActivityTracker::recordAnswer(int topicId, bool correct, int today, int dailyGoal) {
    TopicStats& stats = statsByTopicId_[topicId];
    ++stats.answered;
    stats.correct += correct ? 1 : 0;
    stats.recent.push_back(correct ? '1' : '0');
    if (stats.recent.size() > kRecentWindow) {
        stats.recent.erase(0, stats.recent.size() - kRecentWindow);
    }

    DayActivity& day = activityByDay_[today];
    ++day.answered;
    day.correct += correct ? 1 : 0;
    if (!day.goalMet && day.answered >= dailyGoal) {
        day.goalMet = true;
        return true;
    }
    return false;
}

TopicStats ActivityTracker::statsFor(int topicId) const {
    const auto it = statsByTopicId_.find(topicId);
    return it == statsByTopicId_.end() ? TopicStats{} : it->second;
}

DayActivity ActivityTracker::activityOn(int day) const {
    const auto it = activityByDay_.find(day);
    return it == activityByDay_.end() ? DayActivity{} : it->second;
}

int ActivityTracker::goalStreak(int today) const {
    int day = activityOn(today).goalMet ? today : today - 1;
    int streak = 0;
    while (activityOn(day).goalMet) {
        ++streak;
        --day;
    }
    return streak;
}

int ActivityTracker::longestGoalStreak() const {
    int longest = 0;
    int current = 0;
    int previousDay = 0;
    for (const auto& [day, activity] : activityByDay_) {
        if (!activity.goalMet) {
            continue;
        }
        current = (current > 0 && day == previousDay + 1) ? current + 1 : 1;
        previousDay = day;
        longest = std::max(longest, current);
    }
    return longest;
}

std::vector<WeakTopic> ActivityTracker::weakTopics() const {
    std::vector<WeakTopic> result;
    for (const auto& [topicId, stats] : statsByTopicId_) {
        const int percent = recentPercentOf(stats);
        if (stats.recent.size() >= kMinimumRecentAnswers && percent < kWeakBelowPercent) {
            result.push_back(WeakTopic{topicId, percent});
        }
    }
    std::ranges::stable_sort(result, {}, &WeakTopic::recentPercent);
    return result;
}

bool ActivityTracker::loadFromFile(const std::string& filePath, const std::string& backupPath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    std::map<int, TopicStats> parsedStats;
    std::map<int, DayActivity> parsedDays;
    bool corrupted = false;
    std::string line;
    while (!corrupted && std::getline(file, line)) {
        std::istringstream lineStream(line);
        std::string recordType;
        if (!(lineStream >> recordType)) {
            continue;
        }
        if (recordType == "topic") {
            corrupted = !parseTopicLine(lineStream, parsedStats);
        } else if (recordType == "day") {
            corrupted = !parseDayLine(lineStream, parsedDays);
        } else {
            corrupted = true;
        }
    }

    if (corrupted) {
        std::error_code errorCode;
        std::filesystem::copy_file(
            filePath, backupPath, std::filesystem::copy_options::overwrite_existing, errorCode);
        statsByTopicId_.clear();
        activityByDay_.clear();
        return true;
    }

    statsByTopicId_ = std::move(parsedStats);
    activityByDay_ = std::move(parsedDays);
    return false;
}

bool ActivityTracker::saveToFile(const std::string& filePath) const {
    std::ostringstream buffer;
    for (const auto& [topicId, stats] : statsByTopicId_) {
        buffer << "topic " << topicId << ' ' << stats.answered << ' ' << stats.correct << ' '
               << stats.recent << '\n';
    }
    for (const auto& [day, activity] : activityByDay_) {
        buffer << "day " << day << ' ' << activity.answered << ' ' << activity.correct << ' '
               << (activity.goalMet ? 1 : 0) << '\n';
    }
    return atomicWriteTextFile(filePath, buffer.str());
}
