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
    const unsigned int endSize = settingsMode->getEndSize();
    const unsigned int endIndex = counter == 0 ? 0 : (counter - 1) / endSize;
    const unsigned int shot = counter - endIndex * endSize;
    drawCentered(String(counter), 84, Font::Huge, COLOR_TEXT);
    drawCentered(counter > 1 ? "flèches" : "flèche", 134, Font::Small, COLOR_MUTED);
    drawCentered(String("Volée ") + (endIndex + 1), 168, Font::Small, COLOR_ACCENT);

    const unsigned int perRow = endSize > 6 ? (endSize + 1) / 2 : endSize;
    for (unsigned int i = 0; i < endSize; i++)
    {
        const unsigned int row = i / perRow;
        const int inRow = row == 0 ? perRow : endSize - perRow;
        const int x = CENTER_X + (2 * (int)(i % perRow) - inRow + 1) * 9;
        gfx().fillSmoothCircle(x, (endSize > 6 ? 190 : 198) + row * 18, 6, i < shot ? COLOR_ACCENT : COLOR_SURFACE);
    }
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
