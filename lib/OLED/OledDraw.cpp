#include "OledDraw.h"
#include "OledFont.h"

#include <stdlib.h>
#include <math.h>

// =====================================================
// Eye
// =====================================================

void OledDraw::drawEye(
    DIYables_OLED_SSD1309& display,
    int centerX,
    int centerY,
    int width,
    int height,
    int radius,
    int openPercent,
    int8_t offsetX,
    int8_t offsetY
) {
    if (openPercent <= 0) {
        display.fillRect(
            centerX - width / 2,
            centerY - 1,
            width,
            3,
            SSD1309_WHITE
        );

        return;
    }

    const int drawHeight =
        (height * openPercent) / 100;

    if (drawHeight <= 2) {
        display.fillRect(
            centerX - width / 2,
            centerY - 1,
            width,
            3,
            SSD1309_WHITE
        );

        return;
    }

    const int x = centerX - width / 2;
    const int y = centerY - drawHeight / 2;

    display.fillRoundRect(
        x,
        y,
        width,
        drawHeight,
        radius,
        SSD1309_WHITE
    );

    if (openPercent >= 60) {
        // 限制瞳孔在眼睛范围内，避免擦掉边缘
        const int maxOffsetY =
            (drawHeight / 2) - 4;

        int pupilY = centerY + offsetY;

        if (pupilY < y + 4) {
            pupilY = y + 4;
        }

        if (pupilY > y + drawHeight - 4) {
            pupilY = y + drawHeight - 4;
        }

        (void)maxOffsetY;

        display.fillCircle(
            centerX + offsetX,
            pupilY,
            3,
            SSD1309_BLACK
        );
    }
}

void OledDraw::drawBootEyes(
    DIYables_OLED_SSD1309& display,
    int openPercent,
    int eyeWidth,
    int eyeHeight,
    int eyeRadius,
    int8_t offsetX,
    int8_t offsetY
) {
    display.clearDisplay();

    const int centerX = display.width() / 2;
    const int centerY = 32;

    drawEye(
        display,
        centerX - 26,
        centerY,
        eyeWidth,
        eyeHeight,
        eyeRadius,
        openPercent,
        offsetX,
        offsetY
    );

    drawEye(
        display,
        centerX + 26,
        centerY,
        eyeWidth,
        eyeHeight,
        eyeRadius,
        openPercent,
        offsetX,
        offsetY
    );

    display.display();
}

// =====================================================
// Missing glyph fallback eye (16x16)
// =====================================================

namespace {

void drawFallbackEyeImpl(
    DIYables_OLED_SSD1309& display,
    int x,
    int y,
    unsigned long now
) {
    const int eyeX = x;
    const int eyeY = y;
    const int eyeW = 16;
    const int eyeH = 16;

    display.fillRoundRect(
        eyeX, eyeY, eyeW, eyeH, 6, SSD1309_WHITE
    );

    const int pupilPhase = (now / 400) % 4;

    int pupilX = x + 8;
    switch (pupilPhase) {
        case 0: pupilX = x + 5;  break;
        case 1: pupilX = x + 8;  break;
        case 2: pupilX = x + 11; break;
        case 3: pupilX = x + 8;  break;
    }

    display.fillCircle(
        pupilX, y + 8, 3, SSD1309_BLACK
    );

    if ((now % 3000) < 150) {
        display.fillRect(eyeX, y + 6, eyeW, 4, SSD1309_BLACK);
        display.fillRect(eyeX, y + 7, eyeW, 2, SSD1309_WHITE);
    }
}

}  // namespace

void OledDraw::drawMissingGlyphEye(
    DIYables_OLED_SSD1309& display,
    int x,
    int y,
    unsigned long now
) {
    drawFallbackEyeImpl(display, x, y, now);
}

// =====================================================
// Effects
// =====================================================

namespace {

void drawHeart(
    DIYables_OLED_SSD1309& display,
    int centerX,
    int centerY
) {
    display.fillCircle(
        centerX - 4,
        centerY - 2,
        4,
        SSD1309_WHITE
    );

    display.fillCircle(
        centerX + 4,
        centerY - 2,
        4,
        SSD1309_WHITE
    );

    display.fillTriangle(
        centerX - 8,
        centerY - 1,
        centerX + 8,
        centerY - 1,
        centerX,
        centerY + 7,
        SSD1309_WHITE
    );
}

void drawMusicNote(
    DIYables_OLED_SSD1309& display,
    int centerX,
    int centerY
) {
    display.fillCircle(
        centerX - 3,
        centerY + 4,
        3,
        SSD1309_WHITE
    );

    display.fillRect(
        centerX,
        centerY - 6,
        2,
        10,
        SSD1309_WHITE
    );

    display.fillTriangle(
        centerX + 2,
        centerY - 6,
        centerX + 7,
        centerY - 3,
        centerX + 2,
        centerY - 1,
        SSD1309_WHITE
    );
}

void drawLightBulb(
    DIYables_OLED_SSD1309& display,
    int centerX,
    int centerY
) {
    centerY += 5;

    display.drawCircle(
        centerX,
        centerY - 3,
        6,
        SSD1309_WHITE
    );

    display.drawLine(
        centerX - 4,
        centerY + 2,
        centerX - 3,
        centerY + 4,
        SSD1309_WHITE
    );

    display.drawLine(
        centerX + 4,
        centerY + 2,
        centerX + 3,
        centerY + 4,
        SSD1309_WHITE
    );

    display.drawLine(
        centerX - 3,
        centerY + 5,
        centerX + 3,
        centerY + 5,
        SSD1309_WHITE
    );

    display.drawLine(
        centerX - 3,
        centerY + 7,
        centerX + 3,
        centerY + 7,
        SSD1309_WHITE
    );

    display.drawLine(
        centerX - 2,
        centerY + 9,
        centerX + 2,
        centerY + 9,
        SSD1309_WHITE
    );

    display.drawLine(
        centerX - 2,
        centerY + 1,
        centerX - 1,
        centerY - 1,
        SSD1309_WHITE
    );

    display.drawLine(
        centerX - 1,
        centerY - 1,
        centerX + 1,
        centerY + 1,
        SSD1309_WHITE
    );

    display.drawLine(
        centerX + 1,
        centerY + 1,
        centerX + 2,
        centerY - 1,
        SSD1309_WHITE
    );
}

void drawExclamationMark(
    DIYables_OLED_SSD1309& display,
    int centerX,
    int centerY
) {
    display.fillRect(
        centerX,
        centerY - 6,
        3,
        10,
        SSD1309_WHITE
    );

    display.fillCircle(
        centerX + 1,
        centerY + 7,
        1,
        SSD1309_WHITE
    );
}

void drawSparkle(
    DIYables_OLED_SSD1309& display,
    int centerX,
    int centerY
) {
    const int8_t points[10][2] = {
        {  0, -7 },
        {  2, -2 },
        {  7, -2 },
        {  3,  1 },
        {  4,  6 },
        {  0,  3 },
        { -4,  6 },
        { -3,  1 },
        { -7, -2 },
        { -2, -2 }
    };

    for (uint8_t i = 0; i < 10; i++) {
        const uint8_t next = (i + 1) % 10;

        display.drawLine(
            centerX + points[i][0],
            centerY + points[i][1],
            centerX + points[next][0],
            centerY + points[next][1],
            SSD1309_WHITE
        );
    }
}

void drawZzz(
    DIYables_OLED_SSD1309& display,
    int centerX,
    int centerY
) {
    display.drawLine(
        centerX - 6,
        centerY - 4,
        centerX + 2,
        centerY - 4,
        SSD1309_WHITE
    );

    display.drawLine(
        centerX + 2,
        centerY - 4,
        centerX - 6,
        centerY + 2,
        SSD1309_WHITE
    );

    display.drawLine(
        centerX - 6,
        centerY + 2,
        centerX + 2,
        centerY + 2,
        SSD1309_WHITE
    );

    display.drawLine(
        centerX + 4,
        centerY + 1,
        centerX + 8,
        centerY + 1,
        SSD1309_WHITE
    );

    display.drawLine(
        centerX + 8,
        centerY + 1,
        centerX + 4,
        centerY + 5,
        SSD1309_WHITE
    );

    display.drawLine(
        centerX + 4,
        centerY + 5,
        centerX + 8,
        centerY + 5,
        SSD1309_WHITE
    );
}

void drawCurvedStroke(
    DIYables_OLED_SSD1309& display,
    int x0,
    int y0,
    int cx,
    int cy,
    int x1,
    int y1
) {
    const uint8_t steps = 6;

    int prevX = x0;
    int prevY = y0;

    for (uint8_t i = 1; i <= steps; i++) {
        const float t =
            static_cast<float>(i) / steps;

        const float u = 1.0f - t;

        const int x =
            (u * u * x0) +
            (2 * u * t * cx) +
            (t * t * x1);

        const int y =
            (u * u * y0) +
            (2 * u * t * cy) +
            (t * t * y1);

        display.drawLine(
            prevX,
            prevY,
            x,
            y,
            SSD1309_WHITE
        );

        prevX = x;
        prevY = y;
    }
}

void drawAngryMark(
    DIYables_OLED_SSD1309& display,
    int centerX,
    int centerY
) {
    drawCurvedStroke(
        display,
        centerX - 8,
        centerY - 7,
        centerX - 2,
        centerY - 6,
        centerX - 1,
        centerY - 1
    );

    drawCurvedStroke(
        display,
        centerX + 8,
        centerY - 7,
        centerX + 2,
        centerY - 6,
        centerX + 1,
        centerY - 1
    );

    drawCurvedStroke(
        display,
        centerX - 8,
        centerY + 7,
        centerX - 2,
        centerY + 6,
        centerX - 1,
        centerY + 1
    );

    drawCurvedStroke(
        display,
        centerX + 8,
        centerY + 7,
        centerX + 2,
        centerY + 6,
        centerX + 1,
        centerY + 1
    );
}

void drawSpin(
    DIYables_OLED_SSD1309& display,
    int centerX,
    int centerY,
    unsigned long now
) {
    const uint8_t frame = (now / 120) % 4;

    display.drawCircle(
        centerX,
        centerY,
        6,
        SSD1309_WHITE
    );

    switch (frame) {
        case 0:
            display.fillCircle(
                centerX,
                centerY - 6,
                2,
                SSD1309_WHITE
            );
            break;

        case 1:
            display.fillCircle(
                centerX + 6,
                centerY,
                2,
                SSD1309_WHITE
            );
            break;

        case 2:
            display.fillCircle(
                centerX,
                centerY + 6,
                2,
                SSD1309_WHITE
            );
            break;

        default:
            display.fillCircle(
                centerX - 6,
                centerY,
                2,
                SSD1309_WHITE
            );
            break;
    }
}

void drawRain(
    DIYables_OLED_SSD1309& display,
    int centerX,
    int centerY,
    unsigned long now
) {
    const uint8_t offset = (now / 150) % 4;

    for (int i = 0; i < 3; i++) {
        const int x = centerX - 6 + i * 6;
        const int y =
            centerY - 6 +
            ((offset + i * 2) % 8);

        display.drawLine(
            x,
            y,
            x - 1,
            y + 3,
            SSD1309_WHITE
        );
    }
}

void drawBubble(
    DIYables_OLED_SSD1309& display,
    int centerX,
    int centerY,
    unsigned long now
) {
    const int offset = (now / 200) % 6;

    display.drawCircle(
        centerX - 4,
        centerY + 4 - offset,
        2,
        SSD1309_WHITE
    );

    display.drawCircle(
        centerX + 4,
        centerY + 6 - offset,
        1,
        SSD1309_WHITE
    );
}

}  // namespace

void OledDraw::drawEffect(
    DIYables_OLED_SSD1309& display,
    uint8_t effect,
    bool effectOnLeft,
    unsigned long now
) {
    if (effect == 0) {
        return;
    }

    const int centerX = effectOnLeft
        ? 12
        : display.width() - 12;

    const int centerY = 8;

    switch (effect) {
        case 1:
            drawHeart(display, centerX, centerY);
            break;

        case 2:
            drawMusicNote(display, centerX, centerY);
            break;

        case 3:
            drawLightBulb(display, centerX, centerY);
            break;

        case 4:
            drawExclamationMark(display, centerX, centerY);
            break;

        case 5:
            drawSparkle(display, centerX, centerY);
            break;

        case 6:
            drawZzz(display, centerX, centerY);
            break;

        case 7:
            drawAngryMark(display, centerX, centerY);
            break;

        case 8:
            drawSpin(display, centerX, centerY, now);
            break;

        case 9:
            drawRain(display, centerX, centerY, now);
            break;

        case 10:
            drawBubble(display, centerX, centerY, now);
            break;

        default:
            break;
    }
}

// =====================================================
// Standby message
// =====================================================

void OledDraw::drawStandbyMessage(
    DIYables_OLED_SSD1309& display,
    const char* message       
) {
    display.clearDisplay();

    const int textWidth =
        OledFont::measureText(message);

    int x =
        (display.width() - textWidth) / 2;

    if (x < 0) {
        x = 0;
    }

    int y = 16;

    OledFont::drawText(
        display,
        message,
        x,
        y,
        millis()
    );

    display.display();
}

// =====================================================
// Mode logos
// =====================================================

namespace {

void drawClockLogo(
    DIYables_OLED_SSD1309& display
) {
    display.clearDisplay();

    const int centerX = display.width() / 2;

    display.drawCircle(
        centerX,
        28,
        18,
        SSD1309_WHITE
    );

    display.drawLine(
        centerX,
        28,
        centerX,
        16,
        SSD1309_WHITE
    );

    display.drawLine(
        centerX,
        28,
        centerX + 10,
        32,
        SSD1309_WHITE
    );

    OledFont::drawText(
        display,
        "AI模式",
        40,
        48,
        millis()
    );

    display.display();
}

void drawInteractiveLogo(
    DIYables_OLED_SSD1309& display
) {
    display.clearDisplay();

    drawHeart(
        display,
        display.width() / 2,
        26
    );

    OledFont::drawText(
        display,
        "互動模式",
        32,
        48,
        millis()
    );

    display.display();
}

void drawExploreLogo(
    DIYables_OLED_SSD1309& display
) {
    display.clearDisplay();

    const int centerX = display.width() / 2;

    display.drawCircle(
        centerX,
        26,
        18,
        SSD1309_WHITE
    );

    display.fillTriangle(
        centerX,
        14,
        centerX - 6,
        32,
        centerX + 6,
        32,
        SSD1309_WHITE
    );

    OledFont::drawText(
        display,
        "探索模式",
        32,
        48,
        millis()
    );

    display.display();
}

}  // namespace

void OledDraw::drawModeLogo(
    DIYables_OLED_SSD1309& display,
    uint8_t mode
) {
    switch (mode) {
        case 0:
            drawClockLogo(display);
            break;

        case 1:
            drawInteractiveLogo(display);
            break;

        case 2:
            drawExploreLogo(display);
            break;

        default:
            break;
    }
}

// =====================================================
// Boot logo
// =====================================================

void OledDraw::drawCatPawLogo(
    DIYables_OLED_SSD1309& display,
    int progressPercent
) {
    display.clearDisplay();

    const int centerX = display.width() / 2;
    const int centerY = 26;

    display.fillRoundRect(
        centerX - 18,
        centerY + 1,
        36,
        21,
        11,
        SSD1309_WHITE
    );

    display.fillCircle(
        centerX - 18,
        centerY - 8,
        7,
        SSD1309_WHITE
    );

    display.fillCircle(
        centerX - 7,
        centerY - 15,
        7,
        SSD1309_WHITE
    );

    display.fillCircle(
        centerX + 7,
        centerY - 15,
        7,
        SSD1309_WHITE
    );

    display.fillCircle(
        centerX + 18,
        centerY - 8,
        7,
        SSD1309_WHITE
    );

    display.fillRoundRect(
        centerX - 12,
        centerY + 5,
        24,
        13,
        7,
        SSD1309_BLACK
    );

    display.fillCircle(
        centerX - 18,
        centerY - 8,
        4,
        SSD1309_BLACK
    );

    display.fillCircle(
        centerX - 7,
        centerY - 15,
        4,
        SSD1309_BLACK
    );

    display.fillCircle(
        centerX + 7,
        centerY - 15,
        4,
        SSD1309_BLACK
    );

    display.fillCircle(
        centerX + 18,
        centerY - 8,
        4,
        SSD1309_BLACK
    );

    const int barWidth = 80;
    const int barHeight = 6;
    const int barX =
        (display.width() - barWidth) / 2;
    const int barY = 56;

    display.drawRect(
        barX,
        barY,
        barWidth,
        barHeight,
        SSD1309_WHITE
    );

    const int fillWidth =
        (barWidth * progressPercent) / 100;

    if (fillWidth > 2) {
        display.fillRect(
            barX + 1,
            barY + 1,
            fillWidth - 2,
            barHeight - 2,
            SSD1309_WHITE
        );
    }

    display.display();
}

// =====================================================
// Standby
// =====================================================

namespace {

bool isValidFloat(float value) {
    return !isnan(value) && !isinf(value);
}

void formatFloatOrDash(
    char* out,
    size_t len,
    float value,
    uint8_t decimals
) {
    if (!isValidFloat(value)) {
        snprintf(out, len, "--");
        return;
    }

    char tmp[16];
    dtostrf(value, 0, decimals, tmp);
    snprintf(out, len, "%s", tmp);
}

}  // namespace

void OledDraw::drawStandby(
    DIYables_OLED_SSD1309& display,
    const char* timeHHMM,      
    const char* timeDayMonth,
    const char* timeWeekday,
    float temperatureC,
    float humidityPercent,
    float pressureHpa,
    float lux
) {
    display.clearDisplay();
    display.setTextColor(SSD1309_WHITE);

    char buffer[24];
    char valueBuffer[16];

    display.setTextSize(1);

    formatFloatOrDash(
        valueBuffer,
        sizeof(valueBuffer),
        temperatureC,
        1
    );

    snprintf(
        buffer,
        sizeof(buffer),
        "T:%sC",
        valueBuffer
    );

    display.setCursor(0, 0);
    display.print(buffer);

    if (isValidFloat(humidityPercent)) {
        snprintf(
            buffer,
            sizeof(buffer),
            "H:%d%%",
            (int)humidityPercent
        );
    } else {
        snprintf(
            buffer,
            sizeof(buffer),
            "H:--"
        );
    }

    display.setCursor(
        display.width() - strlen(buffer) * 6,
        0
    );
    display.print(buffer);

    display.setTextSize(2);
    display.setCursor(34, 16);
    display.print(timeHHMM);

    display.setTextSize(1);
    display.setCursor(28, 38);
    display.print(timeDayMonth);
    display.print("  ");
    display.print(timeWeekday);

    display.setTextSize(1);

    formatFloatOrDash(
        valueBuffer,
        sizeof(valueBuffer),
        pressureHpa,
        0
    );

    snprintf(
        buffer,
        sizeof(buffer),
        "P:%s hPa",
        valueBuffer
    );

    display.setCursor(0, 53);
    display.print(buffer);

    if (isValidFloat(lux)) {
        snprintf(
            buffer,
            sizeof(buffer),
            "L:%d lx",
            (int)lux
        );
    } else {
        snprintf(
            buffer,
            sizeof(buffer),
            "L:--"
        );
    }

    display.setCursor(
        display.width() - strlen(buffer) * 6,
        53
    );
    display.print(buffer);

    display.display();
}