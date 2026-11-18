#include "swerve_module.h"
#include "vex.h"

namespace swerve {

class SwerveModule {
private:
    vex::motor drive_motor;
    vex::motor steer_motor;

public:
    SwerveModule(vex::motor d, vex::motor s) : drive_motor(d), steer_motor(s) {}

    void drive(vex::directionType dir, double velocity, vex::velocityUnits units) {
        drive_motor.spin(dir, velocity, units);
    }

    void spin(vex::directionType dir, double velocity, vex::velocityUnits units) {
        steer_motor.spin(dir, velocity, units);
    }

    double rotation(vex::rotationUnits units) {
        return steer_motor.position(units);
    }
};
} // swerve