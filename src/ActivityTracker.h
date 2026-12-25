#pragma once

#include <map>
#include <string>
#include <vector>

struct TopicStats {
    int answered = 0;
    int correct = 0;
    // Outcomes of the latest answers, oldest first, as '1' (right) and '0'
    // (wrong). "Weak" is judged on this window: on lifetime totals a topic
    // that started badly would stay weak long after it was learned.
    std::string recent;
};

struct DayActivity {
    int answered = 0;
    int correct = 0;
    // Stored rather than recomputed, so changing the goal later cannot
    // rewrite the streak that was earned under the old one.
    bool goalMet = false;
};

struct WeakTopic {
    int topicId = 0;
    int recentPercent = 0;
};

[[nodiscard]] int percentOf(int part, int whole);
[[nodiscard]] int recentPercentOf(const TopicStats& stats);

class ActivityTracker {
public:
    // Returns true when this answer is the one that reached today's goal.
    bool recordAnswer(int topicId, bool correct, int today, int dailyGoal);

    [[nodiscard]] TopicStats statsFor(int topicId) const;
    [[nodiscard]] DayActivity activityOn(int day) const;

    // Consecutive days, ending today, on which the goal was met. Today counts
    // once met but does not break the streak while it is still open.
    [[nodiscard]] int goalStreak(int today) const;
    [[nodiscard]] int longestGoalStreak() const;

    // Topics with enough recent answers to judge and a success rate below
    // the threshold, weakest first.
    [[nodiscard]] std::vector<WeakTopic> weakTopics() const;

    // Returns true if the file was corrupted (it is then backed up and the
    // tracker is left empty), matching the other trackers.
    [[nodiscard]] bool loadFromFile(const std::string& filePath, const std::string& backupPath);
    [[nodiscard]] bool saveToFile(const std::string& filePath) const;

private:
    // Ordered so the saved file is stable between runs.
    std::map<int, TopicStats> statsByTopicId_;
    std::map<int, DayActivity> activityByDay_;
};
