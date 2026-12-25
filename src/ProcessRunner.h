#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

struct ProcessRequest {
    std::filesystem::path executable;
    std::vector<std::string> arguments;  // UTF-8, passed as is: no shell is involved
    std::filesystem::path workingDirectory;
    std::string input;                     // what the process reads from stdin
    std::vector<std::string> environment;  // "NAME=value" UTF-8 entries; empty = inherit
    std::chrono::milliseconds timeout{10'000};
    std::size_t maxOutputBytes = std::size_t{64} * 1024;
    std::uint64_t memoryLimitBytes = 0;  // 0 = no limit
};

enum class ProcessStatus {
    NotStarted,
    Finished,
    TimedOut,
    OutputLimitExceeded,
};

struct ProcessResult {
    ProcessStatus status = ProcessStatus::NotStarted;
    int exitCode = -1;
    std::string output;  // stdout and stderr together, cut at maxOutputBytes
};

// Runs a program to completion, feeding it `input` and collecting its output.
// A run that exceeds a limit is killed together with everything it started,
// so an endless loop in a learner's code can neither hang the app nor stay
// behind in the background.
[[nodiscard]] ProcessResult runProcess(const ProcessRequest& request);

// Value of an environment variable as UTF-8, or "" when it is not set.
[[nodiscard]] std::string environmentVariable(const std::string& name);
