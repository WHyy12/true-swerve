#pragma once

#include "swerve_module.h"
#include <vector>
#include <initializer_list>

namespace swerve {

class SwerveModuleGroup {
private:
    std::vector<swerve::SwerveModule> modules;
public:
    SwerveModuleGroup(std::initializer_list<swerve::SwerveModule> m);
    void drive(vex::directionType dir, double velocity, vex::velocityUnits units);
    void spin(vex::directionType dir, double velocity, vex::velocityUnits units);
};

}