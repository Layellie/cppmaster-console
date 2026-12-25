#include "ProgressManager.h"

#include <filesystem>
#include <fstream>
#include <string>

#include "TestRunner.h"

namespace {
constexpr int kTopicCount = 10;
}  // namespace

TEST_CASE(ProgressManager_MissingFileLoadsFreshNotCorrupted) {
    const std::string path = "tests/test_data/progress_missing.txt";
    const std::string backup = "tests/test_data/progress_missing_backup.txt";
    std::filesystem::remove(path);

    ProgressManager manager;
    const ProgressLoadResult result = manager.load(path, backup, kTopicCount);
    CHECK(!result.wasCorrupted);
    CHECK(result.progress.totalXp() == 0);
    CHECK(result.progress.highestSectionExamPassed() == 0);
}

TEST_CASE(ProgressManager_SaveThenLoadRoundTripsAllFields) {
    const std::string path = "tests/test_data/progress_roundtrip.txt";
    const std::string backup = "tests/test_data/progress_roundtrip_backup.txt";

    UserProgress progress(kTopicCount);
    progress.addXp(150);
    progress.recordAnswer(true);
    progress.recordAnswer(false);
    progress.recordStreak(true);
    progress.recordTypedCorrectAnswer(QuestionType::WriteCode);
    progress.setStatus(3, TopicStatus::Completed);
    progress.recordSectionExamPassed(1);
    progress.setUnlockedUpToTopicId(4);
    progress.markCodeExerciseCompleted(2);
    progress.markCodeExerciseCompleted(7);

    ProgressManager manager;
    CHECK(manager.save(progress, path, kTopicCount));

    const ProgressLoadResult result = manager.load(path, backup, kTopicCount);
    CHECK(!result.wasCorrupted);
    CHECK(result.progress.totalXp() == 150);
    CHECK(result.progress.totalQuestionsAnswered() == 2);
    CHECK(result.progress.totalCorrectAnswers() == 1);
    CHECK(result.progress.currentStreak() == 1);
    CHECK(result.progress.writeCodeCorrectCount() == 1);
    CHECK(result.progress.statusOf(3) == TopicStatus::Completed);
    CHECK(result.progress.highestSectionExamPassed() == 1);
    CHECK(result.progress.unlockedUpToTopicId() == 4);
    CHECK(result.progress.isCodeExerciseCompleted(2));
    CHECK(result.progress.isCodeExerciseCompleted(7));
    CHECK(!result.progress.isCodeExerciseCompleted(3));
    CHECK(result.progress.completedCodeExerciseIds().size() == 2);

    std::filesystem::remove(path);
}

TEST_CASE(ProgressManager_OldFormatFileWithoutUnlockedUpToDefaultsToFullyUnlocked) {
    // Simulates a progress.txt written before the topic-lock feature
    // existed: no "unlocked_up_to" line at all. It must load as not
    // corrupted, and default to topicCount (fully unlocked) rather than
    // the fresh-UserProgress default of 1 — an existing user should never
    // be retroactively locked out of topics they could already reach.
    const std::string path = "tests/test_data/progress_old_format.txt";
    const std::string backup = "tests/test_data/progress_old_format_backup.txt";
    {
        std::ofstream file(path, std::ios::trunc);
        file << "xp 200\n";
        file << "answered 10\n";
        file << "correct 8\n";
        file << "streak_current 2\n";
        file << "streak_longest 5\n";
        file << "writecode_correct 1\n";
        file << "errorfix_correct 0\n";
        file << "highest_section_exam_passed 2\n";
        file << "topic 3 Completed\n";
    }

    ProgressManager manager;
    const ProgressLoadResult result = manager.load(path, backup, kTopicCount);
    CHECK(!result.wasCorrupted);
    CHECK(result.progress.totalXp() == 200);
    CHECK(result.progress.unlockedUpToTopicId() == kTopicCount);

    std::filesystem::remove(path);
}

TEST_CASE(ProgressManager_CorruptedFileIsBackedUpAndResets) {
    const std::string path = "tests/test_data/progress_corrupt.txt";
    const std::string backup = "tests/test_data/progress_corrupt_backup.txt";
    std::filesystem::remove(backup);
    {
        std::ofstream file(path, std::ios::trunc);
        file << "xp not_a_number\n";
    }

    ProgressManager manager;
    const ProgressLoadResult result = manager.load(path, backup, kTopicCount);
    CHECK(result.wasCorrupted);
    CHECK(result.progress.totalXp() == 0);
    CHECK(std::filesystem::exists(backup));

    std::filesystem::remove(path);
    std::filesystem::remove(backup);
}

TEST_CASE(ProgressManager_SaveReturnsFalseOnUnwritablePath) {
    const std::string path = "tests/test_data/nonexistent_subdir_for_test/progress.txt";
    UserProgress progress(kTopicCount);
    ProgressManager manager;

    CHECK(!manager.save(progress, path, kTopicCount));
    CHECK(!std::filesystem::exists(path));
    CHECK(!std::filesystem::exists(path + ".tmp"));
}

TEST_CASE(ProgressManager_SaveOverwritesAtomicallyWithoutLeavingTempFile) {
    const std::string path = "tests/test_data/progress_atomic_overwrite.txt";
    const std::string backup = "tests/test_data/progress_atomic_overwrite_backup.txt";
    std::filesystem::remove(path);
    std::filesystem::remove(path + ".tmp");

    ProgressManager manager;
    UserProgress first(kTopicCount);
    first.addXp(50);
    CHECK(manager.save(first, path, kTopicCount));
    CHECK(!std::filesystem::exists(path + ".tmp"));

    UserProgress second(kTopicCount);
    second.addXp(250);
    CHECK(manager.save(second, path, kTopicCount));
    CHECK(!std::filesystem::exists(path + ".tmp"));

    const ProgressLoadResult loaded = manager.load(path, backup, kTopicCount);
    CHECK(!loaded.wasCorrupted);
    CHECK(loaded.progress.totalXp() == 250);

    std::filesystem::remove(path);
}

TEST_CASE(ProgressManager_WhitespaceOnlyLinesAreIgnored) {
    const std::string path = "tests/test_data/progress_whitespace.txt";
    const std::string backup = "tests/test_data/progress_whitespace_backup.txt";
    {
        std::ofstream file(path, std::ios::trunc);
        file << "xp 40\n";
        file << "   \t  \n";
        file << "\r\n";
        file << "answered 2\n";
        file << "correct 1\n";
    }

    ProgressManager manager;
    const ProgressLoadResult result = manager.load(path, backup, kTopicCount);
    CHECK(!result.wasCorrupted);
    CHECK(result.progress.totalXp() == 40);
    CHECK(result.progress.totalQuestionsAnswered() == 2);
    CHECK(result.progress.totalCorrectAnswers() == 1);

    std::filesystem::remove(path);
    std::filesystem::remove(backup);
}

TEST_CASE(ProgressManager_NegativeOrInconsistentCountersAreTreatedAsCorrupted) {
    const std::string path = "tests/test_data/progress_inconsistent.txt";
    const std::string backup = "tests/test_data/progress_inconsistent_backup.txt";
    ProgressManager manager;

    std::filesystem::remove(backup);
    {
        std::ofstream file(path, std::ios::trunc);
        file << "xp -10\n";
    }
    const ProgressLoadResult negResult = manager.load(path, backup, kTopicCount);
    CHECK(negResult.wasCorrupted);
    CHECK(std::filesystem::exists(backup));

    std::filesystem::remove(backup);
    {
        std::ofstream file(path, std::ios::trunc);
        file << "answered 3\n";
        file << "correct 5\n";
    }
    const ProgressLoadResult inconsistentResult = manager.load(path, backup, kTopicCount);
    CHECK(inconsistentResult.wasCorrupted);
    CHECK(std::filesystem::exists(backup));

    std::filesystem::remove(path);
    std::filesystem::remove(backup);
}

TEST_CASE(ProgressManager_SaveFromTheHundredTopicVersionLoadsWithNewTopicsNotStarted) {
    const std::string path = "tests/test_data/progress_hundred_topics.txt";
    const ProgressManager manager;
    UserProgress old(100);
    old.addXp(1700);
    old.setUnlockedUpToTopicId(20);
    old.setStatus(100, TopicStatus::Completed);
    CHECK(manager.save(old, path, 100));

    const auto loaded = manager.load(path, path + ".backup", 120);
    CHECK(!loaded.wasCorrupted);
    CHECK(loaded.progress.totalXp() == 1700);
    CHECK(loaded.progress.unlockedUpToTopicId() == 20);
    CHECK(loaded.progress.statusOf(100) == TopicStatus::Completed);
    CHECK(loaded.progress.statusOf(101) == TopicStatus::NotStarted);
    std::filesystem::remove(path);
}
