#pragma once

#include "vex.h"
#include "util/swerve_enums.h"

namespace lift {

class CascadeLift {
public:

CascadeLift(vex::motor motor_a, vex::motor motor_b);
void move(util::LiftDirection direction, double velocity, vex::velocityUnits units);
void stop();
private:
vex::motor motor_a;
vex::motor motor_b;

};
} // lift