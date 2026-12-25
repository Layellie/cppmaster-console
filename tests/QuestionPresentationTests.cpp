#include "QuestionPresentation.h"

#include <array>
#include <random>
#include <string>

#include "QuestionManager.h"
#include "QuizEngine.h"
#include "TestRunner.h"

namespace {

Question choiceQuestion() {
    Question question;
    question.type = QuestionType::MultipleChoice;
    question.options = {"dogru", "yanlis1", "yanlis2", "yanlis3"};
    question.acceptedAnswers = {"a"};
    return question;
}

std::string acceptedOptionText(const Question& question) {
    return question.options[static_cast<std::size_t>(question.acceptedAnswers.front()[0] - 'a')];
}

}  // namespace

TEST_CASE(QuestionPresentation_AnswerLetterFollowsItsOption) {
    std::mt19937_64 engine(1);
    for (int i = 0; i < 100; ++i) {
        const Question shuffled = withShuffledOptions(choiceQuestion(), engine);
        CHECK(shuffled.options.size() == 4);
        CHECK(acceptedOptionText(shuffled) == "dogru");
    }
}

TEST_CASE(QuestionPresentation_CorrectAnswerIsSpreadOverAllLetters) {
    std::mt19937_64 engine(2);
    std::array<int, 4> counts{};
    for (int i = 0; i < 4000; ++i) {
        const Question shuffled = withShuffledOptions(choiceQuestion(), engine);
        ++counts[static_cast<std::size_t>(shuffled.acceptedAnswers.front()[0] - 'a')];
    }
    for (const int count : counts) {
        CHECK(count > 850);
        CHECK(count < 1150);
    }
}

TEST_CASE(QuestionPresentation_ClosingOptionStaysLast) {
    std::mt19937_64 engine(3);
    Question question = choiceQuestion();
    question.options[3] = "Hiçbiri";
    question.acceptedAnswers = {"d"};
    for (int i = 0; i < 50; ++i) {
        const Question shuffled = withShuffledOptions(question, engine);
        CHECK(shuffled.options.back() == "Hiçbiri");
        CHECK(shuffled.acceptedAnswers.front() == "d");
    }
}

TEST_CASE(QuestionPresentation_LeavesOtherQuestionsAlone) {
    std::mt19937_64 engine(4);
    Question references = choiceQuestion();
    references.options[2] = "A ve B";
    CHECK(withShuffledOptions(references, engine).options == references.options);

    // OrderCode keeps its options as numbered lines; their order is the task.
    Question ordering = choiceQuestion();
    ordering.type = QuestionType::OrderCode;
    ordering.acceptedAnswers = {"3 1 2 4"};
    const Question sameOrdering = withShuffledOptions(ordering, engine);
    CHECK(sameOrdering.options == ordering.options);
    CHECK(sameOrdering.acceptedAnswers == ordering.acceptedAnswers);
}

TEST_CASE(QuestionPresentation_WholeBankKeepsItsCorrectAnswers) {
    std::mt19937_64 engine(5);
    const QuestionManager manager;
    for (int topicId = 1; topicId <= 120; ++topicId) {
        for (const Question& question : manager.questionViewForTopic(topicId)) {
            if (question.type != QuestionType::MultipleChoice &&
                question.type != QuestionType::Scenario) {
                continue;
            }
            CHECK(
                acceptedOptionText(withShuffledOptions(question, engine)) ==
                acceptedOptionText(question));
        }
    }
}
