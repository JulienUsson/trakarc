#pragma once

#include "mode.h"

class SettingsMode;

class HistoryMode : public Mode
{
public:
    void setSettingsMode(const SettingsMode *settings) { settingsMode = settings; }
    void addCount(unsigned int arrows, uint16_t day);
    void addScore(unsigned int score, unsigned int arrows, uint16_t day);
    void load() override;
    void save() override;
    void draw() override;
    bool onPrimaryPress() override;
    bool onSecondaryPress() override;
    bool onSecondaryLongPress() override;
    void onEnter() override;
    const char *name() const override { return "Historique"; }

private:
    struct Session
    {
        uint16_t number;
        uint16_t score;
        uint16_t arrows;
        uint16_t day;
        uint8_t target;
        uint8_t distance;
    };

    struct Count
    {
        uint16_t number;
        uint16_t arrows;
        uint16_t day;
    };

    static const unsigned int MAX_ENTRIES = 30;
    static const unsigned int MAX_RECORDS = 24;
    static const unsigned int RECORD_MIN_ARROWS = 30;
    static const unsigned int ROWS = 6;
    static const int COUNTS_PAGE = -1;

    static bool isBetter(const Session &a, const Session &b);
    static String average(const Session &session);
    static int rowY(unsigned int row) { return 90 + row * 22; }
    static int pageOf(const Session &session) { return session.target << 8 | session.distance; }
    static String entryLabel(uint16_t number, uint16_t day);
    void loadUndated(Preferences &prefs);
    unsigned int entryCount(int wantedPage) const;
    int nextPage() const;
    const Session *findRecord(int wantedPage) const;
    void drawSummary(const char *label, const String &value) const;
    void drawCounts() const;
    void drawSessions() const;
    void clearPage();

    Session sessions[MAX_ENTRIES] = {};
    Session records[MAX_RECORDS] = {};
    Count counts[MAX_ENTRIES] = {};
    unsigned int sessionCount = 0;
    unsigned int recordCount = 0;
    unsigned int countCount = 0;
    unsigned int totalArrows = 0;
    int page = COUNTS_PAGE;
    unsigned int firstRow = 0;
    bool confirmClear = false;
    const SettingsMode *settingsMode = nullptr;
};
