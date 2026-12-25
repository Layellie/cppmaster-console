#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

#include "CodeExercise.h"
#include "ProcessRunner.h"

enum class CompilerKind {
    GccLike,  // g++ or clang++
    Msvc,
};

struct CompilerInfo {
    CompilerKind kind = CompilerKind::GccLike;
    std::filesystem::path executable;
    std::string displayName;
    // What the compiler needs to run (MSVC's INCLUDE and LIB, for example);
    // empty when the inherited environment is enough.
    std::vector<std::string> environment;
};

struct ExerciseTestResult {
    ExerciseTest test;
    ProcessStatus status = ProcessStatus::NotStarted;
    int exitCode = -1;
    std::string output;
    bool passed = false;
};

enum class CompileStatus {
    Succeeded,
    Failed,
    // The compiler or the temporary folder is unusable. This says nothing
    // about the learner's code, so it must not be graded as wrong.
    Unavailable,
};

struct CodeRunReport {
    CompileStatus compileStatus = CompileStatus::Unavailable;
    std::string diagnostics;
    // One entry per test that was run, in order. Shorter than the test list
    // when a run hit the time limit: the remaining ones would only wait too.
    std::vector<ExerciseTestResult> tests;
    bool allPassed = false;
};

// True when `actual` ends with the expected output, compared word by word so
// line breaks and spacing don't matter. Anything printed before it is
// allowed: a program that asks "Bir sayı gir: " first is still right.
[[nodiscard]] bool outputMatches(const std::string& actual, const std::string& expected);

class CodeRunner {
public:
    // The compiler installed on this machine, or nullptr. Looked up on first
    // use only (starting Visual Studio's environment takes a few seconds).
    [[nodiscard]] const CompilerInfo* compiler();

    // Must only be called when compiler() is not null.
    [[nodiscard]] CodeRunReport run(
        const std::string& sourceCode, const std::vector<ExerciseTest>& tests);

private:
    std::optional<CompilerInfo> compiler_;
    bool searched_ = false;
};
