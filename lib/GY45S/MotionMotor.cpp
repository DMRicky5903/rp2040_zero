#include "MotionMotor.h"
#include "MotionMotorConfig.h"

#include <SerialPIO.h>

namespace Motion {

namespace {

constexpr uint8_t MAX_MOTORS = 255;

struct MotorEntry {
    bool created = false;
    bool bound = false;
    Motor* motor = nullptr;
};

MotorEntry motorEntries[MAX_MOTORS];

bool _motionStarted = false;

SerialPIO& getMotionSerial() {
    static SerialPIO serial(
        Config::MOTOR_SERIAL_TX_PIN,
        Config::MOTOR_SERIAL_RX_PIN
    );

    return serial;
}

Motor& getOrCreateMotor(uint8_t id) {
    if (id >= MAX_MOTORS) {
        static Motor invalidMotor(Serial, 255);
        return invalidMotor;
    }

    if (!motorEntries[id].created) {
        motorEntries[id].motor = new Motor(
            getMotionSerial(),
            id
        );

        motorEntries[id].created = true;
    }

    return *motorEntries[id].motor;
}

bool isMotorAvailable(uint8_t id) {
    if (id >= MAX_MOTORS) {
        return false;
    }

    return !motorEntries[id].bound;
}

void markMotorBound(uint8_t id, bool bound) {
    if (id < MAX_MOTORS) {
        motorEntries[id].bound = bound;
    }
}

uint16_t mirrorPosition(uint16_t position) {
    return Config::GIMBAL_MIRROR_TOTAL - position;
}

uint16_t positionDifference(
    uint16_t first,
    uint16_t second
) {
    int32_t difference =
        static_cast<int32_t>(first) -
        static_cast<int32_t>(second);

    if (difference < 0) {
        difference = -difference;
    }

    return static_cast<uint16_t>(difference);
}

bool isGimbalAtTarget(
    uint16_t currentPosition,
    uint16_t targetPosition
) {
    return positionDifference(
        currentPosition,
        targetPosition
    ) <= Config::GIMBAL_POSITION_TOLERANCE;
}

}

// =====================================================
// Motor
// =====================================================

Motor::Motor(
    Stream& serial,
    uint8_t id
)
    : _serial(serial),
      _id(id) {
}

void Motor::setMode(uint8_t mode) {
    if (_mode == mode) {
        return;
    }

    char command[20];

    snprintf(
        command,
        sizeof(command),
        "#%03uPMOD%u!",
        _id,
        mode
    );

    send(command);

    _mode = mode;

    delay(200);
}

void Motor::rotate(
    int speed,
    uint32_t durationMs
) {
    (void)durationMs;

    char command[32];

    snprintf(
        command,
        sizeof(command),
        "#%03uP%04dT%04u!",
        _id,
        speed,
        Config::WHEEL_START_COMMAND_T
    );

    send(command);
}

void Motor::moveTo(
    uint16_t position,
    uint32_t durationMs
) {
    // Servo protocol supports P0500-P2500.
    if (position < 500) {
        position = 500;
    }

    if (position > 2500) {
        position = 2500;
    }

    // Protocol T field is exactly four digits: 0000-9999.
    if (durationMs > 9999) {
        durationMs = 9999;
    }

    char command[32];

    snprintf(
        command,
        sizeof(command),
        "#%03uP%04uT%04lu!",
        _id,
        position,
        static_cast<unsigned long>(durationMs)
    );

    send(command);
}

void Motor::stop() {
    rotate(
        Config::WHEEL_STOP_SPEED,
        1
    );
}

void Motor::center() {
    moveTo(
        Config::GIMBAL_CENTER_POSITION,
        Config::GIMBAL_MOVE_DURATION_MS
    );
}

void Motor::setID(uint8_t id) {
    // 255 is broadcast, not a valid individual servo ID.
    if (id == 255) {
        return;
    }

    char command[20];

    snprintf(
        command,
        sizeof(command),
        "#255PID%03u!",
        id
    );

    send(command);
}

bool Motor::readPosition(
    uint16_t& position,
    uint32_t timeoutMs
) {
    char command[16];

    snprintf(
        command,
        sizeof(command),
        "#%03uPRAD!",
        _id
    );

    // Remove any old unread feedback before sending PRAD.
    while (_serial.available()) {
        _serial.read();
    }

    send(command);

    unsigned long startTime = millis();

    char buffer[32];
    uint8_t index = 0;

    while (millis() - startTime < timeoutMs) {
        while (_serial.available()) {
            char character = static_cast<char>(
                _serial.read()
            );

            if (character == '#') {
                index = 0;
            }

            if (index < sizeof(buffer) - 1) {
                buffer[index++] = character;
                buffer[index] = '\0';
            } else {
                index = 0;
            }

            if (character != '!') {
                continue;
            }

            unsigned int receivedId = 0;
            unsigned int receivedPosition = 0;

            int count = sscanf(
                buffer,
                "#%03uP%04u!",
                &receivedId,
                &receivedPosition
            );

            index = 0;

            if (
                count == 2 &&
                receivedId == _id &&
                receivedPosition >= 500 &&
                receivedPosition <= 2500
            ) {
                position = static_cast<uint16_t>(
                    receivedPosition
                );

                return true;
            }
        }

        yield();
    }

    return false;
}

uint8_t Motor::getId() const {
    return _id;
}

void Motor::send(const char* command) {
    _serial.print(command);
    _serial.flush();
}

// =====================================================
// WheelController
// =====================================================

WheelController createWheelController(
    Motor* motor1,
    Motor* motor2
) {
    WheelController controller;

    controller._motor1 = motor1;
    controller._motor2 = motor2;
    controller._isDual = (motor2 != nullptr);

    controller._startTime = 0;
    controller._durationMs = 0;
    controller._running = false;
    controller._action = Action::Idle;

    return controller;
}

WheelController WheelController::single(uint8_t motorId) {
    if (!_motionStarted) {
        return createWheelController(nullptr, nullptr);
    }

    if (!isMotorAvailable(motorId)) {
        return createWheelController(nullptr, nullptr);
    }

    Motor& motor = getOrCreateMotor(motorId);

    motor.setMode(7);
    motor.stop();

    markMotorBound(motorId, true);

    return createWheelController(&motor, nullptr);
}

WheelController WheelController::dual(
    uint8_t leftMotorId,
    uint8_t rightMotorId
) {
    if (!_motionStarted) {
        return createWheelController(nullptr, nullptr);
    }

    if (
        !isMotorAvailable(leftMotorId) ||
        !isMotorAvailable(rightMotorId)
    ) {
        return createWheelController(nullptr, nullptr);
    }

    Motor& left = getOrCreateMotor(leftMotorId);
    Motor& right = getOrCreateMotor(rightMotorId);

    left.setMode(7);
    right.setMode(7);

    left.stop();
    right.stop();

    markMotorBound(leftMotorId, true);
    markMotorBound(rightMotorId, true);

    return createWheelController(&left, &right);
}

void WheelController::forward(uint32_t durationMs) {
    if (_motor1 == nullptr) {
        return;
    }

    _motor1->rotate(
        Config::WHEEL_FORWARD_LEFT_SPEED,
        durationMs
    );

    if (_isDual && _motor2 != nullptr) {
        _motor2->rotate(
            Config::WHEEL_FORWARD_RIGHT_SPEED,
            durationMs
        );
    }

    _startTime = millis();
    _durationMs = durationMs;
    _running = true;
    _action = Action::Forward;
}

void WheelController::backward(uint32_t durationMs) {
    if (_motor1 == nullptr) {
        return;
    }

    _motor1->rotate(
        Config::WHEEL_BACKWARD_LEFT_SPEED,
        durationMs
    );

    if (_isDual && _motor2 != nullptr) {
        _motor2->rotate(
            Config::WHEEL_BACKWARD_RIGHT_SPEED,
            durationMs
        );
    }

    _startTime = millis();
    _durationMs = durationMs;
    _running = true;
    _action = Action::Backward;
}

void WheelController::turnLeft(uint32_t durationMs) {
    if (
        _motor1 == nullptr ||
        _motor2 == nullptr ||
        !_isDual
    ) {
        return;
    }

    _motor1->rotate(
        Config::WHEEL_TURN_LEFT_LEFT_SPEED,
        durationMs
    );

    _motor2->rotate(
        Config::WHEEL_TURN_LEFT_RIGHT_SPEED,
        durationMs
    );

    _startTime = millis();
    _durationMs = durationMs;
    _running = true;
    _action = Action::TurnLeft;
}

void WheelController::turnRight(uint32_t durationMs) {
    if (
        _motor1 == nullptr ||
        _motor2 == nullptr ||
        !_isDual
    ) {
        return;
    }

    _motor1->rotate(
        Config::WHEEL_TURN_RIGHT_LEFT_SPEED,
        durationMs
    );

    _motor2->rotate(
        Config::WHEEL_TURN_RIGHT_RIGHT_SPEED,
        durationMs
    );

    _startTime = millis();
    _durationMs = durationMs;
    _running = true;
    _action = Action::TurnRight;
}

void WheelController::stop() {
    if (_motor1 == nullptr) {
        return;
    }

    _motor1->stop();

    if (_isDual && _motor2 != nullptr) {
        _motor2->stop();
    }

    _running = false;
    _durationMs = 0;
    _action = Action::Idle;
}

void WheelController::update() {
    if (!_running) {
        return;
    }

    if (millis() - _startTime >= _durationMs) {
        stop();
    }
}

void WheelController::release() {
    stop();

    if (_motor1 != nullptr) {
        markMotorBound(_motor1->getId(), false);
    }

    if (_motor2 != nullptr) {
        markMotorBound(_motor2->getId(), false);
    }

    _motor1 = nullptr;
    _motor2 = nullptr;
    _isDual = false;

    _running = false;
    _durationMs = 0;
    _action = Action::Idle;
}

MotorState WheelController::state() const {
    MotorState result;

    result.type = MotionType::Timed;

    if (!_running) {
        return result;
    }

    uint32_t passed = static_cast<uint32_t>(
        millis() - _startTime
    );

    if (passed > _durationMs) {
        passed = _durationMs;
    }

    result.action = _action;
    result.active = true;

    result.durationMs = _durationMs;
    result.remainingMs = _durationMs - passed;

    return result;
}

bool WheelController::isBound() const {
    if (_isDual) {
        return _motor1 != nullptr &&
               _motor2 != nullptr;
    }

    return _motor1 != nullptr;
}

// =====================================================
// GimbalController
// =====================================================

GimbalController createGimbalController(
    Motor* motor1,
    Motor* motor2
) {
    GimbalController controller;

    controller._motor1 = motor1;
    controller._motor2 = motor2;
    controller._isDual = (motor2 != nullptr);

    controller._action = Action::Idle;

    controller._targetPosition =
        Config::GIMBAL_CENTER_POSITION;

    controller._currentPosition =
        Config::GIMBAL_CENTER_POSITION;

    return controller;
}

GimbalController GimbalController::single(uint8_t motorId) {
    if (!_motionStarted) {
        return createGimbalController(nullptr, nullptr);
    }

    if (!isMotorAvailable(motorId)) {
        return createGimbalController(nullptr, nullptr);
    }

    Motor& motor = getOrCreateMotor(motorId);

    motor.setMode(1);
    motor.center();

    markMotorBound(motorId, true);

    return createGimbalController(&motor, nullptr);
}

GimbalController GimbalController::dual(
    uint8_t motor1Id,
    uint8_t motor2Id
) {
    if (!_motionStarted) {
        return createGimbalController(nullptr, nullptr);
    }

    if (
        !isMotorAvailable(motor1Id) ||
        !isMotorAvailable(motor2Id)
    ) {
        return createGimbalController(nullptr, nullptr);
    }

    Motor& motor1 = getOrCreateMotor(motor1Id);
    Motor& motor2 = getOrCreateMotor(motor2Id);

    motor1.setMode(1);
    motor2.setMode(1);

    motor1.center();
    motor2.center();

    markMotorBound(motor1Id, true);
    markMotorBound(motor2Id, true);

    return createGimbalController(&motor1, &motor2);
}

void GimbalController::moveTo(uint16_t position) {
    if (_motor1 == nullptr) {
        return;
    }

    if (position < Config::GIMBAL_MIN_POSITION) {
        position = Config::GIMBAL_MIN_POSITION;
    }

    if (position > Config::GIMBAL_MAX_POSITION) {
        position = Config::GIMBAL_MAX_POSITION;
    }

    if (_isDual && _motor2 != nullptr) {
        uint16_t mirroredPosition = mirrorPosition(position);

        _motor1->moveTo(
            position,
            Config::GIMBAL_MOVE_DURATION_MS
        );

        _motor2->moveTo(
            mirroredPosition,
            Config::GIMBAL_MOVE_DURATION_MS
        );
    } else {
        _motor1->moveTo(
            position,
            Config::GIMBAL_MOVE_DURATION_MS
        );
    }

    // Only the command target is updated here.
    // Actual current position must come from PRAD.
    _targetPosition = position;
    _action = Action::MoveToPosition;
}

bool GimbalController::refreshPosition(
    uint32_t timeoutMs
) {
    if (_motor1 == nullptr) {
        return false;
    }

    uint16_t actualPosition = 0;

    bool success = _motor1->readPosition(
        actualPosition,
        timeoutMs
    );

    if (!success) {
        return false;
    }

    // Only successful PRAD feedback updates current position.
    _currentPosition = actualPosition;

    return true;
}

void GimbalController::release() {
    if (_motor1 != nullptr) {
        markMotorBound(_motor1->getId(), false);
    }

    if (_motor2 != nullptr) {
        markMotorBound(_motor2->getId(), false);
    }

    _motor1 = nullptr;
    _motor2 = nullptr;
    _isDual = false;

    _action = Action::Idle;
}

MotorState GimbalController::state() const {
    MotorState result;

    result.type = MotionType::Position;

    result.targetPosition = _targetPosition;
    result.currentPosition = _currentPosition;

    if (_motor1 == nullptr) {
        return result;
    }

    if (_action != Action::MoveToPosition) {
        return result;
    }

    if (isGimbalAtTarget(
        _currentPosition,
        _targetPosition
    )) {
        return result;
    }

    result.action = Action::MoveToPosition;
    result.active = true;

    return result;
}

bool GimbalController::isBound() const {
    if (_isDual) {
        return _motor1 != nullptr &&
               _motor2 != nullptr;
    }

    return _motor1 != nullptr;
}

// =====================================================
// Global initialization
// =====================================================

void begin() {
    SerialPIO& serial = getMotionSerial();

    serial.begin(Config::MOTOR_SERIAL_BAUD);

    _motionStarted = true;
}

// =====================================================
// Assign ID
// =====================================================
bool assignMotorID(uint8_t newId) {
    if (!_motionStarted) {
        return false;
    }

    if (newId == 255 || newId >= MAX_MOTORS) {
        return false;
    }

    Motor& motor = getOrCreateMotor(0);

    motor.setID(newId);

    return true;
}

}
