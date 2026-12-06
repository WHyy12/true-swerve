#pragma once

#include "util/pid_controller.h"
#include "vex.h"

namespace swerve {

/**
 * @brief Controls the drive and steering motors for one swerve module.
 */
class SwerveModule {
public:
    /**
     * @brief Whether drive and steering commands should be reversed.
     */
    bool reverse;

    /**
     * @brief Creates a swerve module from drive and steering motors.
     * @param drive_motor Motor used to drive the wheel.
     * @param steer_motor Motor used to steer the wheel.
     * @param reverse Whether drive and steering commands should be reversed.
     */
    SwerveModule(vex::motor drive_motor, vex::motor steer_motor, bool reverse);

    /**
     * @brief Spins the drive motor in the specified direction.
     * @param dir Direction in which the motor spins.
     * @param velocity Motor velocity.
     * @param units Units used for the velocity.
     */
    void drive(vex::directionType dir, double velocity, vex::velocityUnits units);

    /**
     * @brief Spins the steering motor in the specified direction.
     * @param dir Steering direction.
     * @param velocity Motor velocity.
     * @param units Units used for the velocity.
     */
    void spin(vex::turnType dir, double velocity, vex::velocityUnits units);

    /**
     * @brief Rotates the steering motor by the specified amount.
     * @param dir Steering direction.
     * @param rotation Amount to rotate.
     * @param units Units used for the rotation.
     * @param velocity Motor velocity.
     * @param v_units Units used for the velocity.
     * @param wait Whether to wait for the movement to complete.
     */
    void spin_for(vex::turnType dir, double rotation, vex::rotationUnits units, double velocity, vex::velocityUnits v_units, bool wait);

    /**
     * @brief Moves the steering motor to a target rotation.
     * @param rotation Target steering rotation.
     * @param units Units used for the rotation.
     * @param velocity Motor velocity.
     * @param v_units Units used for the velocity.
     * @param wait Whether to wait for the movement to reach the target.
     */
    void spin_to_position(double rotation, vex::rotationUnits units, double velocity, vex::velocityUnits v_units, bool wait);

    /**
     * @brief Stops the drive and steering motors.
     */
    void stop();

    /**
     * @brief Returns the drive motor's current position.
     * @param units Units used for the returned position.
     * @return The current drive motor position.
     */
    double drive_position(vex::rotationUnits units);

    /**
     * @brief Returns the drive motor's normalized rotation.
     * @param units Units used for the returned rotation.
     * @return The drive rotation wrapped to one revolution.
     */
    double drive_rotation(vex::rotationUnits units);

    /**
     * @brief Returns the steering motor's current position.
     * @param units Units used for the returned position.
     * @return The current steering motor position.
     */
    double steer_position(vex::rotationUnits units);

    /**
     * @brief Returns the steering motor's normalized rotation.
     * @param units Units used for the returned rotation.
     * @return The steering rotation wrapped to one revolution.
     */
    double steer_rotation(vex::rotationUnits units);

private:
    vex::motor drive_motor;
    vex::motor steer_motor;

    util::PIDController drive_pid = util::PIDController(0.5, 0.1, 0, -0.1, 0.1, -12, 12);
    util::PIDController steer_pid = util::PIDController(0.5, 0.1, 0, -0.1, 0.1, -12, 12);
};
} // swerve