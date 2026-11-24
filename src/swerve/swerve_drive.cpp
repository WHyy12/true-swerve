#include "vex.h"
#include "swerve_module_group.h"
#include "swerve_module.h"
#include "swerve_drive.h"
#include "util/math_utils.h"
#include <cmath>

namespace swerve {

SwerveDrive::SwerveDrive(swerve::SwerveModule left_module_a, swerve::SwerveModule left_module_b, swerve::SwerveModule right_module_a, swerve::SwerveModule right_module_b, vex::gps gps, double wheelbase, double track_width)
: left_module_a(left_module_a), left_module_b(left_module_b), right_module_a(right_module_a), right_module_b(right_module_b), gps(gps), wheel_base(wheel_base), track_width(track_width) {}
    
void SwerveDrive::drive(vex::directionType dir, double velocity, vex::velocityUnits units) {
    modules.drive(dir, velocity, units);
}

void SwerveDrive::turn_to_position(double rotation, vex::rotationUnits units, double velocity, vex::velocityUnits v_units, bool wait) {
    modules.spin_to_position(rotation, units, velocity, v_units, wait);
}

void SwerveDrive::turn_heading(vex::turnType dir, double velocity, vex::velocityUnits units) {
    double current_heading = gps.heading();
    double theta = util::rad_to_deg(atan2(wheel_base, track_width));
    theta = std::fmod(std::fmod(theta, 360) + 360, 360);

    left_module_a.spin_to_position(-theta + current_heading, vex::rotationUnits::deg, velocity, units, false);
    left_module_b.spin_to_position(theta + current_heading, vex::rotationUnits::deg, velocity, units, false);
    right_module_a.spin_to_position(theta + current_heading, vex::rotationUnits::deg, velocity, units, false);
    right_module_b.spin_to_position(-theta + current_heading, vex::rotationUnits::deg, velocity, units, false);

    if (dir == vex::left) {
        left_module_a.drive(vex::directionType::rev, velocity, units);
        left_module_b.drive(vex::directionType::rev, velocity, units);
        right_module_a.drive(vex::directionType::fwd, velocity, units);
        right_module_b.drive(vex::directionType::fwd, velocity, units);
    } else if (dir == vex::right) {
        left_module_a.drive(vex::directionType::fwd, velocity, units);
        left_module_b.drive(vex::directionType::fwd, velocity, units);
        right_module_a.drive(vex::directionType::rev, velocity, units);
        right_module_b.drive(vex::directionType::rev, velocity, units);
    }
}

void SwerveDrive::move(double forward, double strafe, double turn, vex::velocityUnits units) {
    forward = util::clamp(forward / 100.0, -1.0, 1.0) + gps.orientation(vex::OrientationType::yaw, vex::rotationUnits::deg);
    strafe = util::clamp(strafe / 100.0, -1.0, 1.0) + gps.orientation(vex::OrientationType::yaw, vex::rotationUnits::deg);
    turn = util::clamp(turn / 100.0, -1.0, 1.0);
    chassis_radius = std::sqrt((wheel_base * wheel_base) + (track_width * track_width));

    a = strafe - turn * (wheel_base / chassis_radius);
    b = strafe + turn * (wheel_base / chassis_radius);
    c = forward - turn * (track_width / chassis_radius);
    d = forward + turn * (track_width / chassis_radius);

    double speeds[4] = {
        std::hypot(d, b), // Left Front
        std::hypot(d, a), // Left Back
        std::hypot(c, b), // Right Front
        std::hypot(c, a)  // Right Back
    };
    
    double angles[4] = {
        std::atan2(d, b) * 180.0 / M_PI, // Left Front
        std::atan2(d, a) * 180.0 / M_PI, // Left Back
        std::atan2(c, b) * 180.0 / M_PI, // Right Front
        std::atan2(c, a) * 180.0 / M_PI  // Right Back
    };

    double max_speed = *std::max_element(speeds, speeds + 4);
    if (max_speed > 1.0) {
        for (int i = 0; i < 4; i++) {
            speeds[i] /= max_speed;
        }
    }

    for (int i = 0; i < 4; i++) {
        swerve::SwerveModule& module = modules[i];
        module.spin_to_position(angles[i], vex::rotationUnits::deg, 100, vex::velocityUnits::pct, false);
        module.drive(vex::directionType::fwd, speeds[i] * 100, vex::velocityUnits::pct);
    }
}

void SwerveDrive::stop() {
    modules.stop();
}
} // swerve