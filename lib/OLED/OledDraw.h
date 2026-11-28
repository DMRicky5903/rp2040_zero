#pragma once

#include <Arduino.h>
#include <DIYables_OLED_SSD1309.h>

#include "OledConfig.h"

namespace OledDraw {

void drawEye(
    DIYables_OLED_SSD1309& display,
    int centerX, int centerY,
    int width, int height, int radius,
    int openPercent,
    int8_t offsetX, int8_t offsetY
);

void drawBootEyes(
    DIYables_OLED_SSD1309& display,
    int openPercent,
    int eyeWidth, int eyeHeight, int eyeRadius,
    int8_t offsetX, int8_t offsetY
);

void drawEffect(
    DIYables_OLED_SSD1309& display,
    uint8_t effect,
    bool effectOnLeft,
    unsigned long now
);

void drawMissingGlyphEye(
    DIYables_OLED_SSD1309& display,
    int x,
    int y,
    unsigned long now
);

void drawStandbyMessage(
    DIYables_OLED_SSD1309& display,
    const char* message
);

void drawModeLogo(
    DIYables_OLED_SSD1309& display,
    uint8_t mode
);

void drawCatPawLogo(
    DIYables_OLED_SSD1309& display,
    int progressPercent
);

void drawStandby(
    DIYables_OLED_SSD1309& display,
    const char* timeHHMM,
    const char* timeDayMonth,
    const char* timeWeekday,
    float temperatureC,
    float humidityPercent,
    float pressureHpa,
    float lux
);

}