#pragma once

#include "vex.h"
#include "util/swerve_enums.h"

namespace lift {

/**
 * @brief Controls a lift driven by two synchronized motors.
 */
class CascadeLift {
public:

/**
 * @brief Creates a cascade lift from two motors.
 * @param motor_a First lift motor.
 * @param motor_b Second lift motor.
 */
CascadeLift(vex::motor motor_a, vex::motor motor_b);

/**
 * @brief Drives both lift motors in the specified direction.
 * @param direction Direction in which the lift moves.
 * @param velocity Motor velocity.
 * @param units Units used for the velocity.
 */
void move(util::LiftDirection direction, double velocity, vex::velocityUnits units);

/**
 * @brief Stops both lift motors.
 */
void stop();
private:
vex::motor motor_a;
vex::motor motor_b;

};
} // lift