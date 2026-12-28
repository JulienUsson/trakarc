#include "ui.h"
#include "font_data.h"

static M5Canvas canvas;
static bool drawingFrame = false;

static lgfx::PointerWrapper fontData[] = {
    {FONT_SMALL_DATA, sizeof(FONT_SMALL_DATA)},
    {FONT_TITLE_DATA, sizeof(FONT_TITLE_DATA)},
    {FONT_HUGE_DATA, sizeof(FONT_HUGE_DATA)},
};
static lgfx::VLWfont loadedFonts[3];

void setupUi()
{
    for (int i = 0; i < 3; i++)
    {
        loadedFonts[i].loadFont(&fontData[i]);
    }
}

String formatAverage(unsigned int total, unsigned int count)
{
    const unsigned int tenths = (total * 10 + count / 2) / count;
    return String(tenths / 10) + "," + String(tenths % 10);
}

String formatPercent(unsigned int value, unsigned int total)
{
    return String((value * 100 + total / 2) / total) + " %";
}

LovyanGFX &gfx()
{
    if (drawingFrame)
    {
        return canvas;
    }
    return M5.Lcd;
}

Frame::Frame(uint16_t background)
{
    canvas.setColorDepth(16);
    drawingFrame = canvas.createSprite(SCREEN_WIDTH, SCREEN_HEIGHT);
    if (!drawingFrame)
    {
        canvas.setColorDepth(8);
        drawingFrame = canvas.createSprite(SCREEN_WIDTH, SCREEN_HEIGHT);
    }
    gfx().fillScreen(background);
}

Frame::~Frame()
{
    if (drawingFrame)
    {
        canvas.pushSprite(&M5.Lcd, 0, 0);
        canvas.deleteSprite();
        drawingFrame = false;
    }
}

void drawText(const String &text, int x, int y, Font font, uint16_t color, textdatum_t datum, int maxWidth)
{
    LovyanGFX &g = gfx();
    g.setFont(&loadedFonts[(int)font]);
    g.setTextSize(1);
    const int width = g.textWidth(text.c_str());
    if (width > maxWidth)
    {
        g.setTextSize((float)maxWidth / width);
    }
    g.setTextColor(color);
    g.setTextDatum(datum);
    g.drawString(text.c_str(), x, y);
}

void drawCentered(const String &text, int y, Font font, uint16_t color)
{
    drawText(text, CENTER_X, y, font, color, middle_center);
}

void drawTarget(int x, int y, int radius)
{
    const uint16_t colors[] = {COLOR_TEXT, COLOR_DARK_RING, COLOR_BLUE, COLOR_RED, COLOR_ACCENT};
    for (int i = 0; i < 5; i++)
    {
        gfx().fillSmoothCircle(x, y, radius * (5 - i) / 5, colors[i]);
    }
}

void drawArrowDisc(const String &text, int y, int radius, uint16_t color)
{
    const bool light = color == COLOR_ACCENT || color == COLOR_TEXT;
    gfx().fillSmoothCircle(CENTER_X, y, radius, COLOR_SURFACE);
    gfx().fillSmoothCircle(CENTER_X, y, radius - 5, color);
    drawText(text, CENTER_X, y, Font::Huge, light ? COLOR_BACKGROUND : COLOR_TEXT, middle_center, radius * 3 / 2);
}

void drawBar(int y, unsigned int value, unsigned int total, uint16_t color)
{
    const int width = SCREEN_WIDTH - 24;
    gfx().fillSmoothRoundRect(12, y, width, 8, 4, COLOR_SURFACE);
    if (total > 0 && value > 0)
    {
        gfx().fillSmoothRoundRect(12, y, max(8, (int)((uint64_t)width * value / total)), 8, 4, color);
    }
}

void drawEnd(int y, unsigned int end, unsigned int shot, unsigned int endSize, unsigned int ends, bool shooting)
{
    const String total = ends > 0 ? String("/") + ends : String("");
    drawCentered(String("Volée ") + (end + 1) + total, y, Font::Small, COLOR_ACCENT);
    const int spacing = min(18, 120 / (int)endSize);
    for (unsigned int i = 0; i < endSize; i++)
    {
        const int x = CENTER_X + (2 * (int)i - (int)endSize + 1) * spacing / 2;
        uint16_t color = i < shot ? COLOR_ACCENT : COLOR_SURFACE;
        if (shooting && i == shot)
        {
            color = COLOR_TEXT;
        }
        gfx().fillSmoothCircle(x, y + 18, min(6, spacing / 2 - 1), color);
    }
}

void drawStat(int x, const char *label, const String &value)
{
    gfx().fillSmoothRoundRect(x, 174, 57, 48, 8, COLOR_SURFACE);
    drawText(value, x + 28, 189, Font::Title, COLOR_TEXT, middle_center, 51);
    drawText(label, x + 28, 210, Font::Small, COLOR_MUTED, middle_center, 54);
}

void drawHeader(const char *name)
{
    drawText(name, 8, 14, Font::Small, COLOR_MUTED, middle_left, 88);
}

void drawBattery(int level, bool charging)
{
    uint16_t color = COLOR_MUTED;
    if (charging)
        color = COLOR_GREEN;
    else if (level < 10)
        color = COLOR_RED;
    else if (level < 20)
        color = COLOR_ORANGE;
    gfx().fillSmoothRoundRect(101, 8, 24, 12, 3, color);
    gfx().fillRect(103, 10, 20, 8, COLOR_BACKGROUND);
    gfx().fillRect(126, 11, 2, 6, color);
    gfx().fillRect(104, 11, 18 * constrain(level, 0, 100) / 100, 6, color);
}

void drawPages(int current, int count)
{
    for (int i = 0; i < count; i++)
    {
        const int x = CENTER_X + (2 * i - count + 1) * 6;
        gfx().fillSmoothCircle(x, 232, i == current ? 3 : 2, i == current ? COLOR_ACCENT : COLOR_DARK_RING);
    }
}

void drawProfile(unsigned int profile)
{
    if (profile > 0)
    {
        drawText(String("P") + (profile + 1), 8, 233, Font::Small, COLOR_ACCENT, middle_left);
    }
}

void drawStatus(const char *title, const char *detail, uint16_t color)
{
    Frame frame;
    drawTarget(CENTER_X, 72, 34);
    drawCentered(title, 136, Font::Title, color);
    drawCentered(detail, 164, Font::Small, COLOR_MUTED);
}
