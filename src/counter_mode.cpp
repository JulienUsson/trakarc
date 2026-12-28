#include "counter_mode.h"
#include "settings_mode.h"
#include "ui.h"

void CounterMode::setSettingsMode(SettingsMode *settings)
{
    settingsMode = settings;
}

void CounterMode::load()
{
    Preferences prefs;
    prefs.begin("counter", true);
    counter = prefs.getUInt("value", 0);
    prefs.end();
}

void CounterMode::save()
{
    Preferences prefs;
    prefs.begin("counter", false);
    prefs.putUInt("value", counter);
    prefs.end();
}

void CounterMode::draw()
{
    drawCentered(String(counter), 110, &fonts::Font7, 2, WHITE);
    M5.Lcd.setFont(&fonts::Font2);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(SILVER);
    M5.Lcd.drawString((String("Volee: ") + settingsMode->getEndSize()).c_str(), 5, SCREEN_HEIGHT - 20);
}

bool CounterMode::incrementCounter(unsigned int value)
{
    counter = (counter + value) % 10000;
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
    counter = 0;
    save();
}
