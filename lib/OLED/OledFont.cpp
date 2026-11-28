#include "OledFont.h"

#include <efontEnableTw.h>
#include <efont.h>
namespace OledFont {

namespace {

constexpr int FONT_HEIGHT = 16;
constexpr int ASCII_WIDTH = 8;
constexpr int CJK_WIDTH = 16;

MissingGlyphCallback missingGlyphCallback = nullptr;

bool isContinuation(uint8_t b) {
    return (b & 0xC0) == 0x80;
}

bool isGlyphEmpty(const uint8_t* bitmap) {
    for (uint8_t i = 0; i < 32; ++i) {
        if (bitmap[i] != 0) {
            return false;
        }
    }
    return true;
}

uint16_t readUtf8CodePoint(const char*& text) {
    const uint8_t first = static_cast<uint8_t>(*text++);

    if (first < 0x80) {
        return first;
    }

    if ((first & 0xE0) == 0xC0) {
        const uint8_t second = static_cast<uint8_t>(*text);
        if (second == '\0' || !isContinuation(second)) {
            return '?';
        }
        ++text;
        return ((first & 0x1F) << 6) | (second & 0x3F);
    }

    if ((first & 0xF0) == 0xE0) {
        const uint8_t second = static_cast<uint8_t>(*text);
        if (second == '\0' || !isContinuation(second)) return '?';
        ++text;

        const uint8_t third = static_cast<uint8_t>(*text);
        if (third == '\0' || !isContinuation(third)) return '?';
        ++text;

        return ((first & 0x0F) << 12) |
               ((second & 0x3F) << 6) |
               (third & 0x3F);
    }

    if ((first & 0xF8) == 0xF0) {
        for (int i = 0; i < 3; ++i) {
            if (*text == '\0') return '?';
            ++text;
        }
        return '?';
    }

    return '?';
}

int codePointWidth(uint16_t unicode) {
    return (unicode < 0x0100) ? ASCII_WIDTH : CJK_WIDTH;
}

void drawCodePoint(
    DIYables_OLED_SSD1309& display,
    uint16_t unicode,
    int x,
    int y,
    unsigned long now
) {
    uint8_t bitmap[32] = {};
    getefontData(bitmap, unicode);

    if (isGlyphEmpty(bitmap)) {
        if (missingGlyphCallback != nullptr) {
            missingGlyphCallback(display, x, y, now);
        }
        return;
    }

    const int charWidth = codePointWidth(unicode);

    for (uint8_t row = 0; row < FONT_HEIGHT; ++row) {
        const uint16_t rowBits =
            (static_cast<uint16_t>(bitmap[row * 2]) << 8) |
            bitmap[row * 2 + 1];

        for (int col = 0; col < charWidth; ++col) {
            if (rowBits & (0x8000u >> col)) {
                display.drawPixel(
                    x + col,
                    y + row,
                    SSD1309_WHITE
                );
            }
        }
    }
}

}  // namespace

void setMissingGlyphCallback(MissingGlyphCallback callback) {
    missingGlyphCallback = callback;
}

void drawText(
    DIYables_OLED_SSD1309& display,
    const char* text,
    int x,
    int y,
    unsigned long now
) {
    const int startX = x;

    while (*text != '\0') {
        if (*text == '\n') {
            x = startX;
            y += FONT_HEIGHT + 5;
            ++text;
            continue;
        }

        const uint16_t unicode = readUtf8CodePoint(text);
        const int charWidth = codePointWidth(unicode);

        if (x + charWidth > display.width()) {
            x = startX;
            y += FONT_HEIGHT + 5;
        }

        if (y + FONT_HEIGHT > display.height()) {
            break;
        }

        drawCodePoint(display, unicode, x, y, now);
        x += charWidth;
    }
}

void drawText(
    DIYables_OLED_SSD1309& display,
    const String& text,
    int x,
    int y,
    unsigned long now
) {
    drawText(display, text.c_str(), x, y, now);
}

int measureText(const char* text) {
    int width = 0;

    while (*text != '\0') {
        if (*text == '\n') {
            break;
        }

        const uint16_t unicode = readUtf8CodePoint(text);
        width += codePointWidth(unicode);
    }

    return width;
}

}  // namespace OledFont