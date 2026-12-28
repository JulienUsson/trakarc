#pragma once

#include <M5StickCPlus2.h>
#include <Preferences.h>

class SettingsMode;

class ScoreHistory
{
public:
    void setSettingsMode(const SettingsMode *settings) { settingsMode = settings; }
    void load();
    void add(unsigned int score, unsigned int arrows);
    void clear();
    void draw() const;

private:
    struct Session
    {
        uint16_t number;
        uint16_t score;
        uint16_t arrows;
        uint16_t target;
    };

    static const unsigned int MAX_SESSIONS = 30;
    static const unsigned int TARGETS = 8;
    static const unsigned int RECORD_MIN_ARROWS = 30;

    static bool isBetter(const Session &a, const Session &b);
    String average(const Session &session) const;
    void save() const;

    Session sessions[MAX_SESSIONS] = {};
    Session records[TARGETS] = {};
    unsigned int count = 0;
    const SettingsMode *settingsMode = nullptr;
};
