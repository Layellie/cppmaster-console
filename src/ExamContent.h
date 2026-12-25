#pragma once

#include <cstddef>
#include <random>
#include <vector>

class QuestionManager;

inline constexpr std::size_t kSectionExamQuestionsPerTopic = 2;
inline constexpr std::size_t kFinalExamTopicCount = 100;

// Draws `perTopic` questions for each topic, so every sitting of an exam is
// different while its coverage stays the same. Only questions of at least
// medium difficulty are eligible, and code-writing ones never are: they are
// graded by keyword, which is too loose for an exam. Within a topic the picks
// differ in question type whenever the pool allows it.
[[nodiscard]] std::vector<int> pickExamQuestionIds(
    const QuestionManager& questions, const std::vector<int>& topicIds, std::size_t perTopic,
    std::mt19937_64& randomEngine);

// Chooses which topics the final exam covers, in ascending order. The exam
// stays at 100 questions however many topics the curriculum grows to.
[[nodiscard]] std::vector<int> pickFinalExamTopicIds(
    std::vector<int> topicIds, std::mt19937_64& randomEngine);
