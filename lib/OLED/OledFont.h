#pragma once

#include <Arduino.h>
#include <DIYables_OLED_SSD1309.h>

namespace OledFont {

// fallback callback：查不到字時被呼叫
using MissingGlyphCallback =
    void (*)(DIYables_OLED_SSD1309&, int, int, unsigned long);

// 註冊 fallback（傳 nullptr = 關閉，恢復空白）
void setMissingGlyphCallback(MissingGlyphCallback callback);

void drawText(
    DIYables_OLED_SSD1309& display,
    const char* text,
    int x,
    int y,
    unsigned long now
);

void drawText(
    DIYables_OLED_SSD1309& display,
    const String& text,
    int x,
    int y,
    unsigned long now
);

int measureText(const char* text);

}