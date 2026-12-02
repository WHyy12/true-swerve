#include "vex.h"
#include "cascade_lift.h"
#include "util/swerve_enums.h"

namespace lift {

CascadeLift::CascadeLift(vex::motor motor_a, vex::motor motor_b) : motor_a(motor_a), motor_b(motor_b) {}


void CascadeLift::move(util::LiftDirection direction, double velocity, vex::velocityUnits units) {
    //NOTE: The actual mechanism of the lift is still undefined and unbuilt, it may need more than one motor or move the motors different
    //For now, it is assumed the mechanism works by driving both motors in the same direction at the same velocity.
    //TODO: Check with team builders for a planned design and act on those designs.
    switch (direction) {
        case util::LiftDirection::Up:
            motor_a.spin(vex::directionType::fwd, velocity, units);
            motor_b.spin(vex::directionType::fwd, velocity, units);
            break;
        case util::LiftDirection::Down:
            motor_a.spin(vex::directionType::rev, velocity, units);
            motor_b.spin(vex::directionType::rev, velocity, units);
            break;
        default:
            break;
    }
}

void CascadeLift::stop() {
    motor_a.stop();
    motor_b.stop();
}

} // lift