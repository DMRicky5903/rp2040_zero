#include "OledDisplay.h"
#include "OledConfig.h"
#include <math.h>

namespace {

DIYables_OLED_SSD1309 display(
    OLED_WIDTH,
    OLED_HEIGHT,
    &Wire,
    OLED_RESET
);

bool oledOK = false;

OledDisplay::Mode currentMode = OledDisplay::Mode::Standby;
OledDisplay::Mode lastDrawnMode = OledDisplay::Mode::Standby;

String timeHHMM = "--:--";
String timeDayMonth = "-- --";
String timeWeekday = "---";
float temperatureC = NAN;
float humidityPercent = NAN;
float pressureHpa = NAN;
float lux = NAN;

unsigned long lastStandbyUpdate = 0;

// Eye animation state
uint8_t expression = 0;
int8_t offsetX = 0;
int8_t offsetY = 0;

unsigned long lastEyeUpdateTime = 0;
unsigned long lastExpressionTime = 0;
unsigned long lastBlinkTime = 0;
unsigned long blinkDuration = 0;
bool eyeClosed = false;

bool isValidFloat(float value) {
    return !isnan(value) && !isinf(value);
}

String formatFloatOrDash(float value, uint8_t decimals) {
    if (!isValidFloat(value)) {
        return "--";
    }

    return String(value, decimals);
}

void drawEye(
    int centerX,
    int centerY,
    int width,
    int height,
    int radius
) {
    int x = centerX - width / 2;
    int y = centerY - height / 2;

    if (eyeClosed) {
        display.fillRoundRect(
            x,
            centerY - 2,
            width,
            4,
            2,
            SSD1309_WHITE
        );
    } else {
        display.fillRoundRect(
            x,
            y,
            width,
            height,
            radius,
            SSD1309_WHITE
        );

        display.fillCircle(
            centerX + offsetX,
            centerY + offsetY,
            3,
            SSD1309_BLACK
        );
    }
}

void drawEyes() {
    display.clearDisplay();

    int eyeWidth = 30;
    int eyeHeight = 22;
    int eyeRadius = 8;

    int leftEyeX = 34 + offsetX;
    int rightEyeX = 94 + offsetX;
    int eyeY = 30 + offsetY;

    if (expression == 1) {
        eyeHeight = 16;
        eyeRadius = 7;
    } else if (expression == 2) {
        eyeHeight = 10;
        eyeRadius = 5;
    } else if (expression == 3) {
        eyeHeight = 28;
        eyeRadius = 10;
    }

    drawEye(leftEyeX, eyeY, eyeWidth, eyeHeight, eyeRadius);
    drawEye(rightEyeX, eyeY, eyeWidth, eyeHeight, eyeRadius);

    display.display();
}

void updateEyeAnimation() {
    unsigned long now = millis();

    if (now - lastExpressionTime >= EXPRESSION_INTERVAL_MS) {
        lastExpressionTime = now;

        expression++;
        if (expression > 3) {
            expression = 0;
        }

        offsetX = 0;
        offsetY = 0;
    }

    if (!eyeClosed) {
        if (expression == 0) {
            offsetX = ((now / 1000) % 2 == 0) ? 3 : -3;
            offsetY = 0;
        } else if (expression == 1) {
            offsetX = 0;
            offsetY = ((now / 300) % 2 == 0) ? 2 : -2;
        } else if (expression == 2) {
            offsetX = 0;
            offsetY = 3;
        } else {
            offsetX = ((now / 200) % 2 == 0) ? 2 : -2;
            offsetY = ((now / 400) % 2 == 0) ? -2 : 2;
        }
    }

    if (!eyeClosed && now - lastBlinkTime > BLINK_INTERVAL_MS) {
        eyeClosed = true;
        blinkDuration = BLINK_DURATION_MS;
        lastBlinkTime = now;
    }

    if (eyeClosed && now - lastBlinkTime > blinkDuration) {
        eyeClosed = false;
    }

    if (now - lastEyeUpdateTime >= EYE_UPDATE_INTERVAL_MS) {
        lastEyeUpdateTime = now;
        drawEyes();
    }
}

void showStandby() {
    display.clearDisplay();
    display.setTextColor(SSD1309_WHITE);

    display.setTextSize(1);
    display.setCursor(0, 0);
    display.print("T:");
    display.print(formatFloatOrDash(temperatureC, 1));
    display.print("C");

    String humidityText = "H:";
    humidityText += isValidFloat(humidityPercent)
        ? String(humidityPercent, 0) + "%"
        : "--";

    display.setCursor(
        OLED_WIDTH - humidityText.length() * 6,
        0
    );
    display.print(humidityText);

    display.setTextSize(2);
    display.setCursor(34, 16);
    display.print(timeHHMM);

    display.setTextSize(1);
    display.setCursor(28, 34);
    display.print(timeDayMonth);
    display.print("  ");
    display.print(timeWeekday);

    display.setTextSize(1);
    display.setCursor(0, 53);
    display.print("P:");
    display.print(formatFloatOrDash(pressureHpa, 0));
    display.print(" hPa");

    String lightText = "L:";
    lightText += isValidFloat(lux)
        ? String(lux, 0) + " lx"
        : "--";

    display.setCursor(
        OLED_WIDTH - lightText.length() * 6,
        53
    );
    display.print(lightText);

    display.display();
}

void drawCurrentMode() {
    switch (currentMode) {
        case OledDisplay::Mode::Standby:
            showStandby();
            break;

        case OledDisplay::Mode::Interactive:
        case OledDisplay::Mode::Explore:
            updateEyeAnimation();
            break;
    }

    lastDrawnMode = currentMode;
}

}

namespace OledDisplay {

void begin() {
    oledOK = display.begin(
        SSD1309_SWITCHCAPVCC,
        OLED_ADDRESS
    );

    if (!oledOK) {
        Serial.println("OLED initialization failed");
        return;
    }

    display.clearDisplay();
    display.setTextColor(SSD1309_WHITE);
    display.setCursor(0, 0);
    display.println("Starting...");
    display.display();

    delay(1000);

    expression = 0;
    offsetX = 0;
    offsetY = 0;
    eyeClosed = false;
    lastExpressionTime = millis();

    currentMode = Mode::Standby;
    lastDrawnMode = Mode::Standby;
}

void setMode(uint8_t mode) {
    if (mode > 2) {
        return;
    }

    Mode newMode = static_cast<Mode>(mode);

    if (newMode == currentMode) {
        return;
    }

    currentMode = newMode;
    lastStandbyUpdate = 0;
}

uint8_t getMode() {
    return static_cast<uint8_t>(currentMode);
}

void setEnvironmentData(
    const String& newTimeHHMM,
    const String& newTimeDayMonth,
    const String& newTimeWeekday,
    float newTemperatureC,
    float newHumidityPercent,
    float newPressureHpa,
    float newLux
) {
    timeHHMM = newTimeHHMM;
    timeDayMonth = newTimeDayMonth;
    timeWeekday = newTimeWeekday;
    temperatureC = newTemperatureC;
    humidityPercent = newHumidityPercent;
    pressureHpa = newPressureHpa;
    lux = newLux;
}

void update() {
    if (!oledOK) {
        return;
    }

    unsigned long now = millis();

    bool modeChanged = (currentMode != lastDrawnMode);

    if (currentMode == Mode::Standby) {
        if (modeChanged ||
            now - lastStandbyUpdate >= STANDBY_UPDATE_INTERVAL_MS) {
            lastStandbyUpdate = now;
            drawCurrentMode();
        }

        return;
    }

    drawCurrentMode();
}

bool isReady() {
    return oledOK;
}

}