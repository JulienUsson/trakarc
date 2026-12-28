#pragma once

#include "mode.h"

class HistoryMode;
class SettingsMode;

class CounterMode : public Mode
{
public:
    void setSettingsMode(SettingsMode *settings);
    void setHistoryMode(HistoryMode *history);
    void load() override;
    void save() override;
    void draw() override;
    bool onPrimaryPress() override;
    bool onPrimaryLongPress() override;
    bool onSecondaryPress() override;
    bool onSecondaryLongPress() override;
    bool incrementCounter(unsigned int value);
    void reset() override;
    const char *name() const override { return "Compteur"; }

private:
    unsigned int counter = 0;
    uint16_t lastDay = 0;
    SettingsMode *settingsMode = nullptr;
    HistoryMode *historyMode = nullptr;
};
