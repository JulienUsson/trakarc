#include "score_mode.h"
#include "settings_mode.h"
#include "ui.h"

void ScoreMode::setSettingsMode(SettingsMode *settings)
{
    settingsMode = settings;
    stats.setSettingsMode(settings);
    history.setSettingsMode(settings);
}

const char *ScoreMode::name() const
{
    switch (view)
    {
    case View::Export:
        return "Export";
    case View::Summary:
        return ScoreStats::pageName(ScoreStats::SUMMARY);
    case View::Spread:
        return ScoreStats::pageName(ScoreStats::SPREAD);
    case View::Ends:
        return ScoreStats::pageName(ScoreStats::ENDS);
    case View::History:
    case View::ConfirmClear:
        return "Historique";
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

void ScoreMode::drawExport() const
{
    gfx().fillRect(0, 28, SCREEN_WIDTH, 137, WHITE);
    gfx().qrcode(stats.exportText().c_str(), 3, 32, 129, 3, false);
    drawCentered("À scanner avec", 184, Font::Small, COLOR_TEXT);
    drawCentered("le téléphone", 204, Font::Small, COLOR_TEXT);
}

void ScoreMode::load()
{
    Preferences prefs;
    prefs.begin("score", true);
    totalScore = prefs.getUInt("total", 0);
    arrowCount = prefs.getUInt("arrows", 0);
    prefs.end();
    stats.load(arrowCount);
    history.load();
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
    switch (view)
    {
    case View::Export:
        drawExport();
        return;
    case View::Summary:
        stats.draw(ScoreStats::SUMMARY);
        return;
    case View::Spread:
        stats.draw(ScoreStats::SPREAD);
        return;
    case View::Ends:
        stats.draw(ScoreStats::ENDS);
        return;
    case View::History:
        history.draw();
        return;
    case View::ConfirmClear:
        drawCentered("Tout effacer ?", 92, Font::Title, COLOR_RED);
        drawCentered("Côté : effacer", 136, Font::Small, COLOR_TEXT);
        drawCentered("Milieu : annuler", 160, Font::Small, COLOR_TEXT);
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
        drawCentered(stats.isComplete() ? "Côté : export" : "Côté : bilan", 158, Font::Small, COLOR_MUTED);
    }
    else
    {
        drawEnd(138, end, arrowCount - end * endSize, endSize, ends, false);
    }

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
    if (view == View::ConfirmClear)
    {
        view = View::History;
        return true;
    }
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
        save();
        return true;
    }
    switch (view)
    {
    case View::Score:
        view = isFinished() && stats.isComplete() ? View::Export : View::Summary;
        break;
    case View::Export:
        view = View::Summary;
        break;
    case View::Summary:
        view = View::Spread;
        break;
    case View::Spread:
        view = View::Ends;
        break;
    case View::Ends:
        view = View::History;
        break;
    case View::ConfirmClear:
        history.clear();
        view = View::History;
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
    if (view == View::History)
    {
        view = View::ConfirmClear;
        return true;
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
    if (arrowCount >= settingsMode->getEndSize())
    {
        history.add(totalScore, arrowCount);
    }
    view = View::Score;
    stats.clear();
    totalScore = 0;
    arrowCount = 0;
    currentArrow = 0;
    arrowInProgress = false;
    save();
}
