#include "MotionMotor.h"
#include "MotionMotorConfig.h"

namespace Motion {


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

void Motor::begin(uint8_t mode) {
    char command[20];

    snprintf(
        command,
        sizeof(command),
        "#%03uPMOD%u!",
        _id,
        mode
    );

    send(command);
}

void Motor::rotate(
    int speed,
    uint32_t durationMs
) {
    char command[32];

    snprintf(
        command,
        sizeof(command),
        "#%03uP%04dT%04lu!",
        _id,
        speed,
        static_cast<unsigned long>(durationMs)
    );

    send(command);
}

void Motor::stop() {
    rotate(
        Config::MOTOR_STOP_SPEED,
        1
    );
}

uint8_t Motor::getId() const {
    return _id;
}

void Motor::setId(uint8_t id) {
    _id = id;
}

void Motor::send(const char* command) {
    _serial.print(command);
    _serial.flush();
}

// =====================================================
// SingleMotor
// =====================================================

namespace SingleMotor {

static Motion::Motor* _motor = nullptr;

static unsigned long _startTime = 0;
static uint32_t _durationMs = 0;
static bool _running = false;

void begin(Motion::Motor& motor) {
    _motor = &motor;

    _startTime = 0;
    _durationMs = 0;
    _running = false;

    _motor->stop();
}

void clockwise(uint32_t durationMs) {
    if (_motor == nullptr) {
        return;
    }

    _motor->rotate(
        Config::SINGLE_CLOCKWISE_SPEED,
        durationMs
    );

    _startTime = millis();
    _durationMs = durationMs;
    _running = true;
}

void counterClockwise(uint32_t durationMs) {
    if (_motor == nullptr) {
        return;
    }

    _motor->rotate(
        Config::SINGLE_COUNTER_CLOCKWISE_SPEED,
        durationMs
    );

    _startTime = millis();
    _durationMs = durationMs;
    _running = true;
}

void stop() {
    if (_motor != nullptr) {
        _motor->stop();
    }

    _running = false;
    _durationMs = 0;
}

void update() {
    if (!_running) {
        return;
    }

    if (millis() - _startTime >= _durationMs) {
        stop();
    }
}

bool isRunning() {
    return _running;
}

}

// =====================================================
// Wheels
// =====================================================

namespace Wheels {

static Motion::Motor* _left = nullptr;
static Motion::Motor* _right = nullptr;

static unsigned long _startTime = 0;
static uint32_t _durationMs = 0;
static bool _running = false;

void begin(
    Motion::Motor& left,
    Motion::Motor& right
) {
    _left = &left;
    _right = &right;

    _startTime = 0;
    _durationMs = 0;
    _running = false;

    _left->stop();
    _right->stop();
}

void forward(uint32_t durationMs) {
    if (_left == nullptr || _right == nullptr) {
        return;
    }

    _left->rotate(
        Config::WHEEL_FORWARD_LEFT_SPEED,
        durationMs
    );

    _right->rotate(
        Config::WHEEL_FORWARD_RIGHT_SPEED,
        durationMs
    );

    _startTime = millis();
    _durationMs = durationMs;
    _running = true;
}

void backward(uint32_t durationMs) {
    if (_left == nullptr || _right == nullptr) {
        return;
    }

    _left->rotate(
        Config::WHEEL_BACKWARD_LEFT_SPEED,
        durationMs
    );

    _right->rotate(
        Config::WHEEL_BACKWARD_RIGHT_SPEED,
        durationMs
    );

    _startTime = millis();
    _durationMs = durationMs;
    _running = true;
}

void turnLeft(uint32_t durationMs) {
    if (_left == nullptr || _right == nullptr) {
        return;
    }

    _left->rotate(
        Config::WHEEL_TURN_LEFT_LEFT_SPEED,
        durationMs
    );

    _right->rotate(
        Config::WHEEL_TURN_LEFT_RIGHT_SPEED,
        durationMs
    );

    _startTime = millis();
    _durationMs = durationMs;
    _running = true;
}

void turnRight(uint32_t durationMs) {
    if (_left == nullptr || _right == nullptr) {
        return;
    }

    _left->rotate(
        Config::WHEEL_TURN_RIGHT_LEFT_SPEED,
        durationMs
    );

    _right->rotate(
        Config::WHEEL_TURN_RIGHT_RIGHT_SPEED,
        durationMs
    );

    _startTime = millis();
    _durationMs = durationMs;
    _running = true;
}

void stop() {
    if (_left != nullptr) {
        _left->stop();
    }

    if (_right != nullptr) {
        _right->stop();
    }

    _running = false;
    _durationMs = 0;
}

void update() {
    if (!_running) {
        return;
    }

    if (millis() - _startTime >= _durationMs) {
        stop();
    }
}

bool isRunning() {
    return _running;
}

}

// =====================================================
// Gimbal
// =====================================================

namespace Gimbal {

static Motion::Motor* _motor1 = nullptr;
static Motion::Motor* _motor2 = nullptr;

static unsigned long _startTime = 0;
static uint32_t _durationMs = 0;

static int32_t _positionMs = 0;
static bool _running = false;

void begin(
    Motion::Motor& motor1,
    Motion::Motor& motor2
) {
    _motor1 = &motor1;
    _motor2 = &motor2;

    _startTime = 0;
    _durationMs = 0;
    _positionMs = 0;
    _running = false;

    _motor1->stop();
    _motor2->stop();
}

void forward(uint32_t durationMs) {
    if (_motor1 == nullptr || _motor2 == nullptr) {
        return;
    }

    if (!canMoveForward()) {
        stop();
        return;
    }

    uint32_t remaining =
        Config::GIMBAL_MAX_FORWARD_MS -
        static_cast<uint32_t>(_positionMs);

    uint32_t actualDuration =
        min(durationMs, remaining);

    if (actualDuration == 0) {
        stop();
        return;
    }

    _motor1->rotate(
        Config::GIMBAL_FORWARD_MOTOR1_SPEED,
        actualDuration
    );

    _motor2->rotate(
        Config::GIMBAL_FORWARD_MOTOR2_SPEED,
        actualDuration
    );

    _positionMs += static_cast<int32_t>(actualDuration);

    _startTime = millis();
    _durationMs = actualDuration;
    _running = true;
}

void backward(uint32_t durationMs) {
    if (_motor1 == nullptr || _motor2 == nullptr) {
        return;
    }

    if (!canMoveBackward()) {
        stop();
        return;
    }

    uint32_t remaining =
        Config::GIMBAL_MAX_BACKWARD_MS +
        _positionMs;

    uint32_t actualDuration =
        min(durationMs, remaining);

    if (actualDuration == 0) {
        stop();
        return;
    }

    _motor1->rotate(
        Config::GIMBAL_BACKWARD_MOTOR1_SPEED,
        actualDuration
    );

    _motor2->rotate(
        Config::GIMBAL_BACKWARD_MOTOR2_SPEED,
        actualDuration
    );

    _positionMs -= static_cast<int32_t>(actualDuration);

    _startTime = millis();
    _durationMs = actualDuration;
    _running = true;
}

void stop() {
    if (_motor1 != nullptr) {
        _motor1->stop();
    }

    if (_motor2 != nullptr) {
        _motor2->stop();
    }

    _running = false;
    _durationMs = 0;
}

void update() {
    if (!_running) {
        return;
    }

    if (millis() - _startTime >= _durationMs) {
        stop();
    }
}

void reset() {
    stop();
    _positionMs = 0;
}

bool canMoveForward() {
    return _positionMs <
        static_cast<int32_t>(
            Config::GIMBAL_MAX_FORWARD_MS
        );
}

bool canMoveBackward() {
    return _positionMs >
        -static_cast<int32_t>(
            Config::GIMBAL_MAX_BACKWARD_MS
        );
}

int32_t position() {
    return _positionMs;
}

bool isRunning() {
    return _running;
}

}

}
