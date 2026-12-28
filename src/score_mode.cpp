#include "score_mode.h"
#include "settings_mode.h"
#include "ui.h"

void ScoreMode::setSettingsMode(SettingsMode *settings)
{
    settingsMode = settings;
}

const char *ScoreMode::name() const
{
    return settingsMode->getTargetTypeLabel();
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
        const String arrow = currentArrow == 0 && !settingsMode->isHitOrMiss() ? String("X") : String(currentArrow);
        drawArrowDisc(arrow, 88, 54, settingsMode->getArrowColor(currentArrow));
        drawCentered(String("Total ") + totalScore, 170, Font::Title, COLOR_TEXT);
        drawCentered("Côté : valider", 202, Font::Small, COLOR_MUTED);
        return;
    }

    if (settingsMode->isHitOrMiss())
    {
        drawCentered(String(totalScore), 84, Font::Huge, COLOR_TEXT);
        drawCentered(totalScore > 1 ? "touchées" : "touchée", 134, Font::Small, COLOR_MUTED);
        drawBar(162, totalScore, arrowCount, COLOR_GREEN);
        drawCentered(String("sur ") + arrowCount, 194, Font::Title, COLOR_TEXT);
        return;
    }

    const unsigned int average = arrowCount == 0 ? 0 : (totalScore * 10 + arrowCount / 2) / arrowCount;
    drawCentered(String(totalScore), 84, Font::Huge, COLOR_TEXT);
    drawCentered(totalScore > 1 ? "points" : "point", 134, Font::Small, COLOR_MUTED);
    drawStat(8, "flèches", String(arrowCount));
    drawStat(70, "moyenne", String(average / 10) + "," + (average % 10));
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
    if (!arrowInProgress && arrowCount > 0)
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
