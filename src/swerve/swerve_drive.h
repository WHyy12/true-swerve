#pragma once

#include "swerve_module.h"
#include "swerve_module_group.h"
#include "vex.h"

namespace swerve {

class SwerveDrive {
private:
    swerve::SwerveModule left_module_a;
    swerve::SwerveModule left_module_b;
    swerve::SwerveModule right_module_a;
    swerve::SwerveModule right_module_b;
    vex::gps gps;

    double wheel_base;
    double track_width;

    // Module groups
    swerve::SwerveModuleGroup left_modules{left_module_a, left_module_b};
    swerve::SwerveModuleGroup right_modules{right_module_a, right_module_b};
    swerve::SwerveModuleGroup modules{left_module_a, left_module_b, right_module_a, right_module_b};

public:
    SwerveDrive(swerve::SwerveModule left_module_a, swerve::SwerveModule left_module_b, swerve::SwerveModule right_module_a, swerve::SwerveModule right_module_b, vex::gps gps, double wheel_base, double track_width);
    void drive(vex::directionType dir, double velocity, vex::velocityUnits units);
    void turn_to_position(double rotation, vex::rotationUnits units, double velocity, vex::velocityUnits v_units, bool wait);
    void turn_heading(vex::turnType dir, double velocity, vex::velocityUnits units);
    void move(double forward, double strafe, double turn, vex::velocityUnits units);
    void stop();
};
} // swerve