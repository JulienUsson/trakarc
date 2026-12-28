#include "score_stats.h"
#include "settings_mode.h"
#include "ui.h"

const char *ScoreStats::pageName(Page page)
{
    switch (page)
    {
    case SUMMARY:
        return "Résumé";
    case SPREAD:
        return "Répartition";
    default:
        return "Volées";
    }
}

void ScoreStats::load(unsigned int arrowCount)
{
    Preferences prefs;
    prefs.begin("stats", true);
    count = prefs.getBytesLength("arrows") > 0 ? prefs.getBytes("arrows", arrows, MAX_ARROWS) : 0;
    prefs.end();
    complete = count == arrowCount;
}

void ScoreStats::add(unsigned int value)
{
    if (!complete || count >= MAX_ARROWS)
    {
        complete = false;
        return;
    }
    arrows[count++] = value;
    save();
}

int ScoreStats::removeLast()
{
    if (!complete || count == 0)
    {
        return -1;
    }
    const int value = arrows[--count];
    save();
    return value;
}

void ScoreStats::save() const
{
    Preferences prefs;
    prefs.begin("stats", false);
    if (count == 0)
    {
        prefs.clear();
    }
    else
    {
        prefs.putBytes("arrows", arrows, count);
    }
    prefs.end();
}

void ScoreStats::clear()
{
    count = 0;
    complete = true;
    save();
}

String ScoreStats::exportEnds(bool arrowValues, bool totals) const
{
    const unsigned int endSize = settingsMode->getEndSize();
    String text;
    for (unsigned int start = 0; start < count; start += endSize)
    {
        for (unsigned int i = start; arrowValues && i < count && i < start + endSize; i++)
        {
            text += i == start ? "" : "-";
            text += arrows[i] == 0 && !settingsMode->isHitOrMiss() ? String("X") : String(arrows[i]);
        }
        if (totals)
        {
            text += arrowValues ? ":" : "";
            text += String(endTotal(start / endSize));
        }
        text += arrowValues ? "%0A" : "-";
    }
    return text;
}

String ScoreStats::exportText() const
{
    unsigned int total = 0;
    for (unsigned int i = 0; i < count; i++)
    {
        total += arrows[i];
    }
    String header = "mailto:?subject=Trakarc%20";
    for (const char *c = settingsMode->getTargetTypeLabel(); *c; c++)
    {
        header += *c == ' ' ? String("%20") : String(*c);
    }
    header += "&body=";
    header += String(total) + "/" + String(count * settingsMode->getMaxScore()) + "%0A";

    const String detailed = header + exportEnds(true, true);
    if (detailed.length() <= MAX_EXPORT_LENGTH)
    {
        return detailed;
    }
    const String arrowsOnly = header + exportEnds(true, false);
    return arrowsOnly.length() <= MAX_EXPORT_LENGTH ? arrowsOnly : header + exportEnds(false, true);
}

unsigned int ScoreStats::endTotal(unsigned int end) const
{
    const unsigned int endSize = settingsMode->getEndSize();
    unsigned int total = 0;
    for (unsigned int i = end * endSize; i < count && i < (end + 1) * endSize; i++)
    {
        total += arrows[i];
    }
    return total;
}

void ScoreStats::draw(Page page) const
{
    if (!complete || count == 0)
    {
        drawCentered(complete ? "Aucune flèche" : "Disponible après", 110, Font::Small, COLOR_TEXT);
        drawCentered(complete ? "enregistrée" : "une remise à zéro", 132, Font::Small, COLOR_TEXT);
        return;
    }
    switch (page)
    {
    case SUMMARY:
        drawSummary();
        break;
    case SPREAD:
        drawSpread();
        break;
    default:
        drawEnds();
        break;
    }
}

void ScoreStats::drawRow(int row, const char *label, const String &value) const
{
    const int y = 28 + row * 33;
    gfx().fillSmoothRoundRect(5, y, SCREEN_WIDTH - 10, 30, 8, COLOR_SURFACE);
    drawText(label, 12, y + 15, Font::Small, COLOR_MUTED, middle_left, 72);
    drawText(value, SCREEN_WIDTH - 12, y + 15, Font::Small, COLOR_TEXT, middle_right, 48);
}

void ScoreStats::drawSummary() const
{
    const unsigned int maxScore = settingsMode->getMaxScore();
    const unsigned int endCount = count / settingsMode->getEndSize();
    unsigned int total = 0, best = 0, missed = 0, streak = 0, longestStreak = 0;
    for (unsigned int i = 0; i < count; i++)
    {
        total += arrows[i];
        best += arrows[i] == maxScore;
        missed += arrows[i] == 0;
        streak = arrows[i] == 0 ? 0 : streak + 1;
        longestStreak = max(longestStreak, streak);
    }
    unsigned int endsTotal = 0, bestEnd = 0;
    for (unsigned int end = 0; end < endCount; end++)
    {
        endsTotal += endTotal(end);
        bestEnd = max(bestEnd, endTotal(end));
    }

    if (settingsMode->isHitOrMiss())
    {
        drawRow(0, "Réussite", formatPercent(total, count));
        drawRow(1, "Série max", String(longestStreak));
    }
    else
    {
        drawRow(0, "Moy. flèche", formatAverage(total, count));
        drawRow(1, (String("Flèches à ") + maxScore).c_str(), formatPercent(best, count));
    }
    drawRow(2, "Moy. volée", endCount ? formatAverage(endsTotal, endCount) : String("-"));
    drawRow(3, "Meilleure", endCount ? String(bestEnd) : String("-"));
    drawRow(4, "Dernière", endCount ? String(endTotal(endCount - 1)) : String("-"));
    drawRow(5, "Manquées", String(missed));
}

void ScoreStats::drawValueBar(int y, const String &label, unsigned int value, unsigned int max, const String &text, uint16_t color) const
{
    const int width = 72;
    drawText(label, 26, y, Font::Small, COLOR_TEXT, middle_right, 22);
    gfx().fillSmoothRoundRect(31, y - 5, width, 10, 4, COLOR_SURFACE);
    if (value > 0)
    {
        const int length = width * value / max;
        gfx().fillSmoothRoundRect(31, y - 5, length < 8 ? 8 : length, 10, 4, color);
    }
    drawText(text, SCREEN_WIDTH - 6, y, Font::Small, COLOR_MUTED, middle_right, 24);
}

void ScoreStats::drawSpread() const
{
    unsigned int counts[11] = {};
    unsigned int highest = 0;
    for (unsigned int i = 0; i < count; i++)
    {
        const unsigned int value = arrows[i] > 10 ? 10 : arrows[i];
        highest = max(highest, ++counts[value]);
    }

    const unsigned int maxScore = settingsMode->getMaxScore();
    const unsigned int minScore = settingsMode->getMinScore();
    const int rows = maxScore - minScore + 2;
    const int spacing = min(28, 192 / rows);
    int y = 30 + spacing / 2;
    for (int row = 0; row < rows; row++, y += spacing)
    {
        const unsigned int value = row == rows - 1 ? 0 : maxScore - row;
        const bool missed = value == 0 && !settingsMode->isHitOrMiss();
        drawValueBar(y, missed ? String("X") : String(value), counts[value], highest, String(counts[value]),
                     missed ? COLOR_MUTED : settingsMode->getArrowColor(value));
    }
}

void ScoreStats::drawEnds() const
{
    const unsigned int endSize = settingsMode->getEndSize();
    const unsigned int endCount = (count + endSize - 1) / endSize;
    const unsigned int first = endCount > 7 ? endCount - 7 : 0;
    unsigned int best = 0;
    for (unsigned int end = 0; end < count / endSize; end++)
    {
        best = max(best, endTotal(end));
    }
    for (unsigned int end = first; end < endCount; end++)
    {
        const unsigned int total = endTotal(end);
        const bool inProgress = (end + 1) * endSize > count;
        const uint16_t color = inProgress ? COLOR_MUTED : total == best ? COLOR_GREEN : COLOR_ACCENT;
        drawValueBar(44 + (end - first) * 27, String(end + 1), total, endSize * settingsMode->getMaxScore(), String(total), color);
    }
}
