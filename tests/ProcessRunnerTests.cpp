#include "ProcessRunner.h"

#include <chrono>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

#include "CodeRunner.h"
#include "TestRunner.h"
#include "TestSelfPath.h"
#include "TextEncoding.h"

namespace {

// Starts this very test program in one of the child modes of tests/main.cpp,
// so the limits can be tested without needing a compiler.
ProcessRequest childRequest(const std::string& mode) {
    ProcessRequest request;
    request.executable = testExecutablePath();
    request.arguments = {"--child", mode};
    request.workingDirectory = "tests/test_data";
    return request;
}

}  // namespace

TEST_CASE(ProcessRunner_PassesInputAndArgumentsThrough) {
    ProcessRequest request = childRequest("echo");
    // Quotes, spaces and trailing backslashes are where quoting goes wrong.
    request.arguments.emplace_back(R"(a "b" c\)");
    request.input = "satır";
    const ProcessResult result = runProcess(request);
    CHECK(result.status == ProcessStatus::Finished);
    CHECK(result.exitCode == 0);
    CHECK(outputMatches(result.output, "[a \"b\" c\\] satır"));
    CHECK(!std::filesystem::exists("tests/test_data/.cppmaster_output"));
}

TEST_CASE(ProcessRunner_ReportsExitCode) {
    const ProcessResult result = runProcess(childRequest("exit3"));
    CHECK(result.status == ProcessStatus::Finished);
    CHECK(result.exitCode == 3);
}

TEST_CASE(ProcessRunner_KillsAnEndlessLoop) {
    ProcessRequest request = childRequest("loop");
    request.timeout = std::chrono::milliseconds{300};
    const auto start = std::chrono::steady_clock::now();
    CHECK(runProcess(request).status == ProcessStatus::TimedOut);
    // Far above the limit on purpose: a busy machine may schedule this late.
    CHECK(std::chrono::steady_clock::now() - start < std::chrono::seconds{30});
}

TEST_CASE(ProcessRunner_StopsEndlessOutput) {
    ProcessRequest request = childRequest("spam");
    request.maxOutputBytes = 1000;
    const ProcessResult result = runProcess(request);
    CHECK(result.status == ProcessStatus::OutputLimitExceeded);
    CHECK(result.output.size() == 1000);
}

TEST_CASE(ProcessRunner_MissingProgramIsReportedNotThrown) {
    ProcessRequest request = childRequest("echo");
    request.executable = "tests/test_data/yok-boyle-program";
    CHECK(runProcess(request).status == ProcessStatus::NotStarted);
}

TEST_CASE(TextEncoding_ToolOutputKeepsUtf8AndRepairsLegacyBytes) {
    CHECK(utf8FromToolOutput("").empty());
    CHECK(utf8FromToolOutput("bildirimi yapılmamış") == "bildirimi yapılmamış");
#ifdef _WIN32
    // 0x8D is a complete character in every OEM code page and invalid UTF-8.
    const std::string repaired = utf8FromToolOutput("yap\x8d" "lmam");
    CHECK(repaired.starts_with("yap"));
    CHECK(repaired.ends_with("lmam"));
    CHECK(utf8FromToolOutput(repaired) == repaired);
    CHECK(repaired != "yap\x8d" "lmam");
#endif
}

TEST_CASE(CodeRunner_OutputComparisonIgnoresSpacingAndPrompts) {
    CHECK(outputMatches("1\n2\n3\n", "1 2 3"));
    CHECK(outputMatches("Bir sayı gir: Sonuç: 5", "Sonuç: 5"));
    CHECK(!outputMatches("15", "5"));
    CHECK(!outputMatches("5 6", "5"));
    CHECK(!outputMatches("", "5"));
    CHECK(outputMatches(" \n", ""));
    CHECK(!outputMatches("fazladan", ""));
}

TEST_CASE(CodeRunner_CompilesRunsAndGradesWhenACompilerExists) {
    CodeRunner runner;
    if (runner.compiler() == nullptr) {
        return;
    }
    const std::vector<ExerciseTest> tests = {{"2 3", "5"}, {"-1 1", "0"}};
    const auto good = runner.run(
        "#include <iostream>\nint main() { int a, b; std::cin >> a >> b; std::cout << a + b; }",
        tests);
    CHECK(good.compileStatus == CompileStatus::Succeeded);
    CHECK(good.allPassed);
    CHECK(good.tests.size() == 2);
    if (good.tests.size() != 2) {
        std::cout << "  derleyici: " << runner.compiler()->displayName << '\n'
                  << "  " << good.diagnostics << '\n';
        return;
    }

    const auto wrong = runner.run(
        "#include <iostream>\nint main() { std::cout << 5; }", tests);
    CHECK(wrong.compileStatus == CompileStatus::Succeeded);
    CHECK(!wrong.allPassed);
    CHECK(wrong.tests.size() == 2);
    if (wrong.tests.size() == 2) {
        CHECK(wrong.tests.front().passed);
        CHECK(!wrong.tests.back().passed);
    }

    const auto broken = runner.run("int main() { return x; }", tests);
    CHECK(broken.compileStatus == CompileStatus::Failed);
    CHECK(!broken.diagnostics.empty());
    CHECK(broken.tests.empty());
}
