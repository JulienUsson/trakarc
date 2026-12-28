#include "ui.h"

void drawCentered(const String &text, int y, const lgfx::IFont *font, float maxSize, uint16_t color)
{
    M5.Lcd.setFont(font);
    M5.Lcd.setTextSize(1);
    const float fit = (float)(SCREEN_WIDTH - 8) / M5.Lcd.textWidth(text.c_str());
    M5.Lcd.setTextSize(min(maxSize, fit));
    M5.Lcd.setTextColor(color);
    M5.Lcd.setTextDatum(middle_center);
    M5.Lcd.drawString(text.c_str(), SCREEN_WIDTH / 2, y);
    M5.Lcd.setTextDatum(top_left);
}

void drawMessage(const char *text, uint16_t color)
{
    M5.Lcd.fillScreen(BLACK);
    drawCentered(text, SCREEN_HEIGHT / 2, &fonts::FreeSansBold12pt7b, 1, color);
}

void drawHeader(const char *name, const char *key)
{
    M5.Lcd.setFont(&fonts::Font2);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(SILVER);
    M5.Lcd.setTextDatum(top_left);
    M5.Lcd.drawString(name, 5, 5);
    M5.Lcd.setTextDatum(top_right);
    M5.Lcd.drawString(key, SCREEN_WIDTH - 5, 5);
    M5.Lcd.setTextDatum(top_left);
}

void drawBattery(int level, bool charging)
{
    uint16_t color = SILVER;
    if (charging)
        color = GREEN;
    else if (level < 10)
        color = RED;
    else if (level < 20)
        color = ORANGE;
    M5.Lcd.setFont(&fonts::Font2);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(color);
    M5.Lcd.setTextDatum(bottom_right);
    M5.Lcd.drawString((String(level) + "%").c_str(), SCREEN_WIDTH - 5, SCREEN_HEIGHT - 4);
    M5.Lcd.setTextDatum(top_left);
}
