#include "swerve/swerve_module.h"
#include "util/math_utils.h"
#include "vex.h"
#include <cmath>

namespace swerve {

SwerveModule::SwerveModule(vex::motor drive_motor, vex::motor steer_motor, bool reverse) : reverse(reverse), drive_motor(drive_motor), steer_motor(steer_motor) {}

void SwerveModule::drive(vex::directionType dir, double velocity, vex::velocityUnits units) {
    drive_motor.spin(dir, reverse ? -velocity : velocity, units);
}

void SwerveModule::spin(vex::turnType dir, double velocity, vex::velocityUnits units) {
    steer_motor.spin(dir == vex::turnType::left ? vex::directionType::rev : vex::directionType::fwd, reverse ? -velocity : velocity, units);
}

void SwerveModule::spin_for(vex::turnType dir, double rotation, vex::rotationUnits units, double velocity, vex::velocityUnits v_units, bool wait) {
    spin_to_position(steer_rotation(units) + rotation, units, reverse ? -velocity : velocity, v_units, wait);
}

/*
 * TODO: Wait parameter is currently unused. To make wait usable the PID loop needs to be run in the background.
 * 
 * Two main options are creating a new thread or task inside the function, then running the pid loop,
 * or moving the PID loop into a separate task that runs continuously in the background.
 * I think the second option is preferable, but might be harder, consider second option first then fallback to first option if needed.
 */
void SwerveModule::spin_to_position(double rotation, vex::rotationUnits units, double velocity, vex::velocityUnits v_units, bool wait) {
    const double full_turn = units == vex::rotationUnits::deg ? 360.0 : 1.0;
    const double half_turn = full_turn / 2.0;
    const double quarter_turn = full_turn / 4.0;
    const double tolerance = units == vex::rotationUnits::deg ? 1.0 : 0.01;

    const auto normalize_delta = [full_turn, half_turn](double delta) {
        return util::fmod(delta + half_turn, full_turn) - half_turn;
    };

    const double current_position = steer_motor.position(units);
    const double current_rotation = util::fmod(current_position, full_turn);
    const double shortest_delta = normalize_delta(rotation - current_rotation);

    if (std::fabs(shortest_delta) > quarter_turn) {
        rotation += half_turn;
        reverse = !reverse;
    }

    // Keep the PID target on the same turn as the current motor position.
    const double target_position = current_position + normalize_delta(rotation - current_rotation);

    while (true) {
        const double position = steer_motor.position(units);
        const double error = target_position - position;
        const double voltage = util::clamp(steer_pid.calculate(target_position, position, 0.02), -12.0, 12.0);
        steer_motor.spin(vex::directionType::fwd, voltage, vex::voltageUnits::volt);

        if (std::fabs(error) < tolerance) {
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