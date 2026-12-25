#include "ExamContent.h"

#include <algorithm>

#include "Question.h"
#include "QuestionManager.h"

std::vector<int> pickExamQuestionIds(
    const QuestionManager& questions, const std::vector<int>& topicIds, std::size_t perTopic,
    std::mt19937_64& randomEngine) {
    std::vector<int> picked;
    picked.reserve(topicIds.size() * perTopic);

    for (const int topicId : topicIds) {
        std::vector<const Question*> pool;
        for (const Question& question : questions.questionViewForTopic(topicId)) {
            if (question.type != QuestionType::WriteCode &&
                question.difficulty >= Difficulty::Medium) {
                pool.push_back(&question);
            }
        }
        std::shuffle(pool.begin(), pool.end(), randomEngine);

        std::vector<QuestionType> usedTypes;
        for (std::size_t count = 0; count < perTopic && !pool.empty(); ++count) {
            auto choice = std::ranges::find_if(pool, [&](const Question* candidate) {
                return std::ranges::find(usedTypes, candidate->type) == usedTypes.end();
            });
            if (choice == pool.end()) {
                choice = pool.begin();
            }
            picked.push_back((*choice)->id);
            usedTypes.push_back((*choice)->type);
            pool.erase(choice);
        }
    }
    return picked;
}

std::vector<int> pickFinalExamTopicIds(
    std::vector<int> topicIds, std::mt19937_64& randomEngine) {
    if (topicIds.size() > kFinalExamTopicCount) {
        std::shuffle(topicIds.begin(), topicIds.end(), randomEngine);
        topicIds.resize(kFinalExamTopicCount);
        std::ranges::sort(topicIds);
    }
    return topicIds;
}
