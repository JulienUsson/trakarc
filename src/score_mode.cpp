#include "score_mode.h"
#include "settings_mode.h"
#include "ui.h"

void ScoreMode::setSettingsMode(SettingsMode *settings)
{
    settingsMode = settings;
}

const char *ScoreMode::name() const
{
    static String name;
    name = "Score ";
    if (settingsMode)
    {
        name += settingsMode->getTargetTypeLabel();
    }
    return name.c_str();
}

void ScoreMode::load()
{
    Preferences prefs;
    prefs.begin("score", true);
    totalScore = prefs.getUInt("total", 0);
    arrowCount = prefs.getUInt("arrows", 0);
    prefs.end();
}

void ScoreMode::save()
{
    Preferences prefs;
    prefs.begin("score", false);
    prefs.putUInt("total", totalScore);
    prefs.putUInt("arrows", arrowCount);
    prefs.end();
}

void ScoreMode::draw()
{
    if (arrowInProgress)
    {
        String arrow = currentArrow == 0 ? String("X") : String(currentArrow);
        drawCentered(arrow, 80, &fonts::FreeSansBold24pt7b, 2, settingsMode->getArrowColor(currentArrow));
    }

    drawCentered("Total", 140, &fonts::Font2, 1, SILVER);
    drawCentered(String(totalScore), 173, &fonts::FreeSansBold24pt7b, 1, WHITE);

    M5.Lcd.setFont(&fonts::Font2);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(SILVER);
    M5.Lcd.drawString((String("Fleches: ") + arrowCount).c_str(), 5, SCREEN_HEIGHT - 20);
}

bool ScoreMode::onPrimaryPress()
{
    unsigned int maxScore = settingsMode->getMaxScore();
    unsigned int minScore = settingsMode->getMinScore();

    if (!arrowInProgress)
    {
        currentArrow = maxScore;
        arrowInProgress = true;
    }
    else if (currentArrow > minScore)
    {
        currentArrow--;
    }
    else if (currentArrow == minScore)
    {
        currentArrow = 0;
    }
    else
    {
        currentArrow = maxScore;
    }

    return true;
}

bool ScoreMode::onPrimaryHoldRepeat()
{
    return onPrimaryPress();
}

bool ScoreMode::onSecondaryPress()
{
    if (arrowInProgress)
    {
        totalScore += currentArrow;
        arrowCount++;
        currentArrow = 0;
        arrowInProgress = false;
        save();
        return true;
    }
    return false;
}

bool ScoreMode::onSecondaryLongPress()
{
    if (!arrowInProgress && totalScore > 0)
    {
        reset();
        return true;
    }
    return false;
}

void ScoreMode::onEnter()
{
    currentArrow = 0;
    arrowInProgress = false;
}

void ScoreMode::reset()
{
    totalScore = 0;
    arrowCount = 0;
    currentArrow = 0;
    arrowInProgress = false;
    save();
}
