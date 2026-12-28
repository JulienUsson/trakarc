#include "score_mode.h"
#include "calendar.h"
#include "history_mode.h"
#include "profile.h"
#include "settings_mode.h"
#include "ui.h"

void ScoreMode::setSettingsMode(SettingsMode *settings)
{
    settingsMode = settings;
    stats.setSettingsMode(settings);
}

void ScoreMode::setHistoryMode(HistoryMode *history)
{
    historyMode = history;
}

const char *ScoreMode::name() const
{
    switch (view)
    {
    case View::Summary:
        return ScoreStats::pageName(ScoreStats::SUMMARY);
    case View::Spread:
        return ScoreStats::pageName(ScoreStats::SPREAD);
    case View::Ends:
        return ScoreStats::pageName(ScoreStats::ENDS);
    default:
        return settingsMode->getTargetTypeLabel();
    }
}

bool ScoreMode::isFinished() const
{
    const unsigned int ends = settingsMode->getSessionEnds();
    return ends > 0 && arrowCount >= ends * settingsMode->getEndSize();
}

bool ScoreMode::undoLastArrow()
{
    const int value = stats.removeLast();
    if (value < 0)
    {
        return false;
    }
    totalScore -= value;
    arrowCount--;
    currentArrow = value;
    arrowInProgress = true;
    save();
    return true;
}

void ScoreMode::load()
{
    Preferences prefs;
    prefs.begin(profileStorage("score").c_str(), true);
    totalScore = prefs.getUInt("total", 0);
    arrowCount = prefs.getUInt("arrows", 0);
    lastDay = prefs.getUInt("day", 0);
    prefs.end();
    stats.load(arrowCount);
}

void ScoreMode::save()
{
    Preferences prefs;
    prefs.begin(profileStorage("score").c_str(), false);
    prefs.putUInt("total", totalScore);
    prefs.putUInt("arrows", arrowCount);
    prefs.putUInt("day", lastDay);
    prefs.end();
}

void ScoreMode::draw()
{
    switch (view)
    {
    case View::Summary:
        stats.draw(ScoreStats::SUMMARY);
        return;
    case View::Spread:
        stats.draw(ScoreStats::SPREAD);
        return;
    case View::Ends:
        stats.draw(ScoreStats::ENDS);
        return;
    default:
        break;
    }

    const unsigned int endSize = settingsMode->getEndSize();
    const unsigned int ends = settingsMode->getSessionEnds();
    if (arrowInProgress)
    {
        const String arrow = currentArrow == 0 && !settingsMode->isHitOrMiss() ? String("X") : String(currentArrow);
        drawArrowDisc(arrow, 82, 52, settingsMode->getArrowColor(currentArrow));
        drawEnd(149, arrowCount / endSize, arrowCount % endSize, endSize, ends, true);
        drawCentered(String("Total ") + totalScore, 192, Font::Title, COLOR_TEXT);
        drawCentered("Côté : valider", 215, Font::Small, COLOR_MUTED);
        return;
    }

    const unsigned int end = arrowCount == 0 ? 0 : (arrowCount - 1) / endSize;
    if (isFinished())
    {
        drawCentered("Séance finie", 140, Font::Small, COLOR_GREEN);
        drawCentered("Côté : résumé", 158, Font::Small, COLOR_MUTED);
    }
    else
    {
        drawEnd(138, end, arrowCount - end * endSize, endSize, ends, false);
    }

    const unsigned int distance = settingsMode->getDistance();
    const String suffix = distance ? String(" à ") + distance + " m" : String();
    if (settingsMode->isHitOrMiss())
    {
        drawCentered(String(totalScore), 72, Font::Huge, COLOR_TEXT);
        drawCentered(String(totalScore > 1 ? "touchées" : "touchée") + suffix, 116, Font::Small, COLOR_MUTED);
        drawBar(178, totalScore, arrowCount, COLOR_GREEN);
        drawCentered(String("sur ") + arrowCount, 206, Font::Title, COLOR_TEXT);
        return;
    }

    const unsigned int average = arrowCount == 0 ? 0 : (totalScore * 10 + arrowCount / 2) / arrowCount;
    drawCentered(String(totalScore), 72, Font::Huge, COLOR_TEXT);
    drawCentered(String(totalScore > 1 ? "points" : "point") + suffix, 116, Font::Small, COLOR_MUTED);
    drawStat(8, "flèches", String(arrowCount));
    drawStat(70, "moyenne", String(average / 10) + "," + (average % 10));
}

bool ScoreMode::onPrimaryPress()
{
    if (view != View::Score)
    {
        view = View::Score;
        if (isFinished())
        {
            return true;
        }
    }
    if (isFinished() && !arrowInProgress)
    {
        return undoLastArrow();
    }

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
    return (arrowInProgress || (view == View::Score && !isFinished())) && onPrimaryPress();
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
        lastDay = today();
        save();
        return true;
    }
    switch (view)
    {
    case View::Score:
        view = View::Summary;
        break;
    case View::Summary:
        view = View::Spread;
        break;
    case View::Spread:
        view = View::Ends;
        break;
    default:
        view = View::Score;
        break;
    }
    return true;
}

bool ScoreMode::onSecondaryLongPress()
{
    if (arrowInProgress)
    {
        return undoLastArrow();
    }
    if (view == View::Score && arrowCount > 0)
    {
        reset();
        return true;
    }
    return false;
}

void ScoreMode::onWakeUp()
{
    view = View::Score;
}

void ScoreMode::onEnter()
{
    view = View::Score;
    currentArrow = 0;
    arrowInProgress = false;
}

void ScoreMode::reset()
{
    historyMode->addScore(totalScore, arrowCount, lastDay);
    view = View::Score;
    stats.clear();
    totalScore = 0;
    arrowCount = 0;
    currentArrow = 0;
    arrowInProgress = false;
    save();
}
