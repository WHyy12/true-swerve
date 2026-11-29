#include "swerve/swerve_module.h"
#include "util/math_utils.h"
#include "vex.h"
#include <cmath>

namespace swerve {

SwerveModule::SwerveModule(vex::motor drive_motor, vex::motor steer_motor, bool reverse) : drive_motor(drive_motor), steer_motor(steer_motor), reverse(reverse) {}

void SwerveModule::drive(vex::directionType dir, double velocity, vex::velocityUnits units) {
    drive_motor.spin(dir, reverse ? -velocity : velocity, units);
}

void SwerveModule::spin(vex::turnType dir, double velocity, vex::velocityUnits units) {
    steer_motor.spin(dir == vex::turnType::left ? vex::directionType::rev : vex::directionType::fwd, reverse ? -velocity : velocity, units);
}

void SwerveModule::spin_for(vex::turnType dir, double rotation, vex::rotationUnits units, double velocity, vex::velocityUnits v_units, bool wait) {
    spin_to_position(steer_rotation(units) + rotation, units, reverse ? -velocity : velocity, v_units, wait);
}

void SwerveModule::spin_to_position(double rotation, vex::rotationUnits units, double velocity, vex::velocityUnits v_units, bool wait) {
    double error = std::atan2(std::sin(steer_rotation(units) - rotation), std::cos(steer_rotation(units) - rotation));

    if (std::fabs(error) > (units == vex::rotationUnits::deg ? 90.0 : 0.25)) {
        rotation += units == vex::rotationUnits::deg ? 180.0 : 0.5;
        reverse = !reverse;

        error = std::atan2(std::sin(steer_rotation(units) - rotation), std::cos(steer_rotation(units) - rotation));
    }

    while (true) {
        error = std::atan2(std::sin(steer_rotation(units) - rotation), std::cos(steer_rotation(units) - rotation));

        double voltage = steer_pid.calculate(rotation, steer_motor.position(units), 0.02);
        steer_motor.spin(vex::directionType::fwd, voltage, vex::voltageUnits::volt);

        if (wait && std::fabs(error) < (units == vex::rotationUnits::deg ? 1.0 : 0.01)) {
            steer_motor.stop();
            break;
        }

        vex::wait(20, vex::msec);
    }
}

void SwerveModule::stop() {
    drive_motor.stop();
    steer_motor.stop();
}

double SwerveModule::drive_position(vex::rotationUnits units) {
    return drive_motor.position(units);
}

double SwerveModule::drive_rotation(vex::rotationUnits units) {
    if (units == vex::rotationUnits::deg) {
        return util::fmod(drive_motor.position(units), 360.0);
    } else if (units == vex::rotationUnits::rev) {
        return util::fmod(drive_motor.position(units), 1.0);
    }
    return 0.0; // Default return value if units are not recognized
}

double SwerveModule::steer_position(vex::rotationUnits units) {
    return steer_motor.position(units);
}

double SwerveModule::steer_rotation(vex::rotationUnits units) {
    if (units == vex::rotationUnits::deg) {
        return util::fmod(steer_motor.position(units), 360.0);
    } else if (units == vex::rotationUnits::rev) {
        return util::fmod(steer_motor.position(units), 1.0);
    }
    return 0.0; // Default return value if units are not recognized
}
} // swerve