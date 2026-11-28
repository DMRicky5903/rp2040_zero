#pragma once

// -------------------------
// OLED hardware
// -------------------------
#define OLED_WIDTH 128
#define OLED_HEIGHT 64
#define OLED_ADDRESS 0x3C
#define OLED_RESET -1

// -------------------------
// OLED timing
// -------------------------
#define STANDBY_UPDATE_INTERVAL_MS 500
#define EYE_UPDATE_INTERVAL_MS 120

// -------------------------
// Eye animation
// -------------------------
#define BLINK_INTERVAL_MS 3000
#define BLINK_DURATION_MS 180

// -------------------------
// Transition
// -------------------------
#define TRANSITION_DURATION_MS 1000

// -------------------------
// User-set state duration
// -------------------------
#define USER_STATE_DURATION_MS 5000

// -------------------------
// Auto expression
// -------------------------
#define AUTO_EXPRESSION_MIN_MS 5000
#define AUTO_EXPRESSION_MAX_MS 15000

