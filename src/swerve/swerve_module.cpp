#include "swerve/swerve_module.h"
#include "vex.h"
#include <cmath>

namespace swerve {

SwerveModule::SwerveModule(vex::motor drive_motor, vex::motor steer_motor) : drive_motor(drive_motor), steer_motor(steer_motor) {}

void SwerveModule::drive(vex::directionType dir, double velocity, vex::velocityUnits units) {
    drive_motor.spin(dir, velocity, units);
}

void SwerveModule::spin(vex::directionType dir, double velocity, vex::velocityUnits units) {
    steer_motor.spin(dir, velocity, units);
}

void SwerveModule::spin_to_position(double rotation, vex::rotationUnits units, double velocity, vex::velocityUnits v_units, bool wait) {
    double error = rotation - steer_motor.position(units);
    error = std::fmod((error + 180), 360) - 180;
    steer_motor.spin(vex::fwd, error * 0.5, vex::velocityUnits::pct);
}

void SwerveModule::stop() {
    drive_motor.stop();
    steer_motor.stop();
}

double SwerveModule::rotation(vex::rotationUnits units) {
    return steer_motor.position(units);
}
} // swerve