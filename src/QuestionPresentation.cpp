#include "QuestionPresentation.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

bool isClosingOption(std::string_view option) {
    return option.starts_with("Hepsi") || option.starts_with("Hiçbiri");
}

constexpr std::array<std::string_view, 7> kOptionReferences = {
    "A ve B", "A ve C", "B ve C", "A ve D", "B ve D", "C ve D", "ukarıdaki"};

bool refersToOtherOptions(std::string_view option) {
    return std::ranges::any_of(kOptionReferences, [option](std::string_view reference) {
        return option.find(reference) != std::string_view::npos;
    });
}

}  // namespace

Question withShuffledOptions(Question question, std::mt19937_64& randomEngine) {
    const bool isLettered =
        question.type == QuestionType::MultipleChoice || question.type == QuestionType::Scenario;
    if (!isLettered || question.options.size() < 2 ||
        std::ranges::any_of(question.options, refersToOtherOptions)) {
        return question;
    }

    std::vector<std::size_t> order;
    std::vector<std::size_t> closing;
    order.reserve(question.options.size());
    for (std::size_t index = 0; index < question.options.size(); ++index) {
        (isClosingOption(question.options[index]) ? closing : order).push_back(index);
    }
    std::shuffle(order.begin(), order.end(), randomEngine);
    order.insert(order.end(), closing.begin(), closing.end());

    std::vector<std::string> shuffled;
    shuffled.reserve(order.size());
    std::vector<char> newLetterByOldIndex(order.size(), 'a');
    for (std::size_t position = 0; position < order.size(); ++position) {
        shuffled.push_back(std::move(question.options[order[position]]));
        newLetterByOldIndex[order[position]] = static_cast<char>('a' + static_cast<int>(position));
    }
    question.options = std::move(shuffled);

    for (std::string& answer : question.acceptedAnswers) {
        if (answer.size() != 1 || answer.front() < 'a') {
            continue;
        }
        const auto oldIndex = static_cast<std::size_t>(answer.front() - 'a');
        if (oldIndex < newLetterByOldIndex.size()) {
            answer.front() = newLetterByOldIndex[oldIndex];
        }
    }
    return question;
}
