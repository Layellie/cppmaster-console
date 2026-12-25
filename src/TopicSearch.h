#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "Lesson.h"

// Lowercases ASCII and folds Turkish letters onto their plain ASCII
// neighbours, so "dongu", "Döngü" and "DÖNGÜ" all compare equal.
[[nodiscard]] std::string foldForSearch(std::string_view text);

// Ids of the lessons containing every word of `query`, best match first:
// title matches, then syntax, then the explanation. An empty query matches
// nothing.
[[nodiscard]] std::vector<int> searchTopics(
    const std::vector<Lesson>& lessons, std::string_view query);
