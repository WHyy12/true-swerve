#include "swerve_module_group.h"
#include "swerve_module.h"
#include <vector>
#include <initializer_list>

namespace swerve {

class SwerveModuleGroup {
    double kP = 0.5; // simple P controller for steering
private:
    std::vector<swerve::SwerveModule> modules;

public:
    SwerveModuleGroup(std::initializer_list<swerve::SwerveModule> m) : modules(m) {}

    void add(const swerve::SwerveModule &m) {
        modules.push_back(m);
    }

    auto begin() { return modules.begin(); }
    auto end() { return modules.end(); }

    auto begin() const { return modules.begin(); }
    auto end() const { return modules.end(); }

    void drive(vex::directionType dir, double velocity, vex::velocityUnits units) {
        for(auto &m : modules) m.drive(dir, velocity, units);
    }

    void spin(vex::directionType dir, double velocity, vex::velocityUnits units) {
        for(auto &m : modules) m.spin(dir, velocity, units);
    }

    void spin_to_position(double rotation, vex::rotationUnits units, double velocity, vex::velocityUnits v_units, bool wait) {
        for (auto &m : modules) {
            double error = rotation - m.rotation(units);
            error = std::fmod((error + 180), 360) - 180;
            m.spin(vex::fwd, error * kP, vex::pct);
        }
    }
};
}; // swerve