#include "swerve_module.h"
#include "vex.h"

namespace swerve {

SwerveModule::SwerveModule(vex::motor drive_motor, vex::motor steer_motor) : drive_motor(drive_motor), steer_motor(steer_motor) {}

void SwerveModule::drive(vex::directionType dir, double velocity, vex::velocityUnits units) {
    drive_motor.spin(dir, velocity, units);
}

void SwerveModule::spin(vex::directionType dir, double velocity, vex::velocityUnits units) {
    steer_motor.spin(dir, velocity, units);
}

double SwerveModule::rotation(vex::rotationUnits units) {
    return steer_motor.position(units);
}
} // swerve