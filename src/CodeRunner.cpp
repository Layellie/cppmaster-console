#include "CodeRunner.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <random>
#include <sstream>
#include <string_view>
#include <system_error>
#include <utility>

#include "TextEncoding.h"

namespace {

constexpr std::chrono::seconds kCompileTimeout{60};
constexpr std::chrono::seconds kRunTimeout{10};
constexpr std::uint64_t kRunMemoryLimit = 1024ULL * 1024ULL * 1024ULL;
constexpr std::size_t kMaxDiagnosticLines = 15;
constexpr const char* kSourceFileName = "cozum.cpp";
#ifdef _WIN32
constexpr const char* kProgramFileName = "cozum.exe";
constexpr const char* kExecutableSuffix = ".exe";
constexpr char kPathListSeparator = ';';
#else
constexpr const char* kProgramFileName = "cozum";
constexpr const char* kExecutableSuffix = "";
constexpr char kPathListSeparator = ':';
#endif

// A private folder under the system's temporary directory, removed again
// when the run is over.
class TemporaryDirectory {
public:
    TemporaryDirectory() {
        std::error_code errorCode;
        const std::filesystem::path base = std::filesystem::temp_directory_path(errorCode);
        if (errorCode) {
            return;
        }
        std::random_device random;
        const std::filesystem::path candidate =
            base / ("cppmaster-" + std::to_string(random()) + std::to_string(random()));
        // false also means "already exists": never adopt a folder we did not
        // create, because the destructor deletes it.
        if (std::filesystem::create_directory(candidate, errorCode) && !errorCode) {
            path_ = candidate;
        }
    }
    ~TemporaryDirectory() {
        if (!path_.empty()) {
            std::error_code ignored;
            std::filesystem::remove_all(path_, ignored);
        }
    }
    TemporaryDirectory(const TemporaryDirectory&) = delete;
    TemporaryDirectory& operator=(const TemporaryDirectory&) = delete;
    TemporaryDirectory(TemporaryDirectory&&) = delete;
    TemporaryDirectory& operator=(TemporaryDirectory&&) = delete;

    [[nodiscard]] bool isValid() const noexcept {
        return !path_.empty();
    }
    [[nodiscard]] const std::filesystem::path& path() const noexcept {
        return path_;
    }

private:
    std::filesystem::path path_;
};

bool isFile(const std::filesystem::path& path) {
    std::error_code ignored;
    return std::filesystem::is_regular_file(path, ignored);
}

std::optional<std::filesystem::path> findInPathList(
    const std::string& pathList, const std::string& program) {
    std::istringstream stream(pathList);
    std::string directory;
    while (std::getline(stream, directory, kPathListSeparator)) {
        // Relative entries would make the result depend on the folder the
        // app was started from.
        const std::filesystem::path base = pathFromUtf8(directory);
        if (!base.is_absolute()) {
            continue;
        }
        std::filesystem::path candidate = base / (program + kExecutableSuffix);
        if (isFile(candidate)) {
            return candidate;
        }
    }
    return std::nullopt;
}

#ifdef _WIN32

std::vector<std::string> splitLines(const std::string& text) {
    std::vector<std::string> lines;
    std::istringstream stream(text);
    std::string line;
    while (std::getline(stream, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        lines.push_back(line);
    }
    return lines;
}

bool startsWithIgnoringCase(std::string_view text, std::string_view prefix) {
    return text.size() >= prefix.size() &&
           std::ranges::equal(text.substr(0, prefix.size()), prefix, [](char left, char right) {
               const auto lower = [](char character) {
                   return character >= 'A' && character <= 'Z'
                              ? static_cast<char>(character - 'A' + 'a')
                              : character;
               };
               return lower(left) == lower(right);
           });
}

// Runs a batch file through cmd.exe and returns the environment it leaves
// behind.
std::vector<std::string> captureEnvironment(const std::string& batchLines) {
    const std::filesystem::path commandProcessor = pathFromUtf8(environmentVariable("ComSpec"));
    const TemporaryDirectory directory;
    if (!directory.isValid() || !isFile(commandProcessor)) {
        return {};
    }
    {
        std::ofstream script(directory.path() / "ortam.bat", std::ios::binary);
        script << "@echo off\r\nchcp 65001 >nul\r\n" << batchLines << "set\r\n";
        if (!script) {
            return {};
        }
    }
    ProcessRequest request;
    request.executable = commandProcessor;
    // The explicit ".\\" matters where NoDefaultCurrentDirectoryInExePath is
    // set: cmd.exe then no longer looks in the current directory by itself.
    request.arguments = {"/d", "/c", ".\\ortam.bat"};
    request.workingDirectory = directory.path();
    request.timeout = kCompileTimeout;
    const ProcessResult result = runProcess(request);
    if (result.status != ProcessStatus::Finished || result.exitCode != 0) {
        return {};
    }
    std::vector<std::string> variables = splitLines(result.output);
    std::erase_if(variables, [](const std::string& line) {
        return line.find('=') == std::string::npos;
    });
    return variables;
}

std::optional<CompilerInfo> findVisualStudio() {
    // Some shells drop variables whose name contains parentheses.
    std::string programFiles = environmentVariable("ProgramFiles(x86)");
    if (programFiles.empty()) {
        programFiles = environmentVariable("ProgramFiles") + " (x86)";
    }
    const TemporaryDirectory directory;
    if (!directory.isValid()) {
        return std::nullopt;
    }
    ProcessRequest request;
    request.executable =
        pathFromUtf8(programFiles) / "Microsoft Visual Studio" / "Installer" / "vswhere.exe";
    if (!isFile(request.executable)) {
        return std::nullopt;
    }
    request.arguments = {
        "-latest",   "-prerelease",
        "-products", "*",
        "-requires", "Microsoft.VisualStudio.Component.VC.Tools.x86.x64",
        "-property", "installationPath",
        "-utf8"};
    request.workingDirectory = directory.path();
    const ProcessResult found = runProcess(request);
    const std::vector<std::string> lines = splitLines(found.output);
    if (found.status != ProcessStatus::Finished || lines.empty() || lines.front().empty()) {
        return std::nullopt;
    }
    const std::filesystem::path setupScript =
        pathFromUtf8(lines.front()) / "VC" / "Auxiliary" / "Build" / "vcvars64.bat";
    if (!isFile(setupScript)) {
        return std::nullopt;
    }

    std::vector<std::string> environment = captureEnvironment(
        "call \"" + utf8FromPath(setupScript) + "\" >nul 2>&1\r\nset VSLANG=1033\r\n");
    for (const std::string& variable : environment) {
        if (!startsWithIgnoringCase(variable, "Path=")) {
            continue;
        }
        auto compiler = findInPathList(variable.substr(5), "cl");
        if (compiler.has_value()) {
            return CompilerInfo{
                CompilerKind::Msvc, *std::move(compiler), "Visual Studio (cl)",
                std::move(environment)};
        }
    }
    return std::nullopt;
}

// MinGW builds that are commonly installed without being added to PATH.
std::optional<CompilerInfo> findUnlistedMinGw() {
    std::vector<std::filesystem::path> directories = {
        "C:/msys64/ucrt64/bin", "C:/msys64/mingw64/bin", "C:/mingw64/bin"};
    for (const auto& [variable, suffix] :
         {std::pair{"LOCALAPPDATA", "Programs/CLion/bin/mingw/bin"},
          std::pair{"USERPROFILE", "scoop/apps/gcc/current/bin"}}) {
        const std::string base = environmentVariable(variable);
        if (!base.empty()) {
            directories.push_back(pathFromUtf8(base) / suffix);
        }
    }
    for (const std::filesystem::path& directory : directories) {
        if (!isFile(directory / "g++.exe")) {
            continue;
        }
        // Its helper programs load DLLs from this folder, so it has to be on
        // PATH even though the compiler itself is started by full path.
        const std::string text = utf8FromPath(directory);
        return CompilerInfo{
            CompilerKind::GccLike, directory / "g++.exe", "g++ (" + text + ")",
            captureEnvironment("set \"PATH=" + text + ";%PATH%\"\r\n")};
    }
    return std::nullopt;
}

#endif

std::optional<CompilerInfo> findCompiler() {
    const std::string pathList = environmentVariable("PATH");
    for (const char* const program : {"g++", "clang++"}) {
        auto found = findInPathList(pathList, program);
        if (found.has_value()) {
            return CompilerInfo{CompilerKind::GccLike, *std::move(found), program, {}};
        }
    }
#ifdef _WIN32
    auto visualStudio = findVisualStudio();
    return visualStudio.has_value() ? visualStudio : findUnlistedMinGw();
#else
    return std::nullopt;
#endif
}

std::vector<std::string> compilerArguments(const CompilerInfo& compiler) {
    if (compiler.kind == CompilerKind::Msvc) {
        return {
            "/nologo",       "/std:c++20", "/EHsc", "/utf-8", "/permissive-", "/W3",
            kSourceFileName, std::string("/Fe:") + kProgramFileName};
    }
    std::vector<std::string> arguments = {
        "-std=c++20", "-Wall", "-Wextra", "-o", kProgramFileName, kSourceFileName};
#ifdef _WIN32
    // Without this the program would need libstdc++'s DLL at run time.
    if (compiler.executable.stem() == "g++") {
        arguments.emplace_back("-static");
    }
#else
    arguments.emplace_back("-pthread");
#endif
    return arguments;
}

std::string shortenDiagnostics(const std::string& output) {
    std::istringstream stream(output);
    std::string result;
    std::string line;
    std::size_t count = 0;
    while (std::getline(stream, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) {
            line.pop_back();
        }
        // cl echoes the name of the file it is compiling.
        if (line.empty() || line == kSourceFileName) {
            continue;
        }
        if (count == kMaxDiagnosticLines) {
            result += "...\n";
            break;
        }
        result += line + '\n';
        ++count;
    }
    if (!result.empty()) {
        result.pop_back();
    }
    return result;
}

std::vector<std::string> splitWords(const std::string& text) {
    std::vector<std::string> words;
    std::istringstream stream(text);
    std::string word;
    while (stream >> word) {
        words.push_back(word);
    }
    return words;
}

}  // namespace

bool outputMatches(const std::string& actual, const std::string& expected) {
    const std::vector<std::string> actualWords = splitWords(actual);
    const std::vector<std::string> expectedWords = splitWords(expected);
    if (expectedWords.empty()) {
        return actualWords.empty();
    }
    return actualWords.size() >= expectedWords.size() &&
           std::equal(expectedWords.rbegin(), expectedWords.rend(), actualWords.rbegin());
}

const CompilerInfo* CodeRunner::compiler() {
    if (!searched_) {
        compiler_ = findCompiler();
        searched_ = true;
    }
    return compiler_.has_value() ? &*compiler_ : nullptr;
}

CodeRunReport CodeRunner::run(
    const std::string& sourceCode, const std::vector<ExerciseTest>& tests) {
    CodeRunReport report;
    const CompilerInfo* const tool = compiler();
    const TemporaryDirectory directory;
    if (tool == nullptr || !directory.isValid()) {
        return report;
    }
    {
        std::ofstream source(directory.path() / kSourceFileName, std::ios::binary);
        source << sourceCode << '\n';
        if (!source) {
            return report;
        }
    }

    ProcessRequest compileRequest;
    compileRequest.executable = tool->executable;
    compileRequest.arguments = compilerArguments(*tool);
    compileRequest.workingDirectory = directory.path();
    compileRequest.environment = tool->environment;
    compileRequest.timeout = kCompileTimeout;
    const ProcessResult compilation = runProcess(compileRequest);
    report.diagnostics = shortenDiagnostics(utf8FromToolOutput(compilation.output));
    if (compilation.status == ProcessStatus::NotStarted ||
        compilation.status == ProcessStatus::TimedOut) {
        return report;
    }
    const std::filesystem::path program = directory.path() / kProgramFileName;
    if (compilation.exitCode != 0 || !isFile(program)) {
        if (report.diagnostics.empty()) {
            // Real compile errors always come with a message, so a silent
            // failure means the installation itself is broken.
            report.diagnostics = tool->displayName + " mesaj vermeden kapandı (kod " +
                                 std::to_string(compilation.exitCode) + ").";
            return report;
        }
        report.compileStatus = CompileStatus::Failed;
        return report;
    }
    report.compileStatus = CompileStatus::Succeeded;

    for (const ExerciseTest& test : tests) {
        ProcessRequest runRequest;
        runRequest.executable = program;
        runRequest.workingDirectory = directory.path();
        runRequest.input = test.input + '\n';
        runRequest.timeout = kRunTimeout;
        runRequest.memoryLimitBytes = kRunMemoryLimit;
        ProcessResult execution = runProcess(runRequest);

        ExerciseTestResult result;
        result.test = test;
        result.status = execution.status;
        result.exitCode = execution.exitCode;
        result.output = std::move(execution.output);
        result.passed = result.status == ProcessStatus::Finished && result.exitCode == 0 &&
                        outputMatches(result.output, test.expectedOutput);
        const bool stopEarly = result.status != ProcessStatus::Finished;
        report.tests.push_back(std::move(result));
        if (stopEarly) {
            break;
        }
    }
    report.allPassed =
        report.tests.size() == tests.size() &&
        std::ranges::all_of(
            report.tests, [](const ExerciseTestResult& result) { return result.passed; });
    return report;
}
