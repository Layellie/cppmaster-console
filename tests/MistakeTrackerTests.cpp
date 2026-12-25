#include "MistakeTracker.h"

#include <filesystem>
#include <fstream>
#include <string>

#include "TestRunner.h"

TEST_CASE(MistakeTracker_RecordWrongCreatesAndIncrementsCount) {
    MistakeTracker tracker;
    CHECK(!tracker.hasMistake(1));
    tracker.recordWrong(1);
    CHECK(tracker.hasMistake(1));
    const auto first = tracker.findMistake(1);
    CHECK(first.has_value());
    CHECK(first->wrongCount == 1);
    tracker.recordWrong(1);
    const auto second = tracker.findMistake(1);
    CHECK(second->wrongCount == 2);
}

TEST_CASE(MistakeTracker_RecordCorrectRetryIsNoOpWithoutExistingRecord) {
    MistakeTracker tracker;
    tracker.recordCorrectRetry(99);
    CHECK(!tracker.hasMistake(99));
}

TEST_CASE(MistakeTracker_RecordCorrectRetryIncrementsExistingRecord) {
    MistakeTracker tracker;
    tracker.recordWrong(1);
    tracker.recordCorrectRetry(1);
    const auto record = tracker.findMistake(1);
    CHECK(record->correctAfterWrongCount == 1);
}

TEST_CASE(MistakeTracker_SaveThenLoadRoundTrips) {
    const std::string path = "tests/test_data/mistakes_roundtrip.txt";
    const std::string backup = "tests/test_data/mistakes_roundtrip_backup.txt";

    MistakeTracker tracker;
    tracker.recordWrong(5);
    tracker.recordWrong(5);
    tracker.recordCorrectRetry(5);
    tracker.saveToFile(path);

    MistakeTracker loaded;
    const bool corrupted = loaded.loadFromFile(path, backup);
    CHECK(!corrupted);
    const auto record = loaded.findMistake(5);
    CHECK(record.has_value());
    CHECK(record->wrongCount == 2);
    CHECK(record->correctAfterWrongCount == 1);

    std::filesystem::remove(path);
}

TEST_CASE(MistakeTracker_CorruptedFileIsBackedUpAndResets) {
    const std::string path = "tests/test_data/mistakes_corrupt.txt";
    const std::string backup = "tests/test_data/mistakes_corrupt_backup.txt";
    std::filesystem::remove(backup);
    {
        std::ofstream file(path, std::ios::trunc);
        file << "mistake not_an_id 0 0 0 0\n";
    }

    MistakeTracker tracker;
    const bool corrupted = tracker.loadFromFile(path, backup);
    CHECK(corrupted);
    CHECK(!tracker.hasMistake(0));
    CHECK(std::filesystem::exists(backup));

    std::filesystem::remove(path);
    std::filesystem::remove(backup);
}

TEST_CASE(MistakeTracker_AllMistakesOldestFirstIsSortedByLastWrongAt) {
    MistakeTracker tracker;
    tracker.recordWrong(1);
    tracker.recordWrong(2);
    const auto mistakes = tracker.allMistakesOldestFirst();
    CHECK(mistakes.size() == 2);
    CHECK(mistakes.front().lastWrongAt <= mistakes.back().lastWrongAt);
}

TEST_CASE(MistakeTracker_CountTracksDistinctMistakeRecords) {
    MistakeTracker tracker;
    CHECK(tracker.count() == 0);
    tracker.recordWrong(10);
    tracker.recordWrong(10);
    CHECK(tracker.count() == 1);
    tracker.recordWrong(20);
    CHECK(tracker.count() == 2);
}

TEST_CASE(MistakeTracker_ReviewIntervalsGrowUntilTheQuestionIsLearned) {
    MistakeTracker tracker;
    tracker.recordWrong(1, 100);
    int today = 101;
    for (const int interval : {3, 7, 14, 30}) {
        CHECK(tracker.dueMistakes(today - 1).empty());
        CHECK(tracker.dueMistakes(today).size() == 1);
        tracker.recordCorrectRetry(1, today);
        CHECK(tracker.findMistake(1)->nextReviewDay == today + interval);
        today += interval;
    }
    tracker.recordCorrectRetry(1, today);
    CHECK(!tracker.hasMistake(1));
    CHECK(!tracker.nextReviewDay().has_value());
}

TEST_CASE(MistakeTracker_EarlyCorrectAnswerDoesNotAdvanceTheSchedule) {
    MistakeTracker tracker;
    tracker.recordWrong(1, 100);
    tracker.recordCorrectRetry(1, 100);
    CHECK(tracker.findMistake(1)->reviewStage == 0);
    CHECK(tracker.findMistake(1)->nextReviewDay == 101);
    CHECK(tracker.findMistake(1)->correctAfterWrongCount == 1);
}

TEST_CASE(MistakeTracker_WrongAnswerRestartsTheSchedule) {
    MistakeTracker tracker;
    tracker.recordWrong(1, 100);
    tracker.recordCorrectRetry(1, 101);
    tracker.recordCorrectRetry(1, 104);
    CHECK(tracker.findMistake(1)->reviewStage == 2);
    tracker.recordWrong(1, 111);
    CHECK(tracker.findMistake(1)->reviewStage == 0);
    CHECK(tracker.findMistake(1)->nextReviewDay == 112);
}

TEST_CASE(MistakeTracker_DueMistakesPutsTheMostOverdueFirst) {
    MistakeTracker tracker;
    tracker.recordWrong(1, 105);
    tracker.recordWrong(2, 100);
    tracker.recordWrong(3, 200);
    const auto due = tracker.dueMistakes(110);
    CHECK(due.size() == 2);
    CHECK(due.front().questionId == 2);
    CHECK(*tracker.nextReviewDay() == 101);
}

TEST_CASE(MistakeTracker_ScheduleSurvivesSavingAndOldFilesAreDueAtOnce) {
    const std::string path = "tests/test_data/mistakes_schedule.txt";
    const std::string backup = "tests/test_data/mistakes_schedule_backup.txt";
    MistakeTracker tracker;
    tracker.recordWrong(5, 100);
    tracker.recordCorrectRetry(5, 101);
    CHECK(tracker.saveToFile(path));
    MistakeTracker loaded;
    CHECK(!loaded.loadFromFile(path, backup));
    CHECK(loaded.findMistake(5)->reviewStage == 1);
    CHECK(loaded.findMistake(5)->nextReviewDay == 104);

    std::ofstream(path, std::ios::trunc) << "mistake 9 1700000000 1700000000 2 1\n";
    CHECK(!loaded.loadFromFile(path, backup));
    CHECK(loaded.dueMistakes(1).size() == 1);

    std::ofstream(path, std::ios::trunc) << "mistake 9 1700000000 1700000000 2 1 99 5\n";
    CHECK(loaded.loadFromFile(path, backup));
    std::filesystem::remove(path);
    std::filesystem::remove(backup);
}
