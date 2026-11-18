#include "vex.h"
#include "swerve_module_group.h"
#include "swerve_module.h"
#include <cmath>

namespace swerve {

class SwerveDrive {
private:
    swerve::SwerveModule left_module_a;
    swerve::SwerveModule left_module_b;
    swerve::SwerveModule right_module_a;
    swerve::SwerveModule right_module_b;

    // Module groups
    swerve::SwerveModuleGroup left_modules{left_module_a, left_module_b};
    swerve::SwerveModuleGroup right_modules{right_module_a, right_module_b};
    swerve::SwerveModuleGroup modules{left_module_a, left_module_b, right_module_a, right_module_b};

    double kP = 0.5; // simple P controller for steering

    bool reverse = false;

public:
    SwerveDrive( swerve::SwerveModule left_module_a, swerve::SwerveModule left_module_b, swerve::SwerveModule right_module_a, swerve::SwerveModule right_module_b) : left_module_a(left_module_a), left_module_b(left_module_b), right_module_a(right_module_a), right_module_b(right_module_b) {}
    
    void drive(vex::directionType dir, double velocity, vex::velocityUnits units) {
        modules.drive(dir, velocity, units);
    }

    void turn_to_position(double rotation, vex::rotationUnits units, double velocity, vex::velocityUnits v_units, bool wait) {
        modules.spin_to_position(rotation, units, velocity, v_units, wait);
    }
};
} // swerve