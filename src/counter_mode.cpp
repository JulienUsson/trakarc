#include "counter_mode.h"
#include "calendar.h"
#include "history_mode.h"
#include "profile.h"
#include "settings_mode.h"
#include "ui.h"

void CounterMode::setSettingsMode(SettingsMode *settings)
{
    settingsMode = settings;
}

void CounterMode::setHistoryMode(HistoryMode *history)
{
    historyMode = history;
}

void CounterMode::load()
{
    Preferences prefs;
    prefs.begin(profileStorage("counter").c_str(), true);
    counter = prefs.getUInt("value", 0);
    lastDay = prefs.getUInt("day", 0);
    prefs.end();
}

void CounterMode::save()
{
    Preferences prefs;
    prefs.begin(profileStorage("counter").c_str(), false);
    prefs.putUInt("value", counter);
    prefs.putUInt("day", lastDay);
    prefs.end();
}

void CounterMode::draw()
{
    drawCentered(String(counter), 108, Font::Huge, COLOR_TEXT);
    drawCentered(counter > 1 ? "flèches" : "flèche", 162, Font::Title, COLOR_MUTED);
}

bool CounterMode::incrementCounter(unsigned int value)
{
    counter = (counter + value) % 10000;
    lastDay = today();
    save();
    return true;
}

bool CounterMode::onPrimaryPress()
{
    return incrementCounter(1);
}

bool CounterMode::onPrimaryLongPress()
{
    return incrementCounter(settingsMode->getEndSize());
}

bool CounterMode::onSecondaryPress()
{
    if (counter == 0)
    {
        return false;
    }
    counter--;
    save();
    return true;
}

bool CounterMode::onSecondaryLongPress()
{
    if (counter == 0)
    {
        return false;
    }
    reset();
    return true;
}

void CounterMode::reset()
{
    historyMode->addCount(counter, lastDay);
    counter = 0;
    save();
}
