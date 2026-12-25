#include "ExamContent.h"

#include <map>
#include <random>
#include <unordered_set>
#include <vector>

#include "LessonManager.h"
#include "QuestionManager.h"
#include "TestRunner.h"

namespace {

std::vector<int> topicIdsOf(const LessonManager& lessons, int sectionId) {
    std::vector<int> ids;
    for (const Lesson& lesson : lessons.lessonsViewInSection(sectionId)) {
        ids.push_back(lesson.id);
    }
    return ids;
}

}  // namespace

TEST_CASE(ExamContent_EverySectionExamCoversEachTopicTwiceWithEligibleQuestions) {
    const QuestionManager questions;
    const LessonManager lessons;
    std::mt19937_64 engine(1);
    for (int sectionId = 1; sectionId <= lessons.sectionCount(); ++sectionId) {
        const auto ids = pickExamQuestionIds(
            questions, topicIdsOf(lessons, sectionId), kSectionExamQuestionsPerTopic, engine);
        CHECK(ids.size() == 20);
        std::unordered_set<int> seen;
        std::map<int, std::vector<QuestionType>> typesPerTopic;
        for (const int id : ids) {
            CHECK(seen.insert(id).second);
            const Question* const question = questions.findPtrById(id);
            CHECK(question != nullptr);
            CHECK(question->type != QuestionType::WriteCode);
            CHECK(question->difficulty >= Difficulty::Medium);
            typesPerTopic[question->topicId].push_back(question->type);
        }
        CHECK(typesPerTopic.size() == 10);
        for (const auto& [topicId, types] : typesPerTopic) {
            CHECK(types.size() == 2);
            CHECK(types.front() != types.back());
        }
    }
}

TEST_CASE(ExamContent_TwoSittingsAskDifferentQuestions) {
    const QuestionManager questions;
    const LessonManager lessons;
    std::mt19937_64 engine(2);
    const auto topics = topicIdsOf(lessons, 3);
    CHECK(
        pickExamQuestionIds(questions, topics, 2, engine) !=
        pickExamQuestionIds(questions, topics, 2, engine));
}

TEST_CASE(ExamContent_FinalExamPicksOneHundredDistinctTopics) {
    std::vector<int> allTopics;
    for (int topicId = 1; topicId <= 120; ++topicId) {
        allTopics.push_back(topicId);
    }
    std::mt19937_64 engine(3);
    const auto picked = pickFinalExamTopicIds(allTopics, engine);
    CHECK(picked.size() == 100);
    CHECK(std::unordered_set<int>(picked.begin(), picked.end()).size() == 100);

    const QuestionManager questions;
    CHECK(pickExamQuestionIds(questions, picked, 1, engine).size() == 100);
}

TEST_CASE(ExamContent_UnknownTopicsContributeNothing) {
    const QuestionManager questions;
    std::mt19937_64 engine(4);
    CHECK(pickExamQuestionIds(questions, {9999}, 2, engine).empty());
    CHECK(pickExamQuestionIds(questions, {}, 2, engine).empty());
}
