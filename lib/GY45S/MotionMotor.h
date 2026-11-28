#pragma once

#include <Arduino.h>
#include <Stream.h>

namespace Motion {

// =====================================================
// Shared state
// =====================================================

enum class MotionType : uint8_t {
    None,
    Timed,
    Position
};

enum class Action : uint8_t {
    Idle,
    Forward,
    Backward,
    TurnLeft,
    TurnRight,
    MoveToPosition
};

struct MotorState {
    Action action = Action::Idle;
    MotionType type = MotionType::None;

    // Wheel:
    //   timed action is still executing.
    //
    // Gimbal:
    //   PRAD current position is still outside target tolerance.
    bool active = false;

    // Valid only when type == MotionType::Timed.
    uint32_t durationMs = 0;
    uint32_t remainingMs = 0;

    // Valid only when type == MotionType::Position.
    uint16_t targetPosition = 1500;

    // Last successfully read PRAD position from motor1.
    uint16_t currentPosition = 1500;
};

// =====================================================
// Motor
// =====================================================

class Motor {
public:
    Motor(Stream& serial, uint8_t id);

    void setMode(uint8_t mode);

    // Mode 7: continuous timed rotation.
    // durationMs is only used by WheelController software timing.
    void rotate(int speed, uint32_t durationMs);

    void stop();

    // Mode 1: absolute position control.
    void moveTo(uint16_t position, uint32_t durationMs);

    void center();

    // Broadcast ID 255 is used internally:
    // #255PIDxxx!
    // Use only while one servo is connected.
    void setID(uint8_t id);

    // Sends #xxxPRAD! and reads #xxxPxxxx!.
    bool readPosition(
        uint16_t& position,
        uint32_t timeoutMs = 200
    );

    uint8_t getId() const;

private:
    Stream& _serial;
    uint8_t _id;
    uint8_t _mode = 0;

    void send(const char* command);
};

// =====================================================
// WheelController
// =====================================================

class WheelController {
public:
    static WheelController single(uint8_t motorId);

    static WheelController dual(
        uint8_t leftMotorId,
        uint8_t rightMotorId
    );

    void forward(uint32_t durationMs);
    void backward(uint32_t durationMs);

    void turnLeft(uint32_t durationMs);
    void turnRight(uint32_t durationMs);

    void stop();

    // Must be called periodically while wheel is active.
    void update();

    // Stop then unbind motors.
    void release();

    MotorState state() const;
    bool isBound() const;

private:
    friend WheelController createWheelController(
        Motor* motor1,
        Motor* motor2
    );

    Motor* _motor1;
    Motor* _motor2;
    bool _isDual;

    unsigned long _startTime;
    uint32_t _durationMs;
    bool _running;
    Action _action;
};

// =====================================================
// GimbalController
// =====================================================

class GimbalController {
public:
    static GimbalController single(uint8_t motorId);

    static GimbalController dual(
        uint8_t motor1Id,
        uint8_t motor2Id
    );

    // Sends a fixed T3000 position command.
    void moveTo(uint16_t position);

    // Reads actual motor1 position using PRAD.
    // For dual gimbal, currentPosition still represents motor1.
    bool refreshPosition(
        uint32_t timeoutMs = 200
    );

    // Unbind motors.
    void release();

    MotorState state() const;
    bool isBound() const;

private:
    friend GimbalController createGimbalController(
        Motor* motor1,
        Motor* motor2
    );

    Motor* _motor1;
    Motor* _motor2;
    bool _isDual;

    // Idle until moveTo() is called.
    Action _action;

    // Last commanded logical target.
    uint16_t _targetPosition;

    // Updated only by successful PRAD feedback from motor1.
    uint16_t _currentPosition;
};

// =====================================================
// Global initialization
// =====================================================

void begin();

// =====================================================
// Assign ID
// =====================================================

bool assignMotorID(uint8_t newId);

}





