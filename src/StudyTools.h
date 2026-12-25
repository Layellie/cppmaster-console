#pragma once

#include "AppContext.h"

// Asks for a search term and lists the matching topics the learner has
// already unlocked. Returns the topic to open, or 0 to go back.
[[nodiscard]] int runTopicSearchSession(AppContext& context);

// Condensed syntax and pitfalls for one section, unlocked topics only.
void showCheatSheetSession(AppContext& context);
