#include "ProcessRunner.h"

#include <algorithm>
#include <fstream>
#include <system_error>
#include <utility>

#include "TextEncoding.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/resource.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include <cerrno>
#include <csignal>
#include <cstdlib>
#include <thread>
#endif

namespace {

// Input and output go through files in the working directory instead of
// pipes: a pipe needs concurrent reading and writing to be free of
// deadlocks, a file needs neither.
constexpr const char* kInputFileName = ".cppmaster_stdin";
constexpr const char* kOutputFileName = ".cppmaster_output";
constexpr int kPollMilliseconds = 10;

bool writeInputFile(const std::filesystem::path& path, const std::string& input) {
    std::ofstream file(path, std::ios::binary | std::ios::trunc);
    file.write(input.data(), static_cast<std::streamsize>(input.size()));
    return file.good();
}

std::string readOutputFile(const std::filesystem::path& path, std::size_t maxBytes) {
    std::ifstream file(path, std::ios::binary);
    std::string output(maxBytes, '\0');
    file.read(output.data(), static_cast<std::streamsize>(maxBytes));
    output.resize(static_cast<std::size_t>(std::max<std::streamsize>(0, file.gcount())));
    return output;
}

void removeCaptureFiles(const ProcessRequest& request) {
    std::error_code ignored;
    std::filesystem::remove(request.workingDirectory / kInputFileName, ignored);
    std::filesystem::remove(request.workingDirectory / kOutputFileName, ignored);
}

#ifdef _WIN32

class WindowsHandle {
public:
    explicit WindowsHandle(HANDLE handle) noexcept : handle_(handle) {}
    ~WindowsHandle() {
        if (isValid()) {
            CloseHandle(handle_);
        }
    }
    WindowsHandle(const WindowsHandle&) = delete;
    WindowsHandle& operator=(const WindowsHandle&) = delete;
    WindowsHandle(WindowsHandle&&) = delete;
    WindowsHandle& operator=(WindowsHandle&&) = delete;

    [[nodiscard]] bool isValid() const noexcept {
        return handle_ != nullptr && handle_ != INVALID_HANDLE_VALUE;
    }
    [[nodiscard]] HANDLE get() const noexcept {
        return handle_;
    }

private:
    HANDLE handle_;
};

// Quotes one argument the way CommandLineToArgvW and the C runtime split a
// command line: backslashes are only special in front of a quote.
void appendQuoted(std::wstring& commandLine, const std::wstring& argument) {
    if (!commandLine.empty()) {
        commandLine.push_back(L' ');
    }
    if (!argument.empty() && argument.find_first_of(L" \t\n\v\"") == std::wstring::npos) {
        commandLine += argument;
        return;
    }
    commandLine.push_back(L'"');
    std::size_t backslashes = 0;
    for (const wchar_t character : argument) {
        if (character == L'\\') {
            ++backslashes;
            continue;
        }
        const std::size_t repeat = character == L'"' ? (backslashes * 2) + 1 : backslashes;
        commandLine.append(repeat, L'\\');
        commandLine.push_back(character);
        backslashes = 0;
    }
    commandLine.append(backslashes * 2, L'\\');
    commandLine.push_back(L'"');
}

HANDLE openInheritable(const std::filesystem::path& path, DWORD access, DWORD disposition) {
    SECURITY_ATTRIBUTES attributes{};
    attributes.nLength = sizeof(attributes);
    attributes.bInheritHandle = TRUE;
    return CreateFileW(
        path.c_str(), access, FILE_SHARE_READ | FILE_SHARE_WRITE, &attributes, disposition,
        FILE_ATTRIBUTE_NORMAL, nullptr);
}

ProcessResult runPrepared(const ProcessRequest& request) {
    ProcessResult result;
    const std::filesystem::path outputPath = request.workingDirectory / kOutputFileName;
    {
        const WindowsHandle input(openInheritable(
            request.workingDirectory / kInputFileName, GENERIC_READ, OPEN_EXISTING));
        const WindowsHandle output(openInheritable(outputPath, GENERIC_WRITE, CREATE_ALWAYS));
        const WindowsHandle job(CreateJobObjectW(nullptr, nullptr));
        if (!input.isValid() || !output.isValid() || !job.isValid()) {
            return result;
        }

        JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
        limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE |
                                                  JOB_OBJECT_LIMIT_DIE_ON_UNHANDLED_EXCEPTION;
        if (request.memoryLimitBytes != 0) {
            limits.BasicLimitInformation.LimitFlags |= JOB_OBJECT_LIMIT_JOB_MEMORY;
            limits.JobMemoryLimit = static_cast<SIZE_T>(request.memoryLimitBytes);
        }
        if (SetInformationJobObject(
                job.get(), JobObjectExtendedLimitInformation, &limits, sizeof(limits)) == 0) {
            return result;
        }

        std::wstring commandLine;
        appendQuoted(commandLine, request.executable.wstring());
        for (const std::string& argument : request.arguments) {
            appendQuoted(commandLine, wideFromUtf8(argument));
        }

        std::wstring environmentBlock;
        for (const std::string& entry : request.environment) {
            environmentBlock += wideFromUtf8(entry);
            environmentBlock.push_back(L'\0');
        }
        environmentBlock.push_back(L'\0');

        STARTUPINFOW startup{};
        startup.cb = sizeof(startup);
        startup.dwFlags = STARTF_USESTDHANDLES;
        startup.hStdInput = input.get();
        startup.hStdOutput = output.get();
        startup.hStdError = output.get();

        PROCESS_INFORMATION information{};
        // Inherited by the child: a learner's crashing program should show up
        // as a failed test, not as a Windows error dialog.
        const UINT previousErrorMode = SetErrorMode(
            SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
        // Suspended until it is inside the job, so it cannot start a child
        // that escapes the limits.
        const BOOL created = CreateProcessW(
            request.executable.c_str(), commandLine.data(), nullptr, nullptr, TRUE,
            CREATE_SUSPENDED | CREATE_NO_WINDOW | CREATE_UNICODE_ENVIRONMENT,
            request.environment.empty() ? nullptr : environmentBlock.data(),
            request.workingDirectory.c_str(), &startup, &information);
        SetErrorMode(previousErrorMode);
        if (created == 0) {
            return result;
        }
        const WindowsHandle process(information.hProcess);
        const WindowsHandle thread(information.hThread);
        if (AssignProcessToJobObject(job.get(), process.get()) == 0) {
            TerminateProcess(process.get(), 1);
            return result;
        }
        ResumeThread(thread.get());

        const auto deadline = std::chrono::steady_clock::now() + request.timeout;
        result.status = ProcessStatus::Finished;
        while (WaitForSingleObject(process.get(), kPollMilliseconds) == WAIT_TIMEOUT) {
            LARGE_INTEGER size{};
            if (GetFileSizeEx(output.get(), &size) != 0 &&
                std::cmp_greater(size.QuadPart, request.maxOutputBytes)) {
                result.status = ProcessStatus::OutputLimitExceeded;
                break;
            }
            if (std::chrono::steady_clock::now() >= deadline) {
                result.status = ProcessStatus::TimedOut;
                break;
            }
        }
        DWORD exitCode = 0;
        if (result.status == ProcessStatus::Finished &&
            GetExitCodeProcess(process.get(), &exitCode) != 0) {
            result.exitCode = static_cast<int>(exitCode);
        }
        TerminateJobObject(job.get(), 1);
        WaitForSingleObject(process.get(), 2000);
    }
    result.output = readOutputFile(outputPath, request.maxOutputBytes);
    return result;
}

#else

[[noreturn]] void runChild(
    const ProcessRequest& request, char* const* arguments, char* const* environment,
    const char* inputPath, const char* outputPath) {
    setpgid(0, 0);
    const int input = open(inputPath, O_RDONLY);
    const int output = open(outputPath, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (input < 0 || output < 0 || dup2(input, STDIN_FILENO) < 0 ||
        dup2(output, STDOUT_FILENO) < 0 || dup2(output, STDERR_FILENO) < 0 ||
        chdir(request.workingDirectory.c_str()) != 0) {
        _exit(127);
    }
    close(input);
    close(output);
    if (request.memoryLimitBytes != 0) {
        rlimit limit{};
        limit.rlim_cur = static_cast<rlim_t>(request.memoryLimitBytes);
        limit.rlim_max = limit.rlim_cur;
        setrlimit(RLIMIT_AS, &limit);
    }
    if (environment != nullptr) {
        execve(request.executable.c_str(), arguments, environment);
    } else {
        execv(request.executable.c_str(), arguments);
    }
    _exit(127);
}

std::vector<char*> toPointerList(std::vector<std::string>& values) {
    std::vector<char*> pointers;
    pointers.reserve(values.size() + 1);
    for (std::string& value : values) {
        pointers.push_back(value.data());
    }
    pointers.push_back(nullptr);
    return pointers;
}

ProcessResult runPrepared(const ProcessRequest& request) {
    ProcessResult result;
    if (access(request.executable.c_str(), X_OK) != 0) {
        return result;
    }
    // Absolute, because the child changes directory. Everything that
    // allocates happens before fork().
    std::error_code pathError;
    const std::filesystem::path directory =
        std::filesystem::absolute(request.workingDirectory, pathError);
    if (pathError) {
        return result;
    }
    const std::string inputPath = (directory / kInputFileName).string();
    const std::string outputPath = (directory / kOutputFileName).string();
    std::vector<std::string> arguments{request.executable.string()};
    arguments.insert(arguments.end(), request.arguments.begin(), request.arguments.end());
    std::vector<std::string> environment = request.environment;
    const std::vector<char*> argumentPointers = toPointerList(arguments);
    const std::vector<char*> environmentPointers = toPointerList(environment);

    const pid_t child = fork();
    if (child < 0) {
        return result;
    }
    if (child == 0) {
        runChild(
            request, argumentPointers.data(),
            environment.empty() ? nullptr : environmentPointers.data(), inputPath.c_str(),
            outputPath.c_str());
    }
    // Also done in the child; whichever runs first wins, so the group exists
    // before anything could need killing.
    setpgid(child, child);

    const auto deadline = std::chrono::steady_clock::now() + request.timeout;
    result.status = ProcessStatus::Finished;
    int waitStatus = 0;
    bool reaped = false;
    while (!reaped) {
        const pid_t waited = waitpid(child, &waitStatus, WNOHANG);
        if (waited == child || (waited < 0 && errno != EINTR)) {
            reaped = true;
            break;
        }
        std::error_code sizeError;
        const auto size = std::filesystem::file_size(outputPath, sizeError);
        if (!sizeError && size > request.maxOutputBytes) {
            result.status = ProcessStatus::OutputLimitExceeded;
            break;
        }
        if (std::chrono::steady_clock::now() >= deadline) {
            result.status = ProcessStatus::TimedOut;
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(kPollMilliseconds));
    }
    kill(-child, SIGKILL);
    if (!reaped) {
        waitpid(child, &waitStatus, 0);
    } else if (WIFEXITED(waitStatus)) {
        result.exitCode = WEXITSTATUS(waitStatus);
    } else if (WIFSIGNALED(waitStatus)) {
        // The shell's convention for "died from a signal".
        result.exitCode = 128 + WTERMSIG(waitStatus);
    }
    result.output = readOutputFile(outputPath, request.maxOutputBytes);
    return result;
}

#endif

}  // namespace

ProcessResult runProcess(const ProcessRequest& request) {
    if (!writeInputFile(request.workingDirectory / kInputFileName, request.input)) {
        return {};
    }
    ProcessResult result = runPrepared(request);
    removeCaptureFiles(request);
    return result;
}

std::string environmentVariable(const std::string& name) {
#ifdef _WIN32
    const std::wstring wideName = wideFromUtf8(name);
    const DWORD size = GetEnvironmentVariableW(wideName.c_str(), nullptr, 0);
    if (size == 0) {
        return "";
    }
    std::wstring value(size, L'\0');
    const DWORD written = GetEnvironmentVariableW(wideName.c_str(), value.data(), size);
    value.resize(written < size ? written : 0);
    return utf8FromWide(value);
#else
    // The app is single-threaded and never modifies its environment.
    const char* const value = std::getenv(name.c_str());  // NOLINT(concurrency-mt-unsafe)
    return value == nullptr ? "" : value;
#endif
}
