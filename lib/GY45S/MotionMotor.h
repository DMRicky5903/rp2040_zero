#pragma once

#include <Arduino.h>
#include <Stream.h>

namespace Motion {

// =====================================================
// Basic GY45S motor
// =====================================================

class Motor {
public:
    Motor(Stream& serial, uint8_t id);

    void begin(uint8_t mode = 7);

    void rotate(
        int speed,
        uint32_t durationMs
    );

    void stop();

    uint8_t getId() const;
    void setId(uint8_t id);

private:
    Stream& _serial;
    uint8_t _id;

    void send(const char* command);
};

// =====================================================
// Single motor controller
// =====================================================

namespace SingleMotor {

void begin(Motion::Motor& motor);

void clockwise(uint32_t durationMs);
void counterClockwise(uint32_t durationMs);

void stop();
void update();

bool isRunning();

}

// =====================================================
// Wheels controller
// =====================================================

namespace Wheels {

void begin(
    Motion::Motor& left,
    Motion::Motor& right
);

void forward(uint32_t durationMs);
void backward(uint32_t durationMs);
void turnLeft(uint32_t durationMs);
void turnRight(uint32_t durationMs);

void stop();
void update();

bool isRunning();

}

// =====================================================
// Gimbal controller
// =====================================================

namespace Gimbal {

void begin(
    Motion::Motor& motor1,
    Motion::Motor& motor2
);

void forward(uint32_t durationMs);
void backward(uint32_t durationMs);

void stop();
void update();

void reset();

bool canMoveForward();
bool canMoveBackward();

int32_t position();
bool isRunning();

}

}