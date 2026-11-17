/*----------------------------------------------------------------------------*/
/*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       Daniel Barrios, Richard Harris                            */
/*    Created:      11/15/2026, 9:55:20 PM                                    */
/*    Description:  V5 project                                                */
/*                                                                            */
/*----------------------------------------------------------------------------*/
#include "vex.h"
#include "vector2d.h"

vex::brain Brain = vex::brain();

vex::controller con = vex::controller(vex::primary);
vex::aivision ai = vex::aivision(vex::PORT9);
vex::rotation rot = vex::rotation(vex::PORT10);

vex::motor left_motor_a = vex::motor(vex::PORT1);
vex::motor left_motor_b = vex::motor(vex::PORT2);
vex::motor right_motor_a = vex::motor(vex::PORT3);
vex::motor right_motor_b = vex::motor(vex::PORT4);
vex::motor left_steer_motor_a = vex::motor(vex::PORT5);
vex::motor left_steer_motor_b = vex::motor(vex::PORT6);
vex::motor right_steer_motor_a = vex::motor(vex::PORT7);
vex::motor right_steer_motor_b = vex::motor(vex::PORT8);

int main() {
    while(1) {
        
        
        vex::this_thread::sleep_for(10);
    }
}
