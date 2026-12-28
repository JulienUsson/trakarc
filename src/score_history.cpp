#include "score_history.h"
#include "settings_mode.h"
#include "ui.h"

void ScoreHistory::load()
{
    Preferences prefs;
    prefs.begin("history", true);
    if (prefs.getBytesLength("sessions") > 0)
    {
        count = prefs.getBytes("sessions", sessions, sizeof(sessions)) / sizeof(Session);
    }
    if (prefs.getBytesLength("records") > 0)
    {
        prefs.getBytes("records", records, sizeof(records));
    }
    prefs.end();
}

void ScoreHistory::save() const
{
    Preferences prefs;
    prefs.begin("history", false);
    prefs.putBytes("sessions", sessions, count * sizeof(Session));
    prefs.putBytes("records", records, sizeof(records));
    prefs.end();
}

bool ScoreHistory::isBetter(const Session &a, const Session &b)
{
    return b.arrows == 0 || (uint32_t)a.score * b.arrows > (uint32_t)b.score * a.arrows;
}

void ScoreHistory::add(unsigned int score, unsigned int arrows)
{
    if (count == MAX_SESSIONS)
    {
        for (unsigned int i = 1; i < count; i++)
        {
            sessions[i - 1] = sessions[i];
        }
        count--;
    }
    const uint16_t number = count == 0 ? 1 : sessions[count - 1].number + 1;
    const Session session = {number, (uint16_t)score, (uint16_t)arrows, (uint16_t)settingsMode->getTargetType()};
    sessions[count++] = session;
    if (arrows >= RECORD_MIN_ARROWS && isBetter(session, records[session.target]))
    {
        records[session.target] = session;
    }
    save();
}

void ScoreHistory::clear()
{
    count = 0;
    for (Session &record : records)
    {
        record = {};
    }

    Preferences prefs;
    prefs.begin("history", false);
    prefs.clear();
    prefs.end();
}

String ScoreHistory::average(const Session &session) const
{
    return settingsMode->isHitOrMiss() ? formatPercent(session.score, session.arrows)
                                       : formatAverage(session.score, session.arrows);
}

void ScoreHistory::draw() const
{
    const Session &record = records[settingsMode->getTargetType()];
    gfx().fillSmoothRoundRect(5, 28, SCREEN_WIDTH - 10, 30, 8, COLOR_SURFACE);
    drawText("Record", 12, 43, Font::Small, COLOR_GREEN, middle_left);
    drawText(record.arrows ? average(record) : String("-"), SCREEN_WIDTH - 12, 43, Font::Small, COLOR_GREEN, middle_right);

    int y = 76;
    for (unsigned int i = count; i > 0 && y <= 216; i--)
    {
        const Session &session = sessions[i - 1];
        if (session.target != settingsMode->getTargetType())
        {
            continue;
        }
        const uint16_t color = record.arrows && session.number == record.number ? COLOR_GREEN : COLOR_TEXT;
        drawText(String("#") + session.number, 12, y, Font::Small, COLOR_MUTED, middle_left, 36);
        drawText(String(session.score), 78, y, Font::Small, color, middle_right, 34);
        drawText(average(session), SCREEN_WIDTH - 12, y, Font::Small, color, middle_right, 36);
        y += 23;
    }
    if (y == 76)
    {
        drawCentered("Aucune séance", 130, Font::Small, COLOR_MUTED);
    }
}
