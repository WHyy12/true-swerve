#include "swerve_module_group.h"
#include "swerve_module.h"
#include "vex.h"
#include <vector>
#include <initializer_list>
#include <cmath>

namespace swerve {

SwerveModuleGroup::SwerveModuleGroup(std::initializer_list<swerve::SwerveModule> m) : modules(m) {}

void SwerveModuleGroup::add(const swerve::SwerveModule &m) {
    modules.push_back(m);
}

using iterator = std::vector<swerve::SwerveModule>::iterator;
using const_iterator = std::vector<swerve::SwerveModule>::const_iterator;

SwerveModuleGroup::iterator SwerveModuleGroup::begin() { return modules.begin(); }
SwerveModuleGroup::iterator SwerveModuleGroup::end() { return modules.end(); }

SwerveModuleGroup::const_iterator SwerveModuleGroup::begin() const { return modules.begin(); }
SwerveModuleGroup::const_iterator SwerveModuleGroup::end() const { return modules.end(); }

void SwerveModuleGroup::drive(vex::directionType dir, double velocity, vex::velocityUnits units) {
    for(auto &m : modules) m.drive(dir, velocity, units);
}

void SwerveModuleGroup::spin(vex::directionType dir, double velocity, vex::velocityUnits units) {
    for(auto &m : modules) m.spin(dir, velocity, units);
}

void SwerveModuleGroup::spin_to_position(double rotation, vex::rotationUnits units, double velocity, vex::velocityUnits v_units, bool wait) {
    for (auto &m : modules) {
        double error = rotation - m.rotation(units);
        error = std::fmod((error + 180), 360) - 180;
        m.spin(vex::fwd, error * kP, vex::velocityUnits::pct);
    }
}
} // swerve