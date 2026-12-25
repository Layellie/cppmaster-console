#pragma once

#include <chrono>
#include <cstddef>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "Calendar.h"

struct MistakeRecord {
    int questionId = 0;
    std::chrono::system_clock::time_point firstWrongAt;
    std::chrono::system_clock::time_point lastWrongAt;
    int wrongCount = 0;
    int correctAfterWrongCount = 0;
    // Spaced repetition: how many due reviews in a row were answered
    // correctly, and the local day (see Calendar.h) of the next one. Records
    // written before this existed load as 0/0, i.e. due right away.
    int reviewStage = 0;
    int nextReviewDay = 0;
};

class MistakeTracker {
public:
    // A wrong answer sends the question back to the start: due tomorrow.
    void recordWrong(int questionId, int today = currentLocalDay());
    // Only a correct answer on or after the due day moves the question to the
    // next interval (1, 3, 7, 14, 30 days); answering it again the same day
    // proves short-term recall and nothing more. After the last interval the
    // question counts as learned and its record is removed.
    void recordCorrectRetry(int questionId, int today = currentLocalDay());

    [[nodiscard]] bool hasMistake(int questionId) const;
    [[nodiscard]] std::size_t count() const noexcept;
    [[nodiscard]] std::optional<MistakeRecord> findMistake(int questionId) const;
    [[nodiscard]] std::vector<MistakeRecord> allMistakesOldestFirst() const;
    // Longest overdue first.
    [[nodiscard]] std::vector<MistakeRecord> dueMistakes(int today) const;
    // Empty when there are no records at all.
    [[nodiscard]] std::optional<int> nextReviewDay() const;

    [[nodiscard]] bool loadFromFile(const std::string& filePath, const std::string& backupPath);
    bool saveToFile(const std::string& filePath) const;

private:
    std::unordered_map<int, MistakeRecord> recordsByQuestionId_;
};
