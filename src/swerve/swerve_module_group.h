#pragma once

#include "swerve/swerve_module.h"
#include "vex.h"
#include <vector>
#include <initializer_list>

namespace swerve {

class SwerveModuleGroup {
private:
    std::vector<swerve::SwerveModule> modules;
    
public:
    using iterator = std::vector<swerve::SwerveModule>::iterator;
    using const_iterator = std::vector<swerve::SwerveModule>::const_iterator;

    SwerveModuleGroup(std::initializer_list<swerve::SwerveModule> m);
    void add(const swerve::SwerveModule &m);
    iterator begin();
    iterator end();
    const_iterator begin() const;
    const_iterator end() const;
    void drive(vex::directionType dir, double velocity, vex::velocityUnits units);
    void spin(vex::directionType dir, double velocity, vex::velocityUnits units);
    void spin_to_position(double rotation, vex::rotationUnits units, double velocity, vex::velocityUnits v_units, bool wait);
    void stop();
    swerve::SwerveModule& operator[](size_t index);
    const swerve::SwerveModule& operator[](size_t index) const;
};
} // swerve