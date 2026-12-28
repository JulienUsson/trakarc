#include "history_mode.h"
#include "settings_mode.h"
#include "ui.h"

template <typename T>
static void append(T *entries, unsigned int &count, unsigned int capacity, const T &entry)
{
    if (count == capacity)
    {
        for (unsigned int i = 1; i < count; i++)
        {
            entries[i - 1] = entries[i];
        }
        count--;
    }
    entries[count++] = entry;
}

template <typename T>
static void saveEntries(Preferences &prefs, const char *key, const T *entries, unsigned int count)
{
    if (count == 0)
    {
        prefs.remove(key);
        return;
    }
    prefs.putBytes(key, entries, count * sizeof(T));
}

template <typename T, size_t N>
static unsigned int loadEntries(Preferences &prefs, const char *key, T (&entries)[N])
{
    return prefs.isKey(key) ? prefs.getBytes(key, entries, sizeof(entries)) / sizeof(T) : 0;
}

void HistoryMode::load()
{
    Preferences prefs;
    prefs.begin("history", true);
    sessionCount = loadEntries(prefs, "sessions", sessions);
    countCount = loadEntries(prefs, "counts", counts);
    loadEntries(prefs, "records", records);
    totalArrows = prefs.getUInt("total", 0);
    prefs.end();
}

void HistoryMode::save()
{
    Preferences prefs;
    prefs.begin("history", false);
    saveEntries(prefs, "sessions", sessions, sessionCount);
    saveEntries(prefs, "counts", counts, countCount);
    saveEntries(prefs, "records", records, TARGETS);
    prefs.putUInt("total", totalArrows);
    prefs.end();
}

bool HistoryMode::isBetter(const Session &a, const Session &b)
{
    return b.arrows == 0 || (uint32_t)a.score * b.arrows > (uint32_t)b.score * a.arrows;
}

String HistoryMode::average(const Session &session)
{
    return session.target == SettingsMode::TARGET_HIT_OR_MISS ? formatPercent(session.score, session.arrows)
                                                              : formatAverage(session.score, session.arrows);
}

void HistoryMode::addCount(unsigned int arrows)
{
    if (arrows < settingsMode->getEndSize())
    {
        return;
    }
    const uint16_t number = countCount == 0 ? 1 : counts[countCount - 1].number + 1;
    append(counts, countCount, MAX_ENTRIES, Count{number, (uint16_t)arrows});
    totalArrows += arrows;
    save();
}

void HistoryMode::addScore(unsigned int score, unsigned int arrows)
{
    if (arrows < settingsMode->getEndSize())
    {
        return;
    }
    const uint16_t target = settingsMode->getTargetType();
    uint16_t number = records[target].number;
    for (unsigned int i = 0; i < sessionCount; i++)
    {
        if (sessions[i].target == target && sessions[i].number > number)
        {
            number = sessions[i].number;
        }
    }
    const Session session = {(uint16_t)(number + 1), (uint16_t)score, (uint16_t)arrows, target};
    append(sessions, sessionCount, MAX_ENTRIES, session);
    if (arrows >= RECORD_MIN_ARROWS && isBetter(session, records[target]))
    {
        records[target] = session;
    }
    save();
}

unsigned int HistoryMode::entryCount(int target) const
{
    if (target == COUNTS_PAGE)
    {
        return countCount;
    }
    unsigned int count = 0;
    for (unsigned int i = 0; i < sessionCount; i++)
    {
        count += sessions[i].target == target;
    }
    return count;
}

void HistoryMode::clearPage()
{
    if (page == COUNTS_PAGE)
    {
        countCount = 0;
        totalArrows = 0;
    }
    else
    {
        unsigned int kept = 0;
        for (unsigned int i = 0; i < sessionCount; i++)
        {
            if (sessions[i].target != page)
            {
                sessions[kept++] = sessions[i];
            }
        }
        sessionCount = kept;
        records[page] = {};
    }
    save();
}

void HistoryMode::drawSummary(const char *label, const String &value) const
{
    drawText(label, 12, 67, Font::Small, COLOR_GREEN, middle_left);
    drawText(value, SCREEN_WIDTH - 12, 67, Font::Small, COLOR_GREEN, middle_right);
}

void HistoryMode::drawCounts() const
{
    drawSummary("Total", String(totalArrows));
    for (unsigned int row = 0; row < ROWS && firstRow + row < countCount; row++)
    {
        const Count &count = counts[countCount - 1 - firstRow - row];
        drawText(String("#") + count.number, 12, rowY(row), Font::Small, COLOR_MUTED, middle_left);
        drawText(String(count.arrows), SCREEN_WIDTH - 12, rowY(row), Font::Small, COLOR_TEXT, middle_right);
    }
}

void HistoryMode::drawSessions() const
{
    const Session &record = records[page];
    drawSummary("Record", record.arrows ? average(record) : String("-"));
    unsigned int index = 0;
    for (unsigned int i = sessionCount; i > 0; i--)
    {
        const Session &session = sessions[i - 1];
        if (session.target != page || index++ < firstRow)
        {
            continue;
        }
        const unsigned int row = index - 1 - firstRow;
        if (row == ROWS)
        {
            break;
        }
        const uint16_t color = record.arrows && session.number == record.number ? COLOR_GREEN : COLOR_TEXT;
        drawText(String("#") + session.number, 12, rowY(row), Font::Small, COLOR_MUTED, middle_left, 36);
        drawText(String(session.score), 78, rowY(row), Font::Small, color, middle_right, 34);
        drawText(average(session), SCREEN_WIDTH - 12, rowY(row), Font::Small, color, middle_right, 36);
    }
}

void HistoryMode::draw()
{
    const char *label =
        page == COUNTS_PAGE ? "Comptages" : SettingsMode::getTargetTypeLabel((SettingsMode::TargetType)page);
    if (confirmClear)
    {
        drawCentered(label, 64, Font::Small, COLOR_MUTED);
        drawCentered("Effacer ?", 92, Font::Title, COLOR_RED);
        drawCentered("Côté : effacer", 136, Font::Small, COLOR_TEXT);
        drawCentered("Milieu : annuler", 160, Font::Small, COLOR_TEXT);
        return;
    }

    const unsigned int entries = entryCount(page);
    gfx().fillSmoothRoundRect(5, 28, SCREEN_WIDTH - 10, 26, 7, COLOR_SURFACE);
    drawText(label, 12, 41, Font::Small, COLOR_TEXT, middle_left);
    if (entries > ROWS)
    {
        drawText(String(firstRow / ROWS + 1) + "/" + String((entries + ROWS - 1) / ROWS), SCREEN_WIDTH - 12, 41,
                 Font::Small, COLOR_MUTED, middle_right);
    }
    if (page == COUNTS_PAGE)
    {
        drawCounts();
    }
    else
    {
        drawSessions();
    }
    if (entries == 0)
    {
        drawCentered(page == COUNTS_PAGE ? "Aucun comptage" : "Aucune séance", 134, Font::Small, COLOR_MUTED);
    }
}

bool HistoryMode::onPrimaryPress()
{
    if (confirmClear)
    {
        confirmClear = false;
        return true;
    }
    firstRow = 0;
    do
    {
        page = page + 1 == SettingsMode::TARGET_TYPE_COUNT ? COUNTS_PAGE : page + 1;
    } while (page != COUNTS_PAGE && entryCount(page) == 0);
    return true;
}

bool HistoryMode::onSecondaryPress()
{
    if (confirmClear)
    {
        clearPage();
        onEnter();
        return true;
    }
    firstRow = firstRow + ROWS < entryCount(page) ? firstRow + ROWS : 0;
    return true;
}

bool HistoryMode::onSecondaryLongPress()
{
    if (confirmClear || entryCount(page) == 0)
    {
        return false;
    }
    confirmClear = true;
    return true;
}

void HistoryMode::onEnter()
{
    firstRow = 0;
    confirmClear = false;
}
