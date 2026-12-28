#pragma once

#include <M5StickCPlus2.h>
#include <Preferences.h>

class SettingsMode;

class ScoreStats
{
public:
    enum Page
    {
        SUMMARY = 0,
        SPREAD,
        ENDS
    };

    void setSettingsMode(const SettingsMode *settings) { settingsMode = settings; }
    void load(unsigned int arrowCount);
    void add(unsigned int value);
    void clear();
    int removeLast();
    String exportText() const;
    bool isComplete() const { return complete; }
    void draw(Page page) const;
    static const char *pageName(Page page);

private:
    static const unsigned int MAX_ARROWS = 720;
    static const unsigned int MAX_EXPORT_LENGTH = 321;

    void save() const;
    String exportEnds(bool arrowValues, bool totals) const;
    unsigned int endTotal(unsigned int end) const;
    void drawRow(int row, const char *label, const String &value) const;
    void drawValueBar(int y, const String &label, unsigned int value, unsigned int max, const String &text, uint16_t color) const;
    void drawSummary() const;
    void drawSpread() const;
    void drawEnds() const;

    uint8_t arrows[MAX_ARROWS] = {};
    unsigned int count = 0;
    bool complete = true;
    const SettingsMode *settingsMode = nullptr;
};
