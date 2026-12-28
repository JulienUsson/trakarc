#include "history_mode.h"
#include "calendar.h"
#include "profile.h"
#include "settings_mode.h"
#include "ui.h"
#include <algorithm>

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
    prefs.begin(profileStorage("history").c_str(), true);
    sessionCount = loadEntries(prefs, "scores", sessions);
    countCount = loadEntries(prefs, "tallies", counts);
    recordCount = loadEntries(prefs, "bests", records);
    loadUndated(prefs);
    page = COUNTS_PAGE;
    totalArrows = prefs.getUInt("total", 0);
    prefs.end();
}

void HistoryMode::loadUndated(Preferences &prefs)
{
    uint16_t scores[MAX_ENTRIES][4];
    uint16_t bests[8][4];
    uint16_t tallies[MAX_ENTRIES][2];
    const auto convert = [](const uint16_t *old) {
        return Session{old[0], old[1], old[2], 0, (uint8_t)old[3], 0};
    };
    const unsigned int oldSessions = loadEntries(prefs, "sessions", scores);
    for (unsigned int i = 0; i < oldSessions; i++)
    {
        sessions[sessionCount++] = convert(scores[i]);
    }
    const unsigned int oldRecords = loadEntries(prefs, "records", bests);
    for (unsigned int i = 0; i < oldRecords; i++)
    {
        if (bests[i][2] > 0)
        {
            records[recordCount++] = convert(bests[i]);
        }
    }
    const unsigned int oldCounts = loadEntries(prefs, "counts", tallies);
    for (unsigned int i = 0; i < oldCounts; i++)
    {
        counts[countCount++] = Count{tallies[i][0], tallies[i][1], 0};
    }
}

void HistoryMode::save()
{
    Preferences prefs;
    prefs.begin(profileStorage("history").c_str(), false);
    saveEntries(prefs, "scores", sessions, sessionCount);
    saveEntries(prefs, "tallies", counts, countCount);
    saveEntries(prefs, "bests", records, recordCount);
    for (const char *key : {"sessions", "counts", "records"})
    {
        if (prefs.isKey(key))
        {
            prefs.remove(key);
        }
    }
    prefs.putUInt("total", totalArrows);
    prefs.end();
}

bool HistoryMode::isBetter(const Session &a, const Session &b)
{
    return (uint32_t)a.score * b.arrows > (uint32_t)b.score * a.arrows;
}

String HistoryMode::average(const Session &session)
{
    return session.target == SettingsMode::TARGET_HIT_OR_MISS ? formatPercent(session.score, session.arrows)
                                                              : formatAverage(session.score, session.arrows);
}

void HistoryMode::addCount(unsigned int arrows, uint16_t day)
{
    if (arrows < settingsMode->getEndSize())
    {
        return;
    }
    const uint16_t number = countCount == 0 ? 1 : counts[countCount - 1].number + 1;
    append(counts, countCount, MAX_ENTRIES, Count{number, (uint16_t)arrows, day});
    totalArrows += arrows;
    save();
}

void HistoryMode::addScore(unsigned int score, unsigned int arrows, uint16_t day)
{
    if (arrows < settingsMode->getEndSize())
    {
        return;
    }
    Session session = {0, (uint16_t)score, (uint16_t)arrows, day, (uint8_t)settingsMode->getTargetType(),
                       (uint8_t)settingsMode->getDistance()};
    Session *record = const_cast<Session *>(findRecord(pageOf(session)));
    uint16_t number = record ? record->number : 0;
    for (unsigned int i = 0; i < sessionCount; i++)
    {
        if (pageOf(sessions[i]) == pageOf(session) && sessions[i].number > number)
        {
            number = sessions[i].number;
        }
    }
    session.number = number + 1;
    append(sessions, sessionCount, MAX_ENTRIES, session);
    if (arrows >= RECORD_MIN_ARROWS)
    {
        if (!record)
        {
            append(records, recordCount, MAX_RECORDS, session);
        }
        else if (isBetter(session, *record))
        {
            *record = session;
        }
    }
    save();
}

const HistoryMode::Session *HistoryMode::findRecord(int wantedPage) const
{
    for (unsigned int i = 0; i < recordCount; i++)
    {
        if (pageOf(records[i]) == wantedPage)
        {
            return &records[i];
        }
    }
    return nullptr;
}

int HistoryMode::nextPage() const
{
    int next = COUNTS_PAGE;
    for (unsigned int i = 0; i < sessionCount; i++)
    {
        const int candidate = pageOf(sessions[i]);
        if (candidate > page && (next == COUNTS_PAGE || candidate < next))
        {
            next = candidate;
        }
    }
    return next;
}

String HistoryMode::entryLabel(uint16_t number, uint16_t day)
{
    return day ? formatDay(day) : String("#") + number;
}

unsigned int HistoryMode::entryCount(int wantedPage) const
{
    if (wantedPage == COUNTS_PAGE)
    {
        return countCount;
    }
    unsigned int count = 0;
    for (unsigned int i = 0; i < sessionCount; i++)
    {
        count += pageOf(sessions[i]) == wantedPage;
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
        const auto onPage = [this](const Session &session) { return pageOf(session) == page; };
        sessionCount = std::remove_if(sessions, sessions + sessionCount, onPage) - sessions;
        recordCount = std::remove_if(records, records + recordCount, onPage) - records;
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
        drawText(entryLabel(count.number, count.day), 12, rowY(row), Font::Small, COLOR_MUTED, middle_left);
        drawText(String(count.arrows), SCREEN_WIDTH - 12, rowY(row), Font::Small, COLOR_TEXT, middle_right);
    }
}

void HistoryMode::drawSessions() const
{
    const Session *record = findRecord(page);
    const unsigned int distance = page & 255;
    const String label = distance ? String("Record ") + distance + " m" : String("Record");
    drawSummary(label.c_str(), record ? average(*record) : String("-"));
    unsigned int index = 0;
    for (unsigned int i = sessionCount; i > 0; i--)
    {
        const Session &session = sessions[i - 1];
        if (pageOf(session) != page || index++ < firstRow)
        {
            continue;
        }
        const unsigned int row = index - 1 - firstRow;
        if (row == ROWS)
        {
            break;
        }
        const uint16_t color = record && session.number == record->number ? COLOR_GREEN : COLOR_TEXT;
        drawText(entryLabel(session.number, session.day), 12, rowY(row), Font::Small, COLOR_MUTED, middle_left, 40);
        drawText(String(session.score), 83, rowY(row), Font::Small, color, middle_right, 34);
        drawText(average(session), SCREEN_WIDTH - 12, rowY(row), Font::Small, color, middle_right, 36);
    }
}

void HistoryMode::draw()
{
    const char *label =
        page == COUNTS_PAGE ? "Comptages" : SettingsMode::getTargetTypeLabel((SettingsMode::TargetType)(page >> 8));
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
    page = nextPage();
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
