#include "ActivityTracker.h"

#include <filesystem>
#include <fstream>
#include <string>

#include "TestRunner.h"

namespace {

void answer(ActivityTracker& tracker, int topicId, int right, int wrong, int day) {
    for (int i = 0; i < wrong; ++i) {
        (void)tracker.recordAnswer(topicId, false, day, 1000);
    }
    for (int i = 0; i < right; ++i) {
        (void)tracker.recordAnswer(topicId, true, day, 1000);
    }
}

}  // namespace

TEST_CASE(ActivityTracker_ReportsReachingTheGoalExactlyOnce) {
    ActivityTracker tracker;
    CHECK(!tracker.recordAnswer(1, true, 100, 3));
    CHECK(!tracker.recordAnswer(1, false, 100, 3));
    CHECK(tracker.recordAnswer(1, true, 100, 3));
    CHECK(!tracker.recordAnswer(1, true, 100, 3));
    CHECK(tracker.activityOn(100).answered == 4);
    CHECK(tracker.activityOn(100).correct == 3);
    CHECK(tracker.activityOn(100).goalMet);
}

TEST_CASE(ActivityTracker_StreakSurvivesAnUnfinishedTodayButNotAMissedDay) {
    ActivityTracker tracker;
    for (const int day : {10, 11, 12, 20, 21}) {
        (void)tracker.recordAnswer(1, true, day, 1);
    }
    CHECK(tracker.goalStreak(21) == 2);
    CHECK(tracker.goalStreak(22) == 2);
    CHECK(tracker.goalStreak(23) == 0);
    CHECK(tracker.longestGoalStreak() == 3);
    CHECK(ActivityTracker{}.goalStreak(5) == 0);
    CHECK(ActivityTracker{}.longestGoalStreak() == 0);
}

TEST_CASE(ActivityTracker_WeakTopicsAreSortedAndNeedEnoughAnswers) {
    ActivityTracker tracker;
    answer(tracker, 1, 3, 7, 1);  // 30%
    answer(tracker, 2, 1, 9, 1);  // 10%
    answer(tracker, 3, 7, 3, 1);  // 70%: not weak
    answer(tracker, 4, 0, 4, 1);  // too few answers to judge
    const auto weak = tracker.weakTopics();
    CHECK(weak.size() == 2);
    CHECK(weak.front().topicId == 2);
    CHECK(weak.front().recentPercent == 10);
    CHECK(weak.back().topicId == 1);
}

TEST_CASE(ActivityTracker_TopicStopsBeingWeakOnceRecentAnswersAreGood) {
    ActivityTracker tracker;
    answer(tracker, 1, 0, 40, 1);
    CHECK(tracker.weakTopics().size() == 1);
    answer(tracker, 1, 20, 0, 1);
    CHECK(tracker.weakTopics().empty());
    CHECK(tracker.statsFor(1).answered == 60);
    CHECK(tracker.statsFor(1).recent.size() == 20);
}

TEST_CASE(ActivityTracker_SaveThenLoadRoundTrips) {
    const std::string path = "tests/test_data/activity_roundtrip.txt";
    ActivityTracker tracker;
    answer(tracker, 7, 2, 1, 50);
    (void)tracker.recordAnswer(7, true, 51, 1);
    CHECK(tracker.saveToFile(path));

    ActivityTracker loaded;
    CHECK(!loaded.loadFromFile(path, path + ".backup"));
    CHECK(loaded.statsFor(7).answered == 4);
    CHECK(loaded.statsFor(7).recent == "0111");
    CHECK(loaded.activityOn(50).answered == 3);
    CHECK(!loaded.activityOn(50).goalMet);
    CHECK(loaded.goalStreak(51) == 1);
    std::filesystem::remove(path);
}

TEST_CASE(ActivityTracker_CorruptedFilesAreBackedUpAndReset) {
    const std::string path = "tests/test_data/activity_corrupt.txt";
    const std::string backup = "tests/test_data/activity_corrupt_backup.txt";
    for (const char* const content :
         {"topic 1 5 9 11111\n", "topic x 5 2 11\n", "topic 1 5 2 1a\n", "day 5 3 1 7\n",
          "bilinmeyen 1\n"}) {
        std::filesystem::remove(backup);
        std::ofstream(path, std::ios::trunc) << "day 9 1 1 1\n" << content;
        ActivityTracker tracker;
        CHECK(tracker.loadFromFile(path, backup));
        CHECK(!tracker.activityOn(9).goalMet);
        CHECK(std::filesystem::exists(backup));
    }
    std::filesystem::remove(path);
    std::filesystem::remove(backup);
    CHECK(!ActivityTracker{}.loadFromFile("tests/test_data/yok.txt", backup));
}

TEST_CASE(ActivityTracker_PercentOfHandlesZero) {
    CHECK(percentOf(0, 0) == 0);
    CHECK(percentOf(1, 3) == 33);
    CHECK(percentOf(5, 5) == 100);
}
