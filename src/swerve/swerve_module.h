#pragma once

#include "vex.h"

namespace swerve {

class SwerveModule {
private:
    vex::motor drive_motor;
    vex::motor steer_motor;
    
public:
    SwerveModule(vex::motor drive_motor, vex::motor steer_motor);
    void drive(vex::directionType dir, double velocity, vex::velocityUnits units);
    void spin(vex::directionType dir, double velocity, vex::velocityUnits units);
    void spin_to_position(double rotation, vex::rotationUnits units, double velocity, vex::velocityUnits v_units, bool wait);
    void stop();
    double rotation(vex::rotationUnits units);
};
} // swerve