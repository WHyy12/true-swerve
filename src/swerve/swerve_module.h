#pragma once

#include "util/pid_controller.h"
#include "vex.h"

namespace swerve {

class SwerveModule {
private:
    vex::motor drive_motor;
    vex::motor steer_motor;

    util::PIDController drive_pid = util::PIDController(1.0, 0.0, 0.1);
    util::PIDController steer_pid = util::PIDController(1.0, 0.0, 0.1);
    
public:
    bool reverse;

    SwerveModule(vex::motor drive_motor, vex::motor steer_motor, bool reverse);
    void drive(vex::directionType dir, double velocity, vex::velocityUnits units);
    void spin(vex::turnType dir, double velocity, vex::velocityUnits units);
    void spin_for(vex::turnType dir, double rotation, vex::rotationUnits units, double velocity, vex::velocityUnits v_units, bool wait);
    void spin_to_position(double rotation, vex::rotationUnits units, double velocity, vex::velocityUnits v_units, bool wait);
    void stop();
    double drive_position(vex::rotationUnits units);
    double drive_rotation(vex::rotationUnits units);
    double steer_position(vex::rotationUnits units);
    double steer_rotation(vex::rotationUnits units);
};
} // swerve