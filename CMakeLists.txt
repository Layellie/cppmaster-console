cmake_minimum_required(VERSION 3.20)

project(CppMasterConsole
    VERSION 1.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Static CRT linking so CppMasterConsole.exe runs standalone on a machine
# without the Visual C++ Redistributable installed (needed for the
# download-and-run distribution path — see install.ps1).
if (MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

function(apply_strict_warnings target)
    if (MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8)
    else()
        target_compile_options(
            ${target}
            PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wshadow
        )
    endif()
endfunction()

add_library(CppMasterConsoleLib STATIC
    src/Enums.h
    src/UserProgress.h
    src/UserProgress.cpp
    src/Lesson.h
    src/LessonManager.h
    src/LessonManager.cpp
    src/LessonContent.h
    src/LessonContentSection2.cpp
    src/LessonContentSection3.cpp
    src/LessonContentSection4.cpp
    src/LessonContentSection5.cpp
    src/LessonContentSection6.cpp
    src/LessonContentSection7.cpp
    src/LessonContentSection8.cpp
    src/LessonContentSection9.cpp
    src/LessonContentSection10.cpp
    src/LessonContentSection11.cpp
    src/LessonContentSection12.cpp
    src/ConsoleUI.h
    src/ConsoleUI.cpp
    src/Question.h
    src/QuestionManager.h
    src/QuestionManager.cpp
    src/QuestionContent.h
    src/QuestionsSection2.cpp
    src/QuestionsSection3.cpp
    src/QuestionsSection4.cpp
    src/QuestionsSection5.cpp
    src/QuestionsSection6.cpp
    src/QuestionsSection7.cpp
    src/QuestionsSection8.cpp
    src/QuestionsSection9.cpp
    src/QuestionsSection10.cpp
    src/QuestionsSection11.cpp
    src/QuestionsSection12.cpp
    src/QuestionsScenarioMatching.cpp
    src/QuestionsSection1.cpp
    src/QuizEngine.h
    src/QuizEngine.cpp
    src/QuizSelection.h
    src/LevelSystem.h
    src/TopicLock.h
    src/AchievementTracker.h
    src/AchievementTracker.cpp
    src/AtomicFileWrite.h
    src/AtomicFileWrite.cpp
    src/ParseUtil.h
    src/ProgressManager.h
    src/ProgressManager.cpp
    src/Settings.h
    src/SettingsManager.h
    src/SettingsManager.cpp
    src/MistakeTracker.h
    src/MistakeTracker.cpp
    src/FnvHash.h
    src/GeneratedQuestion.h
    src/QuestionHistory.h
    src/QuestionHistory.cpp
    src/IQuestionGenerator.h
    src/QuestionGenerationEngine.h
    src/QuestionGenerationEngine.cpp
    src/generators/IntArithmeticPredictGenerator.h
    src/generators/IntArithmeticPredictGenerator.cpp
    src/generators/BoolOutputPredictGenerator.h
    src/generators/BoolOutputPredictGenerator.cpp
    src/ActivityTracker.h
    src/ActivityTracker.cpp
    src/Calendar.h
    src/Calendar.cpp
    src/CodeRunner.h
    src/CodeRunner.cpp
    src/ProcessRunner.h
    src/ProcessRunner.cpp
    src/QuestionPresentation.h
    src/QuestionPresentation.cpp
    src/StudyTools.h
    src/StudyTools.cpp
    src/TextEncoding.h
    src/TextEncoding.cpp
    src/TopicSearch.h
    src/TopicSearch.cpp
    src/AppContext.h
    src/AppContext.cpp
    src/MenuFormatting.h
    src/MenuFormatting.cpp
    src/SettingsScreen.h
    src/SettingsScreen.cpp
    src/CodeExerciseSession.h
    src/CodeExerciseSession.cpp
    src/QuizSession.h
    src/QuizSession.cpp
    src/ExamSession.h
    src/ExamSession.cpp
    src/Application.h
    src/Application.cpp
    src/HintProvider.h
    src/HintProvider.cpp
    src/AdaptiveDifficulty.h
    src/CodeExercise.h
    src/CodeExerciseManager.h
    src/CodeExerciseManager.cpp
    src/ExamContent.h
    src/ExamContent.cpp
    src/ParameterDomain.h
    src/GeneratedQuestionValidator.h
    src/GeneratedQuestionValidator.cpp
    src/GeneratorCatalog.h
    src/GeneratorCatalog.cpp
    src/GeneratorRegistry.h
    src/GeneratorRegistry.cpp
    src/GeneratorScoring.h
    src/GeneratorScoring.cpp
    src/generators/ArithmeticOperatorPredictGenerator.h
    src/generators/ArithmeticOperatorPredictGenerator.cpp
    src/generators/ModOperatorPredictGenerator.h
    src/generators/ModOperatorPredictGenerator.cpp
    src/generators/IfElsePredictGenerator.h
    src/generators/IfElsePredictGenerator.cpp
    src/generators/ForLoopSumPredictGenerator.h
    src/generators/ForLoopSumPredictGenerator.cpp
    src/generators/WhileLoopCountPredictGenerator.h
    src/generators/WhileLoopCountPredictGenerator.cpp
    src/generators/ArrayElementPredictGenerator.h
    src/generators/ArrayElementPredictGenerator.cpp
    src/generators/VectorPushBackPredictGenerator.h
    src/generators/VectorPushBackPredictGenerator.cpp
    src/generators/StringConcatPredictGenerator.h
    src/generators/StringConcatPredictGenerator.cpp
    src/generators/FunctionReturnPredictGenerator.h
    src/generators/FunctionReturnPredictGenerator.cpp
    src/generators/PointerDereferencePredictGenerator.h
    src/generators/PointerDereferencePredictGenerator.cpp
    src/generators/ClassMemberPredictGenerator.h
    src/generators/ClassMemberPredictGenerator.cpp
    src/generators/InheritanceOverridePredictGenerator.h
    src/generators/InheritanceOverridePredictGenerator.cpp
    src/generators/MapLookupPredictGenerator.h
    src/generators/MapLookupPredictGenerator.cpp
    src/generators/SortWithLambdaPredictGenerator.h
    src/generators/SortWithLambdaPredictGenerator.cpp
    src/generators/TryCatchPredictGenerator.h
    src/generators/TryCatchPredictGenerator.cpp
)

target_include_directories(CppMasterConsoleLib PUBLIC src)
# Single source of truth for the version: the project() call above. The app
# displays this, so a release can always be traced back to a build.
target_compile_definitions(CppMasterConsoleLib
    PUBLIC CPPMASTER_VERSION="${PROJECT_VERSION}")
apply_strict_warnings(CppMasterConsoleLib)

add_executable(CppMasterConsole src/main.cpp)
target_link_libraries(CppMasterConsole PRIVATE CppMasterConsoleLib)
apply_strict_warnings(CppMasterConsole)

enable_testing()

add_executable(CppMasterConsoleTests
    tests/TestRunner.h
    tests/CrashReporting.h
    tests/main.cpp
    tests/TestSelfPath.h
    tests/ActivityTrackerTests.cpp
    tests/CalendarTests.cpp
    tests/ProcessRunnerTests.cpp
    tests/QuestionPresentationTests.cpp
    tests/TopicSearchTests.cpp
    tests/FnvHashTests.cpp
    tests/LevelSystemTests.cpp
    tests/TopicLockTests.cpp
    tests/UserProgressTests.cpp
    tests/ConsoleUITests.cpp
    tests/TextLayoutTests.cpp
    tests/QuizEngineTests.cpp
    tests/QuizSelectionTests.cpp
    tests/ProgressManagerTests.cpp
    tests/MistakeTrackerTests.cpp
    tests/AchievementTrackerTests.cpp
    tests/QuestionHistoryTests.cpp
    tests/QuestionGenerationEngineTests.cpp
    tests/GeneratorsTests.cpp
    tests/QuestionManagerTests.cpp
    tests/LessonManagerTests.cpp
    tests/SettingsManagerTests.cpp
    tests/HintProviderTests.cpp
    tests/CodeExerciseManagerTests.cpp
    tests/CodeExerciseTests.cpp
    tests/AdaptiveDifficultyTests.cpp
    tests/ExamContentTests.cpp
    tests/ParameterDomainTests.cpp
    tests/GeneratedQuestionValidatorTests.cpp
    tests/GeneratorRegistryTests.cpp
    tests/GeneratorScoringTests.cpp
    tests/Generators/ArithmeticOperatorPredictGeneratorTests.cpp
    tests/Generators/ModOperatorPredictGeneratorTests.cpp
    tests/Generators/IfElsePredictGeneratorTests.cpp
    tests/Generators/ForLoopSumPredictGeneratorTests.cpp
    tests/Generators/WhileLoopCountPredictGeneratorTests.cpp
    tests/Generators/ArrayElementPredictGeneratorTests.cpp
    tests/Generators/VectorPushBackPredictGeneratorTests.cpp
    tests/Generators/StringConcatPredictGeneratorTests.cpp
    tests/Generators/FunctionReturnPredictGeneratorTests.cpp
    tests/Generators/PointerDereferencePredictGeneratorTests.cpp
    tests/Generators/ClassMemberPredictGeneratorTests.cpp
    tests/Generators/InheritanceOverridePredictGeneratorTests.cpp
    tests/Generators/MapLookupPredictGeneratorTests.cpp
    tests/Generators/SortWithLambdaPredictGeneratorTests.cpp
    tests/Generators/TryCatchPredictGeneratorTests.cpp
)
target_link_libraries(CppMasterConsoleTests PRIVATE CppMasterConsoleLib)
target_include_directories(CppMasterConsoleTests PRIVATE tests)
apply_strict_warnings(CppMasterConsoleTests)

add_test(NAME CppMasterConsoleTests COMMAND CppMasterConsoleTests)

# Compiles the sample solution of every code exercise with the compiler the
# app would find for a learner, and skips itself when there is none. Split in
# parts so `ctest -j` can run them side by side.
add_executable(CppMasterConsoleExerciseTests
    tests/CrashReporting.h
    tests/ExerciseTests/main.cpp
)
target_link_libraries(CppMasterConsoleExerciseTests PRIVATE CppMasterConsoleLib)
target_include_directories(CppMasterConsoleExerciseTests PRIVATE tests)
apply_strict_warnings(CppMasterConsoleExerciseTests)

set(EXERCISE_TEST_PARTS 4)
math(EXPR LAST_EXERCISE_TEST_PART "${EXERCISE_TEST_PARTS} - 1")
foreach(part RANGE ${LAST_EXERCISE_TEST_PART})
    add_test(NAME CppMasterConsoleExerciseTests_${part}
        COMMAND CppMasterConsoleExerciseTests ${part} ${EXERCISE_TEST_PARTS})
    set_tests_properties(CppMasterConsoleExerciseTests_${part}
        PROPERTIES SKIP_RETURN_CODE 77)
endforeach()

# Deliberately not registered via add_test(): this exercises the full
# 17-generator system over 10,000+ iterations (~10s), which would make the
# default `ctest` run an order of magnitude slower. Build normally (so it
# stays compile-verified) and run manually:
# ./build/Debug/CppMasterConsoleStressTests.exe
add_executable(CppMasterConsoleStressTests
    tests/TestRunner.h
    tests/CrashReporting.h
    tests/StressTests/main.cpp
    tests/StressTests/GenerationStressTests.cpp
)
target_link_libraries(CppMasterConsoleStressTests PRIVATE CppMasterConsoleLib)
target_include_directories(CppMasterConsoleStressTests PRIVATE tests)
apply_strict_warnings(CppMasterConsoleStressTests)
