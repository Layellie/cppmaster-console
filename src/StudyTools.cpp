#include "StudyTools.h"

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

#include "TopicSearch.h"

namespace {

constexpr std::size_t kMaxSearchResults = 15;

void printIndented(const ConsoleUI& ui, const std::string& text) {
    std::size_t start = 0;
    while (start <= text.size()) {
        const std::size_t end = std::min(text.find('\n', start), text.size());
        ui.printLine("     " + text.substr(start, end - start));
        start = end + 1;
    }
}

}  // namespace

int runTopicSearchSession(AppContext& context) {
    context.ui.printLine("");
    context.ui.printHeader("KONU ARA");
    while (true) {
        const std::string query = context.ui.readLine("Aranacak kelime (boş veya 0 = geri dön): ");
        // Every other screen goes back on 0, so it can't be a search term.
        if (context.ui.isInputClosed() || query == "0" ||
            foldForSearch(query).find_first_not_of(" \t") == std::string::npos) {
            return 0;
        }

        const std::vector<int> matches = searchTopics(context.lessons.allLessons(), query);
        std::vector<int> reachable;
        for (const int topicId : matches) {
            if (isTopicReachable(context, topicId)) {
                reachable.push_back(topicId);
            }
        }
        // Only a count: naming locked topics would defeat the lock.
        const std::size_t lockedCount = matches.size() - reachable.size();

        context.ui.printLine("");
        if (reachable.empty()) {
            context.ui.printLine("Açık konularda sonuç bulunamadı.");
        }
        for (std::size_t index = 0; index < std::min(reachable.size(), kMaxSearchResults);
             ++index) {
            const Lesson* const lesson = context.lessons.findPtrById(reachable[index]);
            context.ui.printLine(
                context.ui.colorize(std::to_string(lesson->id) + ".", TextColor::Green) + " " +
                lesson->title + " " +
                context.ui.colorize(
                    "(" + context.lessons.sectionTitle(lesson->sectionId) + ")", TextColor::Dim));
        }
        if (reachable.size() > kMaxSearchResults) {
            context.ui.printLine(context.ui.colorize(
                std::to_string(reachable.size() - kMaxSearchResults) +
                    " sonuç daha var; aramayı daraltabilirsin.",
                TextColor::Dim));
        }
        if (lockedCount > 0) {
            context.ui.printLine(context.ui.colorize(
                std::to_string(lockedCount) + " eşleşme henüz kilitli konularda.", TextColor::Dim));
        }
        context.ui.printLine("");
        if (reachable.empty()) {
            continue;
        }

        context.ui.printLine(
            "Açmak istediğin konu numarasını gir " +
            context.ui.colorize("(0 = yeni arama)", TextColor::Dim) + ":");
        const int topicId = context.ui.readMenuChoice(
            0, static_cast<int>(context.lessons.allLessons().size()));
        if (context.ui.isInputClosed()) {
            return 0;
        }
        if (topicId != 0) {
            return topicId;
        }
    }
}

void showCheatSheetSession(AppContext& context) {
    while (true) {
        context.ui.printLine("");
        context.ui.printHeader("KOPYA KÂĞIDI");
        for (int sectionId = 1; sectionId <= context.lessons.sectionCount(); ++sectionId) {
            const auto lessons = context.lessons.lessonsViewInSection(sectionId);
            if (lessons.empty() || !isTopicReachable(context, lessons.front().id)) {
                break;
            }
            context.ui.printMenuItem(sectionId, context.lessons.sectionTitle(sectionId));
        }
        context.ui.printMenuItem(0, "Geri dön");
        context.ui.printLine("");
        context.ui.printLine(context.ui.colorize("Bölüm seç:", TextColor::Green));
        const int sectionId = context.ui.readMenuChoice(0, context.lessons.sectionCount());
        if (context.ui.isInputClosed() || sectionId == 0) {
            return;
        }

        context.ui.printLine("");
        for (const Lesson& lesson : context.lessons.lessonsViewInSection(sectionId)) {
            if (!isTopicReachable(context, lesson.id)) {
                context.ui.printLine(context.ui.colorize(
                    "(Kalan konular, önceki konuları tamamladıkça burada görünecek.)",
                    TextColor::Dim));
                break;
            }
            context.ui.printLine(
                context.ui.colorize(std::to_string(lesson.id) + ".", TextColor::Green) + " " +
                context.ui.colorize(lesson.title, TextColor::Cyan));
            printIndented(context.ui, lesson.syntax);
            if (!lesson.commonMistakes.empty()) {
                context.ui.printLine(
                    "     " + context.ui.colorize("Dikkat:", TextColor::Yellow) + " " +
                    lesson.commonMistakes.front());
            }
            context.ui.printLine("");
        }
    }
}
