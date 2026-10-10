#include "PicoTime.h"

#include <hardware/rtc.h>

namespace {

String padTwoDigits(uint8_t value) {
    String text = String(value);

    if (text.length() < 2) {
        text = "0" + text;
    }

    return text;
}

datetime_t getNow() {
    datetime_t now;

    rtc_get_datetime(&now);

    return now;
}

}

PicoTime::PicoTime() {
    initialized = false;
}

void PicoTime::begin(
    uint16_t year,
    uint8_t month,
    uint8_t day,
    uint8_t weekday,
    uint8_t hour,
    uint8_t minute,
    uint8_t second
) {
    datetime_t startTime = {
        .year  = static_cast<int16_t>(year),
        .month = static_cast<int8_t>(month),
        .day   = static_cast<int8_t>(day),
        .dotw  = static_cast<int8_t>(weekday),
        .hour  = static_cast<int8_t>(hour),
        .min   = static_cast<int8_t>(minute),
        .sec   = static_cast<int8_t>(second)
    };

    rtc_init();
    rtc_set_datetime(&startTime);

    delayMicroseconds(100); // 確保 RTC 設定完成

    initialized = true;
}


String PicoTime::getHHMM() {
    datetime_t now = getNow();

    return padTwoDigits(now.hour) + ":" + padTwoDigits(now.min);
}


String PicoTime::getDayMonth() {
    static const char* monthNames[] = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };

    datetime_t now = getNow();

    return padTwoDigits(now.day) + " " + monthNames[now.month - 1];
}

String PicoTime::getWeekday() {
    static const char* weekdayNames[] = {
        "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"
    };

    datetime_t now = getNow();

    return weekdayNames[now.dotw];
}

String PicoTime::getDateTime() {
    datetime_t now = getNow();

    return String(now.year) + "-" +
           padTwoDigits(now.month) + "-" +
           padTwoDigits(now.day) + " " +
           padTwoDigits(now.hour) + ":" +
           padTwoDigits(now.min) + ":" +
           padTwoDigits(now.sec);
}

PicoTime Time;