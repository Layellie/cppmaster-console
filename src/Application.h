#pragma once

#include <memory>
#include <random>
#include <string>
#include <vector>

#include "AchievementTracker.h"
#include "ActivityTracker.h"
#include "AppContext.h"
#include "CodeExerciseManager.h"
#include "CodeRunner.h"
#include "ConsoleUI.h"
#include "GeneratedQuestionValidator.h"
#include "GeneratorCatalog.h"
#include "GeneratorRegistry.h"
#include "GeneratorScoring.h"
#include "HintProvider.h"
#include "LessonManager.h"
#include "LevelSystem.h"
#include "MistakeTracker.h"
#include "ProgressManager.h"
#include "QuestionGenerationEngine.h"
#include "QuestionManager.h"
#include "QuizEngine.h"
#include "QuizSelection.h"
#include "Settings.h"
#include "SettingsManager.h"
#include "UserProgress.h"

class Application {
public:
    Application();

    void run();

private:
    [[nodiscard]] AppContext makeContext() noexcept;
    void runFirstLaunchSkillSelection();
    void showMainMenu();
    void handleChoice(int choice);
    void showTopicBrowser();
    void openTopic(int topicId);
    void showLessonContent(const Lesson& lesson);
    void runTopicQuiz(int topicId);
    void saveProgress();
    void resetProgress();
    void showMistakeReview();
    void showStatistics();
    void runDailyReview();
    void runWeakTopics();
    void searchTopic();
    void showCheatSheet();
    void runQuickTest();
    void showAchievements();
    void showExamMenu();
    void runCodeExercises();
    void showSettingsMenu();
    void ensureDataDirectoryExists();

    ConsoleUI ui_;
    LessonManager lessons_;
    QuestionManager questions_;
    QuizEngine quizEngine_;
    UserProgress progress_;
    ProgressManager progressManager_;
    MistakeTracker mistakes_;
    AchievementTracker achievements_;
    ActivityTracker activity_;
    CodeExerciseManager codeExercises_;
    CodeRunner codeRunner_;
    QuestionGenerationEngine generationEngine_;
    // Owns every generator; GeneratorRegistry below stores non-owning
    // pointers into these, so this must be declared first and outlive it.
    std::vector<std::unique_ptr<IQuestionGenerator>> generators_;
    GeneratorRegistry generatorRegistry_;
    GeneratorScoring generatorScoring_;
    GeneratedQuestionValidator generatedQuestionValidator_;
    Settings settings_;
    SettingsManager settingsManager_;
    std::mt19937_64 randomEngine_;
    // Well above static question IDs (1..3488) so generated Quick Test
    // questions can never collide with persisted static mistake records.
    int nextGeneratedQuestionId_ = 1'000'000;
    bool running_ = true;
    bool isFirstLaunch_ = false;
};
