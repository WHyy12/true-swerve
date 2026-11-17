#include "swerve_module_group.h"
#include "swerve_module.h"
#include <vector>
#include <initializer_list>

class SwerveModuleGroup {
private:
    std::vector<swerve::SwerveModule> modules;
public:
    SwerveModuleGroup(std::initializer_list<swerve::SwerveModule> m) : modules(m) {}

    void drive(vex::directionType dir, double velocity, vex::velocityUnits units) {
        for(auto &m : modules) m.drive(dir, velocity, units);
    }

    void spin(vex::directionType dir, double velocity, vex::velocityUnits units) {
        for(auto &m : modules) m.spin(dir, velocity, units);
    }
};