#include "QuestionManager.h"

#include <unordered_set>

#include "TestRunner.h"

TEST_CASE(QuestionManager_NoDuplicateQuestionIds) {
    QuestionManager manager;
    std::unordered_set<int> seenIds;
    bool foundDuplicate = false;
    for (int topicId = 1; topicId <= 120; ++topicId) {
        for (const Question& question : manager.questionsForTopic(topicId)) {
            if (!seenIds.insert(question.id).second) {
                foundDuplicate = true;
            }
        }
    }
    CHECK(!foundDuplicate);
}

TEST_CASE(QuestionManager_EveryTopicOneToTenHasAtLeastTwentyNineQuestions) {
    // Section 1 shipped with only 6-9 questions per topic while every later
    // section had 29. Since topics unlock in order, this is the material a
    // learner sees most, and the small pool made retakes repetitive.
    QuestionManager manager;
    for (int topicId = 1; topicId <= 10; ++topicId) {
        const auto questions = manager.questionsForTopic(topicId);
        CHECK(questions.size() >= 29);
        for (const Question& question : questions) {
            CHECK(question.topicId == topicId);
        }
    }
}

TEST_CASE(QuestionManager_EveryTopicElevenToTwentyHasAtLeastTwentyNineQuestions) {
    QuestionManager manager;
    for (int topicId = 11; topicId <= 20; ++topicId) {
        const auto questions = manager.questionsForTopic(topicId);
        CHECK(questions.size() >= 29);
        for (const Question& question : questions) {
            CHECK(question.topicId == topicId);
        }
    }
}

TEST_CASE(QuestionManager_EveryTopicTwentyOneToThirtyHasAtLeastTwentyNineQuestions) {
    QuestionManager manager;
    for (int topicId = 21; topicId <= 30; ++topicId) {
        const auto questions = manager.questionsForTopic(topicId);
        CHECK(questions.size() >= 29);
        for (const Question& question : questions) {
            CHECK(question.topicId == topicId);
        }
    }
}

TEST_CASE(QuestionManager_EveryTopicThirtyOneToFortyHasAtLeastTwentyNineQuestions) {
    QuestionManager manager;
    for (int topicId = 31; topicId <= 40; ++topicId) {
        const auto questions = manager.questionsForTopic(topicId);
        CHECK(questions.size() >= 29);
        for (const Question& question : questions) {
            CHECK(question.topicId == topicId);
        }
    }
}

TEST_CASE(QuestionManager_EveryTopicFortyOneToFiftyHasAtLeastTwentyNineQuestions) {
    QuestionManager manager;
    for (int topicId = 41; topicId <= 50; ++topicId) {
        const auto questions = manager.questionsForTopic(topicId);
        CHECK(questions.size() >= 29);
        for (const Question& question : questions) {
            CHECK(question.topicId == topicId);
        }
    }
}

TEST_CASE(QuestionManager_EveryTopicFiftyOneToSixtyHasAtLeastTwentyNineQuestions) {
    QuestionManager manager;
    for (int topicId = 51; topicId <= 60; ++topicId) {
        const auto questions = manager.questionsForTopic(topicId);
        CHECK(questions.size() >= 29);
        for (const Question& question : questions) {
            CHECK(question.topicId == topicId);
        }
    }
}

TEST_CASE(QuestionManager_EveryTopicSixtyOneToSeventyHasAtLeastTwentyNineQuestions) {
    QuestionManager manager;
    for (int topicId = 61; topicId <= 70; ++topicId) {
        const auto questions = manager.questionsForTopic(topicId);
        CHECK(questions.size() >= 29);
        for (const Question& question : questions) {
            CHECK(question.topicId == topicId);
        }
    }
}

TEST_CASE(QuestionManager_EveryTopicSeventyOneToEightyHasAtLeastTwentyNineQuestions) {
    QuestionManager manager;
    for (int topicId = 71; topicId <= 80; ++topicId) {
        const auto questions = manager.questionsForTopic(topicId);
        CHECK(questions.size() >= 29);
        for (const Question& question : questions) {
            CHECK(question.topicId == topicId);
        }
    }
}

TEST_CASE(QuestionManager_EveryTopicEightyOneToNinetyHasAtLeastTwentyNineQuestions) {
    QuestionManager manager;
    for (int topicId = 81; topicId <= 90; ++topicId) {
        const auto questions = manager.questionsForTopic(topicId);
        CHECK(questions.size() >= 29);
        for (const Question& question : questions) {
            CHECK(question.topicId == topicId);
        }
    }
}

TEST_CASE(QuestionManager_EveryTopicNinetyOneToHundredHasAtLeastTwentyNineQuestions) {
    QuestionManager manager;
    for (int topicId = 91; topicId <= 100; ++topicId) {
        const auto questions = manager.questionsForTopic(topicId);
        CHECK(questions.size() >= 29);
        for (const Question& question : questions) {
            CHECK(question.topicId == topicId);
        }
    }
}

TEST_CASE(QuestionManager_EveryTopicHundredOneToHundredTwentyHasAtLeastTwentyNineQuestions) {
    QuestionManager manager;
    for (int topicId = 101; topicId <= 120; ++topicId) {
        CHECK(manager.questionViewForTopic(topicId).size() >= 29);
    }
}

TEST_CASE(QuestionManager_EveryExplanationSaysMoreThanRightOrWrong) {
    // "Doğru." alone tells a learner who guessed nothing about why.
    const QuestionManager manager;
    for (int topicId = 1; topicId <= 120; ++topicId) {
        for (const Question& question : manager.questionViewForTopic(topicId)) {
            CHECK(!question.explanation.empty());
            CHECK(question.explanation != "Doğru.");
            CHECK(question.explanation != "Yanlış.");
        }
    }
}

TEST_CASE(QuestionManager_FindByIdReturnsNulloptForUnknownId) {
    QuestionManager manager;
    CHECK(!manager.findById(999999).has_value());
}

TEST_CASE(QuestionManager_QuestionsForTopicReturnsOnlyMatchingTopic) {
    QuestionManager manager;
    const auto topic1Questions = manager.questionsForTopic(1);
    CHECK(!topic1Questions.empty());
    for (const Question& question : topic1Questions) {
        CHECK(question.topicId == 1);
    }
}

TEST_CASE(QuestionManager_ZeroCopyViewsMatchCopyingAccessors) {
    QuestionManager manager;
    const auto view = manager.questionViewForTopic(1);
    const auto copied = manager.questionsForTopic(1);
    CHECK(view.size() == copied.size());
    for (std::size_t i = 0; i < view.size(); ++i) {
        CHECK(view[i].id == copied[i].id);
    }
    CHECK(manager.questionViewForTopic(999).empty());

    const Question* const found = manager.findPtrById(1);
    CHECK(found != nullptr);
    CHECK(found->id == 1);
    CHECK(manager.findPtrById(999999) == nullptr);
}
