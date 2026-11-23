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
} // swerve