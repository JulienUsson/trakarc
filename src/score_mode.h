#pragma once

#include "mode.h"
#include "score_history.h"
#include "score_stats.h"

class SettingsMode;

class ScoreMode : public Mode
{
public:
    void setSettingsMode(SettingsMode *settings);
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
        Ends,
        History,
        ConfirmClear
    };

    bool isFinished() const;
    bool undoLastArrow();

    unsigned int totalScore = 0;
    unsigned int arrowCount = 0;
    unsigned int currentArrow = 0;
    bool arrowInProgress = false;
    View view = View::Score;
    ScoreStats stats;
    ScoreHistory history;
    SettingsMode *settingsMode = nullptr;
};
