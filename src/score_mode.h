#pragma once

#include "mode.h"
#include "score_stats.h"

class HistoryMode;
class SettingsMode;

class ScoreMode : public Mode
{
public:
    void setSettingsMode(SettingsMode *settings);
    void setHistoryMode(HistoryMode *history);
    void load() override;
    void save() override;
    void draw() override;
    bool onPrimaryPress() override;
    bool onPrimaryHoldRepeat() override;
    bool onSecondaryPress() override;
    bool onSecondaryLongPress() override;
    void onEnter() override;
    void onWakeUp() override;
    void reset() override;
    const char *name() const override;
    unsigned long getHoldThreshold() override { return 300; }

private:
    enum class View
    {
        Score,
        Summary,
        Spread,
        Ends
    };

    bool isFinished() const;
    bool undoLastArrow();

    unsigned int totalScore = 0;
    unsigned int arrowCount = 0;
    unsigned int currentArrow = 0;
    bool arrowInProgress = false;
    uint16_t lastDay = 0;
    View view = View::Score;
    ScoreStats stats;
    SettingsMode *settingsMode = nullptr;
    HistoryMode *historyMode = nullptr;
};
