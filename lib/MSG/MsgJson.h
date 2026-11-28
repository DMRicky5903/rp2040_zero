#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>

#include "MotionMotor.h"
#include "SensorData.h"

namespace MSG {

using CommandHandler = void (*)(JsonObjectConst command);

// {
//   "cmd": "Time.begin",
//   "year": 2026,
//   "month": 10,
//   "day": 6,
//   "weekday": 2,
//   "hour": 14,
//   "minute": 30,
//   "second": 0
// }

// {
//   "cmd": "OledDisplay.showMessage",
//   "message": "準備瞓覺啦"
// }

// {"cmd":"gimbal.moveTo","position":1500}
// {"cmd":"wheel.forward","durationMS":4000}
// {"cmd":"wheels.turnLeft","durationMS":2000}


void begin(
    Stream& serial,
    CommandHandler handler
);

void update();

bool stateDue();


void sendMotorState(
    const Motion::MotorState& wheel,
    const Motion::MotorState& wheels,
    const Motion::MotorState& gimbal
);

// {
//   "state": {
//     "motor": {
//       "wheel": {
//         "action": "Forward",
//         "active": true,
//         "durationMs": 2000,
//         "remainingMs": 1500
//       },
//       "wheels": {
//         "action": "Idle",
//         "active": false,
//         "durationMs": 0,
//         "remainingMs": 0
//       },
//       "gimbal": {
//         "action": "MoveToPosition",
//         "active": true,
//         "targetPosition": 1800,
//         "currentPosition": 1640
//       }
//     }
//   }
// }


void sendModeState(const char* mode);

// {"state":{"mode":"Explore"}}

void sendSensorState(const SensorData& data);

// {
//   "state": {
//     "sensorData": {
//       "temperature": 26.5,
//       "humidity": 65.2,
//       "bmePressure": 1013.2,
//       "lux": 120.5,
//       "accelX": 0.12,
//       "accelY": -0.08,
//       "accelZ": 9.81,
//       "gyroX": 0.01,
//       "gyroY": -0.02,
//       "gyroZ": 0.03,
//       "accelMagnitude": 9.81,
//       "gyroMagnitude": 0.037,
//       "gyroZDps": 1.72,
//       "rollDeg": -0.47,
//       "pitchDeg": -0.70,
//       "isMoving": false,
//       "isTurning": false,
//       "obstacleDistanceCm": 35.6,
//       "soundAnalog": 820,
//       "clapDetected": false,
//       "pressureAnalog": 150,
//       "pressurePressed": false
//     }
//   }
// }

}