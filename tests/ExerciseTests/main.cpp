// Compiles every exercise's sample solution and runs it against the tests a
// learner's program would face, so an exercise can't ship with a wrong
// expected output or an unsolvable task.
//
// Usage: CppMasterConsoleExerciseTests [<part> <partCount>]
// The optional arguments select every partCount-th exercise, which lets
// ctest run the slow compilations side by side.

#include <cstddef>
#include <cstdio>
#include <exception>
#include <iostream>
#include <string>

#include "CodeExerciseManager.h"
#include "CodeRunner.h"
#include "CrashReporting.h"

namespace {

// Tells ctest (SKIP_RETURN_CODE) that nothing was checked.
constexpr int kSkipped = 77;

void printFailure(const CodeExercise& exercise, const CodeRunReport& report) {
    std::cout << "[FAIL] " << exercise.id << " " << exercise.title << '\n';
    if (!report.diagnostics.empty()) {
        std::cout << report.diagnostics << '\n';
    }
    for (const ExerciseTestResult& result : report.tests) {
        if (!result.passed) {
            std::cout << "  input:    " << result.test.input << '\n'
                      << "  expected: " << result.test.expectedOutput << '\n'
                      << "  actual:   " << result.output << '\n';
        }
    }
}

int runPart(std::size_t part, std::size_t partCount) {
    CodeRunner runner;
    if (runner.compiler() == nullptr) {
        std::cout << "No C++ compiler found, sample solutions were not checked.\n";
        return kSkipped;
    }
    std::cout << "Compiler: " << runner.compiler()->displayName << '\n';

    const CodeExerciseManager manager;
    int failures = 0;
    int checked = 0;
    std::size_t index = 0;
    for (const CodeExercise& exercise : manager.allExercises()) {
        if (index++ % partCount != part) {
            continue;
        }
        ++checked;
        const CodeRunReport report = runner.run(exercise.sampleSolution, exercise.tests);
        if (!report.allPassed || report.tests.empty()) {
            ++failures;
            printFailure(exercise, report);
        }
    }
    std::cout << checked - failures << "/" << checked << " sample solution(s) passed.\n";
    return failures == 0 ? 0 : 1;
}

}  // namespace

int main(int argc, char** argv) {
    reportCrashesToStderr();
    try {
        const std::size_t part = argc == 3 ? std::stoul(argv[1]) : 0;
        const std::size_t partCount = argc == 3 ? std::stoul(argv[2]) : 1;
        if (partCount == 0 || part >= partCount) {
            std::fputs("part must be smaller than partCount\n", stderr);
            return 1;
        }
        return runPart(part, partCount);
    } catch (const std::exception& error) {
        std::fputs("Unhandled exception in exercise tests: ", stderr);
        std::fputs(error.what(), stderr);
        std::fputc('\n', stderr);
        return 1;
    }
}
