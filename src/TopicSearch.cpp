#include "TopicSearch.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstddef>
#include <sstream>
#include <utility>

namespace {

struct LetterFold {
    std::string_view letter;
    char replacement;
};

constexpr std::array<LetterFold, 15> kTurkishFolds = {{
    {"ç", 'c'}, {"Ç", 'c'}, {"ğ", 'g'}, {"Ğ", 'g'}, {"ı", 'i'},
    {"İ", 'i'}, {"ö", 'o'}, {"Ö", 'o'}, {"ş", 's'}, {"Ş", 's'},
    {"ü", 'u'}, {"Ü", 'u'}, {"â", 'a'}, {"î", 'i'}, {"û", 'u'},
}};

bool containsEveryWord(const std::string& foldedText, const std::vector<std::string>& words) {
    return std::ranges::all_of(words, [&](const std::string& word) {
        return foldedText.find(word) != std::string::npos;
    });
}

}  // namespace

std::string foldForSearch(std::string_view text) {
    std::string result;
    result.reserve(text.size());
    std::size_t position = 0;
    while (position < text.size()) {
        const std::string_view rest = text.substr(position);
        char folded = static_cast<char>(std::tolower(static_cast<unsigned char>(rest.front())));
        std::size_t consumed = 1;
        for (const LetterFold& entry : kTurkishFolds) {
            if (rest.starts_with(entry.letter)) {
                folded = entry.replacement;
                consumed = entry.letter.size();
                break;
            }
        }
        result.push_back(folded);
        position += consumed;
    }
    return result;
}

std::vector<int> searchTopics(const std::vector<Lesson>& lessons, std::string_view query) {
    std::vector<std::string> words;
    std::istringstream wordStream(foldForSearch(query));
    std::string word;
    while (wordStream >> word) {
        words.push_back(word);
    }
    if (words.empty()) {
        return {};
    }

    std::vector<std::pair<int, int>> ranked;  // rank, topic id
    for (const Lesson& lesson : lessons) {
        std::string text = foldForSearch(lesson.title);
        if (containsEveryWord(text, words)) {
            ranked.emplace_back(0, lesson.id);
            continue;
        }
        text += '\n' + foldForSearch(lesson.syntax);
        if (containsEveryWord(text, words)) {
            ranked.emplace_back(1, lesson.id);
            continue;
        }
        text += '\n' + foldForSearch(lesson.explanation);
        if (containsEveryWord(text, words)) {
            ranked.emplace_back(2, lesson.id);
        }
    }
    std::ranges::sort(ranked);

    std::vector<int> result;
    result.reserve(ranked.size());
    for (const auto& [rank, topicId] : ranked) {
        result.push_back(topicId);
    }
    return result;
}
