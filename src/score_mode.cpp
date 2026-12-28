#include "score_mode.h"
#include "settings_mode.h"
#include "ui.h"

void ScoreMode::setSettingsMode(SettingsMode *settings)
{
    settingsMode = settings;
    stats.setSettingsMode(settings);
}

const char *ScoreMode::name() const
{
    if (statsPage >= 0)
    {
        return ScoreStats::pageName((ScoreStats::Page)statsPage);
    }
    return settingsMode->getTargetTypeLabel();
}

void ScoreMode::load()
{
    Preferences prefs;
    prefs.begin("score", true);
    totalScore = prefs.getUInt("total", 0);
    arrowCount = prefs.getUInt("arrows", 0);
    prefs.end();
    stats.load(arrowCount);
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
    if (statsPage >= 0)
    {
        stats.draw((ScoreStats::Page)statsPage);
        return;
    }

    const unsigned int endSize = settingsMode->getEndSize();
    if (arrowInProgress)
    {
        const String arrow = currentArrow == 0 && !settingsMode->isHitOrMiss() ? String("X") : String(currentArrow);
        drawArrowDisc(arrow, 82, 52, settingsMode->getArrowColor(currentArrow));
        drawEnd(149, arrowCount / endSize, arrowCount % endSize, endSize, true);
        drawCentered(String("Total ") + totalScore, 192, Font::Title, COLOR_TEXT);
        drawCentered("Côté : valider", 215, Font::Small, COLOR_MUTED);
        return;
    }

    const unsigned int end = arrowCount == 0 ? 0 : (arrowCount - 1) / endSize;
    drawEnd(138, end, arrowCount - end * endSize, endSize, false);

    if (settingsMode->isHitOrMiss())
    {
        drawCentered(String(totalScore), 72, Font::Huge, COLOR_TEXT);
        drawCentered(totalScore > 1 ? "touchées" : "touchée", 116, Font::Small, COLOR_MUTED);
        drawBar(178, totalScore, arrowCount, COLOR_GREEN);
        drawCentered(String("sur ") + arrowCount, 206, Font::Title, COLOR_TEXT);
        return;
    }

    const unsigned int average = arrowCount == 0 ? 0 : (totalScore * 10 + arrowCount / 2) / arrowCount;
    drawCentered(String(totalScore), 72, Font::Huge, COLOR_TEXT);
    drawCentered(totalScore > 1 ? "points" : "point", 116, Font::Small, COLOR_MUTED);
    drawStat(8, "flèches", String(arrowCount));
    drawStat(70, "moyenne", String(average / 10) + "," + (average % 10));
}

bool ScoreMode::onPrimaryPress()
{
    statsPage = -1;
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
        stats.add(currentArrow);
        currentArrow = 0;
        arrowInProgress = false;
        save();
        return true;
    }
    statsPage = statsPage + 1 < ScoreStats::PAGE_COUNT ? statsPage + 1 : -1;
    return true;
}

bool ScoreMode::onSecondaryLongPress()
{
    if (statsPage < 0 && !arrowInProgress && arrowCount > 0)
    {
        reset();
        return true;
    }
    return false;
}

void ScoreMode::onEnter()
{
    statsPage = -1;
    currentArrow = 0;
    arrowInProgress = false;
}

void ScoreMode::reset()
{
    statsPage = -1;
    stats.clear();
    totalScore = 0;
    arrowCount = 0;
    currentArrow = 0;
    arrowInProgress = false;
    save();
}
