#pragma once

#include <Arduino.h>
#include <Wire.h>
#include <DIYables_OLED_SSD1309.h>

#include "OledConfig.h"

namespace OledDisplay {

enum class Mode : uint8_t {
    Standby = 0,
    Interactive = 1,
    Explore = 2
};

enum class Expression : uint8_t {
    Neutral = 0, Happy = 1, Surprised = 2, Curious = 3,
    Sleepy = 4, Thinking = 5, Sad = 6, Angry = 7,
    Dizzy = 8, Proud = 9, Cool = 10
};

enum class Effect : uint8_t {
    None = 0, Heart = 1, MusicNote = 2, LightBulb = 3,
    Exclamation = 4, Sparkle = 5, Zzz = 6, AngryMark = 7,
    Spin = 8, Rain = 9, Bubble = 10
};

void begin();

void setMode(Mode mode);
Mode getMode();

void setEnvironmentData(
    const char* timeHHMM,
    const char* timeDayMonth,
    const char* timeWeekday,
    float temperatureC,
    float humidityPercent,
    float pressureHpa,
    float lux
);

void showMessage(
    const char* message,
    unsigned long durationMs = USER_STATE_DURATION_MS
);

void setExpression(
    Expression expression,
    unsigned long durationMs = USER_STATE_DURATION_MS
);

void setEffect(
    Effect effect,
    unsigned long durationMs = USER_STATE_DURATION_MS
);

void update();

bool isReady();

}