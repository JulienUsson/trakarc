#pragma once

#include <M5StickCPlus2.h>

const int SCREEN_WIDTH = 135;
const int SCREEN_HEIGHT = 240;
const int CENTER_X = SCREEN_WIDTH / 2;

const uint16_t COLOR_BACKGROUND = lgfx::color565(10, 14, 20);
const uint16_t COLOR_SURFACE = lgfx::color565(36, 44, 56);
const uint16_t COLOR_TEXT = lgfx::color565(245, 247, 250);
const uint16_t COLOR_MUTED = lgfx::color565(145, 156, 172);
const uint16_t COLOR_ACCENT = lgfx::color565(255, 200, 40);
const uint16_t COLOR_RED = lgfx::color565(232, 60, 60);
const uint16_t COLOR_BLUE = lgfx::color565(45, 140, 240);
const uint16_t COLOR_GREEN = lgfx::color565(60, 200, 110);
const uint16_t COLOR_ORANGE = lgfx::color565(255, 145, 40);
const uint16_t COLOR_DARK_RING = lgfx::color565(82, 92, 108);

enum class Font
{
    Small,
    Title,
    Huge
};

class Frame
{
public:
    explicit Frame(uint16_t background = COLOR_BACKGROUND);
    ~Frame();
};

void setupUi();
String formatAverage(unsigned int total, unsigned int count);
String formatPercent(unsigned int value, unsigned int total);
LovyanGFX &gfx();
void drawText(const String &text, int x, int y, Font font, uint16_t color, textdatum_t datum, int maxWidth = SCREEN_WIDTH - 12);
void drawCentered(const String &text, int y, Font font, uint16_t color);
void drawTarget(int x, int y, int radius);
void drawArrowDisc(const String &text, int y, int radius, uint16_t color);
void drawBar(int y, unsigned int value, unsigned int total, uint16_t color);
void drawEnd(int y, unsigned int end, unsigned int shot, unsigned int endSize, unsigned int ends, bool shooting);
void drawStat(int x, const char *label, const String &value);
void drawHeader(const char *name);
void drawBattery(int level, bool charging);
void drawPages(int current, int count);
void drawProfile(unsigned int profile);
void drawStatus(const char *title, const char *detail, uint16_t color = COLOR_TEXT);
