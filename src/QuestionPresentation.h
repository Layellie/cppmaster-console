#pragma once

#include <random>

#include "Question.h"

// Returns `question` with its lettered options in a random order and the
// accepted letters rewritten to match. The authored bank puts the right
// answer under A or B 86% of the time, so without this a learner can pass
// by position alone.
//
// Closing options ("Hepsi", "Hiçbiri") keep their place at the end, and a
// question whose options mention each other ("A ve B") is returned as is.
// Types without lettered options are returned unchanged.
[[nodiscard]] Question withShuffledOptions(Question question, std::mt19937_64& randomEngine);
