#include "CodeExerciseSession.h"

#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <optional>
#include <string>
#include <system_error>
#include <utility>

#include "AtomicFileWrite.h"
#include "CodeExercise.h"
#include "CodeRunner.h"
#include "TextEncoding.h"

namespace {

struct GradeResult {
    bool correct = false;
    bool graded = true;  // false when the tools failed, not the learner
};

// Kept on disk so a compile error can be fixed in an editor instead of
// typing the whole program again.
std::string solutionPathFor(const CodeExercise& exercise) {
    return std::string(kSolutionsDirectory) + "/alistirma-" + std::to_string(exercise.id) + ".cpp";
}

std::optional<std::string> readTextFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        return std::nullopt;
    }
    std::string text{std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
    // Saving writes CRLF on Windows and editors may too. Left in, each retry
    // would save the file with one more '\r' per line.
    std::erase(text, '\r');
    return text;
}

bool saveSolution(const std::string& path, const std::string& code) {
    std::error_code errorCode;
    std::filesystem::create_directories(kSolutionsDirectory, errorCode);
    return !errorCode && atomicWriteTextFile(path, code);
}

std::string missingKeywordsOf(const CodeExercise& exercise, const std::string& code) {
    std::string missing;
    for (const std::string& keyword : exercise.requiredKeywords) {
        if (code.find(keyword) == std::string::npos) {
            missing += (missing.empty() ? "" : ", ") + keyword;
        }
    }
    return missing;
}

void printTestResult(const ConsoleUI& ui, std::size_t number, const ExerciseTestResult& result) {
    const std::string heading = "Test " + std::to_string(number) + ": ";
    if (result.passed) {
        ui.printSuccess(heading + "geçti");
        return;
    }
    ui.printError(heading + "kaldı");
    ui.printLine(
        "  Girdi:    " + (result.test.input.empty() ? "(giriş yok)" : result.test.input));
    ui.printLine("  Beklenen: " + result.test.expectedOutput);
    switch (result.status) {
        case ProcessStatus::TimedOut:
            ui.printLine(
                "  Program 10 saniyede bitmedi ve durduruldu. Sonsuz döngü ya da fazladan bir "
                "cin okuması olabilir.");
            break;
        case ProcessStatus::OutputLimitExceeded:
            ui.printLine(
                "  Program çok fazla çıktı üretti ve durduruldu. Döngünün bitiş koşulunu "
                "kontrol et.");
            break;
        case ProcessStatus::NotStarted:
            ui.printLine("  Program başlatılamadı.");
            break;
        case ProcessStatus::Finished:
            ui.printLine(
                "  Çıkan:    " + (result.output.empty() ? "(çıktı yok)" : result.output));
            if (result.exitCode != 0) {
                ui.printLine(
                    "  Program hata koduyla kapandı (" + std::to_string(result.exitCode) + ").");
            }
            break;
    }
}

GradeResult gradeByRunning(
    AppContext& context, const CodeExercise& exercise, const std::string& code) {
    context.ui.printLine("");
    context.ui.printLine("Kodun derleniyor...");
    const CodeRunReport report = context.codeRunner.run(code, exercise.tests);
    if (report.compileStatus == CompileStatus::Unavailable) {
        context.ui.printError("Derleyici çalıştırılamadı; kodun değerlendirilemedi.");
        if (!report.diagnostics.empty()) {
            context.ui.printLine(report.diagnostics);
        }
        return {.correct = false, .graded = false};
    }
    if (report.compileStatus == CompileStatus::Failed) {
        context.ui.printError("Kod derlenmedi:");
        context.ui.printLine(report.diagnostics);
        return {};
    }
    for (std::size_t index = 0; index < report.tests.size(); ++index) {
        printTestResult(context.ui, index + 1, report.tests[index]);
    }
    if (!report.diagnostics.empty()) {
        context.ui.printHighlight("Derleyici uyarıları:");
        context.ui.printLine(report.diagnostics);
    }
    if (report.allPassed) {
        const std::string missing = missingKeywordsOf(exercise, code);
        if (!missing.empty()) {
            context.ui.printHighlight(
                "Not: çözümün doğru, ama bu alıştırma şunları da çalıştırmayı amaçlıyor: " +
                missing);
        }
    }
    return {.correct = report.allPassed, .graded = true};
}

GradeResult gradeSubmission(
    AppContext& context, const CodeExercise& exercise, const std::string& code) {
    if (!exercise.tests.empty() && context.codeRunner.compiler() != nullptr) {
        return gradeByRunning(context, exercise, code);
    }
    const AnswerResult result =
        context.quizEngine.evaluate(toWriteCodeQuestion(exercise), code, context.settings);
    return {.correct = result.correct, .graded = true};
}

void printSolution(const ConsoleUI& ui, const CodeExercise& exercise) {
    ui.printLine("");
    ui.printLine("Örnek çözüm:");
    ui.printLine(exercise.sampleSolution);
    ui.printLine("");
    ui.printLine("Alternatif çözüm notu:");
    ui.printLine(exercise.alternativeSolutionNote);
    ui.printLine("");
}

// Returns the code to grade, or nullopt once the input is closed.
std::optional<std::string> readTypedCode(AppContext& context) {
    context.ui.printLine(
        "Kodunu birden fazla satır halinde girebilirsin. Bitirmek için BITIR yazıp Enter'a bas.");
    std::string code = context.ui.readMultilineCode();
    if (context.ui.isInputClosed() && code.empty()) {
        return std::nullopt;
    }
    return code;
}

void runCodeExercise(AppContext& context, const CodeExercise& exercise) {
    context.ui.printLine("");
    context.ui.printHeader(std::to_string(exercise.id) + ". " + exercise.title);
    context.ui.printLine(exercise.description);
    context.ui.printLine("");
    context.ui.printLine("Beklenen davranış:");
    context.ui.printLine(exercise.expectedBehavior);
    context.ui.printLine("");
    context.ui.printLine("Örnek giriş: " + exercise.sampleInput);
    context.ui.printLine("Örnek çıktı: " + exercise.sampleOutput);
    context.ui.printLine("");

    int hintLevelUsed = 0;
    context.ui.printLine("Başlamadan önce ipucu görmek ister misin? (E/H)");
    while (true) {
        const std::string wantsHint = context.ui.readLine("Cevabın: ");
        if (context.ui.isInputClosed()) {
            return;
        }
        if (wantsHint != "E" && wantsHint != "e") {
            break;
        }
        if (std::cmp_less(hintLevelUsed, exercise.hints.size())) {
            context.ui.printLine(exercise.hints[static_cast<std::size_t>(hintLevelUsed)]);
            ++hintLevelUsed;
        } else if (!exercise.hints.empty()) {
            context.ui.printLine(exercise.hints.back());
        }
        context.ui.printLine("Başka bir ipucu görmek ister misin? (E/H)");
    }

    const std::string solutionPath = solutionPathFor(exercise);
    std::optional<std::string> code = readTypedCode(context);
    while (code.has_value()) {
        const bool saved = saveSolution(solutionPath, *code);
        const GradeResult grade = gradeSubmission(context, exercise, *code);

        context.ui.printLine("");
        if (grade.correct) {
            const int cappedHintLevel = std::min(hintLevelUsed, 3);
            const double multiplier = 1.0 - (0.25 * static_cast<double>(cappedHintLevel));
            const int xpAwarded =
                static_cast<int>(static_cast<double>(exercise.baseXp) * multiplier);
            context.ui.printSuccess("Doğru! (+" + std::to_string(xpAwarded) + " XP)");
            context.progress.markCodeExerciseCompleted(exercise.id);
            awardXpAndCheckLevelUp(context, xpAwarded);
            saveProgress(context);
            printSolution(context.ui, exercise);
            return;
        }
        if (grade.graded) {
            context.ui.playAlertSound();
            context.ui.printError("Gönderdiğin kod beklenen kriterleri karşılamıyor.");
        }

        context.ui.printLine("");
        if (saved) {
            std::error_code pathError;
            const std::filesystem::path fullPath =
                std::filesystem::absolute(solutionPath, pathError);
            context.ui.printLine(
                "Kodun kaydedildi: " + (pathError ? solutionPath : utf8FromPath(fullPath)));
            context.ui.printMenuItem(1, "Dosyayı düzenledim, tekrar dene");
        } else {
            context.ui.printError("Uyarı: kodun dosyaya kaydedilemedi.");
        }
        context.ui.printMenuItem(2, "Kodu baştan yaz");
        context.ui.printMenuItem(3, "Çözümü göster");
        context.ui.printMenuItem(0, "Geri dön");
        const int choice = context.ui.readMenuChoice(0, 3);
        if (context.ui.isInputClosed() || choice == 0) {
            return;
        }
        if (choice == 3) {
            printSolution(context.ui, exercise);
            return;
        }
        if (choice == 1 && saved) {
            code = readTextFile(solutionPath);
            if (!code.has_value()) {
                context.ui.printError("Dosya okunamadı.");
                code = readTypedCode(context);
            }
        } else {
            code = readTypedCode(context);
        }
    }
}

void runCodeExerciseTier(AppContext& context, const std::string& tier) {
    const auto exercises = context.codeExercises.exercisesForTier(tier);
    bool inTierMenu = true;
    while (inTierMenu) {
        context.ui.printLine("");
        context.ui.printHeader(tier + " Alıştırmaları");
        int completedInTier = 0;
        for (const CodeExercise& exercise : exercises) {
            const bool done = context.progress.isCodeExerciseCompleted(exercise.id);
            if (done) {
                ++completedInTier;
            }
            context.ui.printLine(
                std::string("  [") + (done ? '+' : ' ') + "] " + std::to_string(exercise.id) +
                ". " + exercise.title);
        }
        context.ui.printLine("");
        context.ui.printLine(
            "Tamamlanan: " + std::to_string(completedInTier) + "/" +
            std::to_string(exercises.size()));
        context.ui.printLine("");
        context.ui.printLine("0. Geri dön");
        context.ui.printLine("");
        context.ui.printLine("Alıştırma numarasını gir:");

        int maxExerciseId = 0;
        for (const CodeExercise& allExercise : context.codeExercises.allExercises()) {
            maxExerciseId = std::max(maxExerciseId, allExercise.id);
        }
        const int choice = context.ui.readMenuChoice(0, maxExerciseId);
        if (context.ui.isInputClosed() || choice == 0) {
            inTierMenu = false;
            continue;
        }
        const auto exercise = context.codeExercises.findById(choice);
        if (!exercise.has_value() || exercise->tier != tier) {
            context.ui.printLine("Geçersiz alıştırma numarası.");
            continue;
        }
        runCodeExercise(context, *exercise);
    }
}

}  // namespace

void runCodeExercisesSession(AppContext& context) {
    bool inCodeExercisesMenu = true;
    while (inCodeExercisesMenu) {
        context.ui.printLine("");
        context.ui.printHeader("KOD YAZMA ALIŞTIRMALARI");
        const CompilerInfo* const compiler = context.codeRunner.compiler();
        context.ui.printLine(context.ui.colorize(
            compiler != nullptr
                ? "Derleyici: " + compiler->displayName +
                      ". Kodun derlenip test girdileriyle çalıştırılacak."
                : std::string("Bu bilgisayarda C++ derleyicisi bulunamadı; kodun çalıştırılmadan, "
                              "yalnızca gerekli ifadelere bakılarak değerlendirilecek."),
            TextColor::Dim));
        context.ui.printLine("");
        context.ui.printLine("1. Başlangıç");
        context.ui.printLine("2. Orta");
        context.ui.printLine("3. İleri");
        context.ui.printLine("0. Geri dön");
        context.ui.printLine("");
        context.ui.printLine("Seçimin:");

        const int tierChoice = context.ui.readMenuChoice(0, 3);
        if (context.ui.isInputClosed()) {
            break;
        }
        std::string tier;
        switch (tierChoice) {
            case 1:
                tier = "Başlangıç";
                break;
            case 2:
                tier = "Orta";
                break;
            case 3:
                tier = "İleri";
                break;
            case 0:
                inCodeExercisesMenu = false;
                break;
            default:
                break;
        }
        if (!tier.empty()) {
            runCodeExerciseTier(context, tier);
        }
    }
}
