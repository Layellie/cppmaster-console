#include <cstdio>
#include <exception>
#include <filesystem>
#include <iostream>
#include <string>
#include <string_view>

#include "CrashReporting.h"
#include "TestRunner.h"
#include "TestSelfPath.h"

namespace {

std::filesystem::path& selfPath() {
    static std::filesystem::path path;
    return path;
}

// What this program does when ProcessRunnerTests starts it as a subject.
int runAsChild(std::string_view mode, std::string_view argument) {
    if (mode == "echo") {
        std::string line;
        std::getline(std::cin, line);
        std::cout << '[' << argument << "] " << line;
        return 0;
    }
    if (mode == "spam") {
        while (std::cout << "cok fazla cikti\n") {
        }
        return 0;
    }
    if (mode == "loop") {
        volatile bool running = true;
        while (running) {
        }
        return 0;
    }
    return 3;
}

}  // namespace

const std::filesystem::path& testExecutablePath() {
    return selfPath();
}

int main(int argc, char** argv) {
    reportCrashesToStderr();
    try {
        if (argc >= 3 && std::string_view(argv[1]) == "--child") {
            return runAsChild(argv[2], argc >= 4 ? argv[3] : "");
        }
        selfPath() = std::filesystem::absolute(argv[0]);
#ifdef _WIN32
        // Shells start programs without the suffix; CreateProcess wants it.
        selfPath().replace_extension(".exe");
#endif
        std::filesystem::create_directories("tests/test_data");
        return TestRunner::instance().runAll();
    } catch (const std::exception& error) {
        std::fputs("Unhandled exception in tests: ", stderr);
        std::fputs(error.what(), stderr);
        std::fputc('\n', stderr);
        return 1;
    } catch (...) {
        std::fputs("Unhandled unknown exception in tests\n", stderr);
        return 1;
    }
}
