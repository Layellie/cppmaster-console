#include "TopicSearch.h"

#include <algorithm>
#include <vector>

#include "LessonManager.h"
#include "TestRunner.h"

TEST_CASE(TopicSearch_FoldsTurkishLettersAndCase) {
    CHECK(foldForSearch("İÇ İÇE DÖNGÜLER") == "ic ice donguler");
    CHECK(foldForSearch("ığüşöç") == "igusoc");
    CHECK(foldForSearch("std::vector<int>") == "std::vector<int>");
    CHECK(foldForSearch("").empty());
}

TEST_CASE(TopicSearch_TitleMatchesComeBeforeTextMatches) {
    std::vector<Lesson> lessons(3);
    lessons[0].id = 1;
    lessons[0].title = "Giriş";
    lessons[0].explanation = "Burada döngü kelimesi geçer.";
    lessons[1].id = 2;
    lessons[1].title = "Döngüler";
    lessons[2].id = 3;
    lessons[2].title = "Alakasız";
    CHECK((searchTopics(lessons, "DONGU") == std::vector<int>{2, 1}));
    CHECK((searchTopics(lessons, "  giris   dongu ") == std::vector<int>{1}));
    CHECK(searchTopics(lessons, "   ").empty());
    CHECK(searchTopics(lessons, "yokboyle").empty());
}

TEST_CASE(TopicSearch_FindsRealTopics) {
    const LessonManager lessons;
    CHECK(searchTopics(lessons.allLessons(), "unique_ptr").front() == 100);
    CHECK(searchTopics(lessons.allLessons(), "kalitim").front() == 69);
}
