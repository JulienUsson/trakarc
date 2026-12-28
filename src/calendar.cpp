#include "calendar.h"
#include <time.h>

static const int FIRST_YEAR = 2000;
static const int MIN_YEAR = 2026;

void setClock(const char *httpDate)
{
    tm date = {};
    if (strptime(httpDate, "%a, %d %b %Y %H:%M:%S", &date))
    {
        M5.Rtc.setDateTime(&date);
    }
}

uint16_t today()
{
    m5::rtc_date_t date;
    if (M5.Rtc.getVoltLow() || !M5.Rtc.getDate(&date) || date.year < MIN_YEAR)
    {
        return 0;
    }
    return (date.year - FIRST_YEAR) << 9 | date.month << 5 | date.date;
}

String formatDay(uint16_t day)
{
    char text[6];
    snprintf(text, sizeof(text), "%02u/%02u", day & 31u, day >> 5 & 15u);
    return text;
}
