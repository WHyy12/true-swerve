/*----------------------------------------------------------------------------*/
/*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       Daniel Barrios, Richard Harris                            */
/*    Created:      11/15/2026, 9:55:20 PM                                    */
/*    Description:  V5 project                                                */
/*                                                                            */
/*----------------------------------------------------------------------------*/
#include "vex.h"
#include "util/vector2d.h"
#include "swerve/swerve_drive.h"
#include "swerve/swerve_module.h"
#include "swerve/swerve_module_group.h"

vex::brain brain = vex::brain();

vex::controller controller = vex::controller(vex::primary);
vex::aivision aivision = vex::aivision(vex::PORT9);

vex::motor left_motor_a = vex::motor(vex::PORT1);
vex::motor left_motor_b = vex::motor(vex::PORT2);
vex::motor right_motor_a = vex::motor(vex::PORT3);
vex::motor right_motor_b = vex::motor(vex::PORT4);
vex::motor left_steer_motor_a = vex::motor(vex::PORT5);
vex::motor left_steer_motor_b = vex::motor(vex::PORT6);
vex::motor right_steer_motor_a = vex::motor(vex::PORT7);
vex::motor right_steer_motor_b = vex::motor(vex::PORT8);

swerve::SwerveModule left_module_a = swerve::SwerveModule(left_motor_a, left_steer_motor_a, false);
swerve::SwerveModule left_module_b = swerve::SwerveModule(left_motor_b, left_steer_motor_b, false);
swerve::SwerveModule right_module_a = swerve::SwerveModule(right_motor_a, right_steer_motor_a, false);
swerve::SwerveModule right_module_b = swerve::SwerveModule(right_motor_b, right_steer_motor_b, false);

vex::gps gps = vex::gps(vex::PORT11);

swerve::SwerveDrive drive = swerve::SwerveDrive(left_module_a, left_module_b, right_module_a, right_module_b, gps, 10, 10);

vex::competition comp = vex::competition();

void drivercontrol() {
    while (true) {
        double left_x = controller.Axis4.position();
        double left_y = controller.Axis3.position();
        double right_x = controller.Axis1.position();
        double right_y = controller.Axis2.position();

        util::Vector2D left_vec = util::Vector2D(left_x, left_y);
        util::Vector2D right_vec = util::Vector2D(right_x, right_y);

        // Checks if the controller joystick is a deadzone
        if (left_vec.magnitude() > 10) {
            drive.drive(vex::directionType::fwd, left_vec.magnitude(), vex::velocityUnits::pct);
            drive.turn_to_position(left_vec.angle_deg(), vex::rotationUnits::deg, 100, vex::velocityUnits::pct, false);
        }

        if (right_vec.magnitude() > 10) {
            drive.turn_heading(vex::right, right_x, vex::velocityUnits::pct);
        }
        
        vex::wait(20, vex::msec);
    }
}

void autonomous() {}

int main() {
    comp.autonomous(autonomous);
    comp.drivercontrol(drivercontrol);
}