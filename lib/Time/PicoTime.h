#pragma once

#include <Arduino.h>

class PicoTime {
public:
    PicoTime();

    // 初始時間
    // weekday: 0 = Sunday, 1 = Monday, ..., 6 = Saturday
    void begin(
        uint16_t year,
        uint8_t month,
        uint8_t day,
        uint8_t weekday,
        uint8_t hour,
        uint8_t minute,
        uint8_t second
    );

    // 讀取目前時間
    String getHHMM();
    String getDayMonth();
    String getWeekday();
    String getDateTime();

private:
    bool initialized;
};

extern PicoTime Time;

