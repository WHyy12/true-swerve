#include "vex.h"
#include "swerve_module_group.h"
#include "swerve_module.h"
#include "swerve_drive.h"

namespace swerve {

SwerveDrive::SwerveDrive( swerve::SwerveModule left_module_a, swerve::SwerveModule left_module_b, swerve::SwerveModule right_module_a, swerve::SwerveModule right_module_b) : left_module_a(left_module_a), left_module_b(left_module_b), right_module_a(right_module_a), right_module_b(right_module_b) {}
    
void SwerveDrive::drive(vex::directionType dir, double velocity, vex::velocityUnits units) {
    modules.drive(dir, velocity, units);
}

void SwerveDrive::turn_to_position(double rotation, vex::rotationUnits units, double velocity, vex::velocityUnits v_units, bool wait) {
    modules.spin_to_position(rotation, units, velocity, v_units, wait);
}
} // swerve