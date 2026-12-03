#pragma once

#include "swerve_module.h"
#include "swerve/swerve_module_group.h"
#include "vex.h"

namespace swerve {

/**
 * @brief Coordinates the four modules of a swerve drive.
 */
class SwerveDrive {
public:
    /**
     * @brief Creates a swerve drive from four modules and a GPS sensor.
     * @param left_module_a Front or primary module on the left side.
     * @param left_module_b Secondary module on the left side.
     * @param right_module_a Front or primary module on the right side.
     * @param right_module_b Secondary module on the right side.
     * @param gps GPS sensor used for heading-based turns.
     * @param wheel_base Distance between the front and rear module positions.
     * @param track_width Distance between the left and right module positions.
     */
    SwerveDrive(swerve::SwerveModule left_module_a, swerve::SwerveModule left_module_b, swerve::SwerveModule right_module_a, swerve::SwerveModule right_module_b, vex::gps gps, double wheel_base, double track_width);

    /**
     * @brief Drives all modules in the specified direction.
     * @param dir Direction in which the drive motors spin.
     * @param velocity Drive motor velocity.
     * @param units Units used for the velocity.
     */
    void drive(vex::directionType dir, double velocity, vex::velocityUnits units);

    /**
     * @brief Turns all modules to the requested steering position.
     * @param rotation Target steering rotation.
     * @param units Units used for the rotation.
     * @param velocity Steering velocity.
     * @param v_units Units used for the velocity.
     * @param wait Whether to wait for the modules to reach the target.
     */
    void turn_to_position(double rotation, vex::rotationUnits units, double velocity, vex::velocityUnits v_units, bool wait);

    /**
     * @brief Rotates the chassis in place in the specified direction.
     * @param dir Direction of rotation.
     * @param velocity Drive motor velocity.
     * @param units Units used for the velocity.
     * @details Uses the GPS heading and the configured wheel geometry to
     * position the modules before driving them around the chassis center.
     */
    void turn_heading(vex::turnType dir, double velocity, vex::velocityUnits units);

    /**
     * @brief Moves the chassis using forward, strafe, and turn inputs.
     * @param forward Forward or reverse input, expressed as a percentage.
     * @param strafe Left or right input, expressed as a percentage.
     * @param turn Rotation input, expressed as a percentage.
     * @details Inputs are clamped to the range [-100, 100] before module
     * speeds and steering angles are calculated.
     */
    void move(double forward, double strafe, double turn);

    /**
     * @brief Stops all drive and steering motors.
     */
    void stop();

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
};
} // swerve