#pragma once

#include <Arduino.h>
#include <Wire.h>
#include <DIYables_OLED_SSD1309.h>

namespace OledDisplay {
    enum class Mode : uint8_t {
        Standby = 0,
        Interactive = 1,
        Explore = 2
    };

    void begin();

    void setMode(uint8_t mode);
    uint8_t getMode();

    void setEnvironmentData(
        const String& timeHHMM,
        const String& timeDayMonth,
        const String& timeWeekday,
        float temperatureC,
        float humidityPercent,
        float pressureHpa,
        float lux
    );

    void update();

    bool isReady();
    bool isValidFloat(float value);
}