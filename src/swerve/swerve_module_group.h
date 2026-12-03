#pragma once

#include "swerve/swerve_module.h"
#include "vex.h"
#include <vector>
#include <initializer_list>

namespace swerve {

/**
 * @brief Applies swerve commands to a collection of modules.
 */
class SwerveModuleGroup {
public:
    /**
     * @brief Iterator over the modules in the group.
     */
    using iterator = std::vector<swerve::SwerveModule>::iterator;

    /**
     * @brief Read-only iterator over the modules in the group.
     */
    using const_iterator = std::vector<swerve::SwerveModule>::const_iterator;

    /**
     * @brief Creates a module group from an initializer list.
     * @param m Modules to include in the group.
     */
    SwerveModuleGroup(std::initializer_list<swerve::SwerveModule> m);

    /**
     * @brief Adds a module to the group.
     * @param m Module to add.
     */
    void add(const swerve::SwerveModule &m);

    /**
     * @brief Returns an iterator to the first module.
     */
    iterator begin();

    /**
     * @brief Returns an iterator past the last module.
     */
    iterator end();

    /**
     * @brief Returns a read-only iterator to the first module.
     */
    const_iterator begin() const;

    /**
     * @brief Returns a read-only iterator past the last module.
     */
    const_iterator end() const;

    /**
     * @brief Drives every module in the specified direction.
     * @param dir Direction in which the drive motors spin.
     * @param velocity Drive motor velocity.
     * @param units Units used for the velocity.
     */
    void drive(vex::directionType dir, double velocity, vex::velocityUnits units);

    /**
     * @brief Spins the steering motor of every module.
     * @param dir Steering direction.
     * @param velocity Steering motor velocity.
     * @param units Units used for the velocity.
     */
    void spin(vex::turnType dir, double velocity, vex::velocityUnits units);

    /**
     * @brief Moves every module to the requested steering position.
     * @param rotation Target steering rotation.
     * @param units Units used for the rotation.
     * @param velocity Steering motor velocity.
     * @param v_units Units used for the velocity.
     * @param wait Whether to wait for the modules to reach the target.
     */
    void spin_to_position(double rotation, vex::rotationUnits units, double velocity, vex::velocityUnits v_units, bool wait);

    /**
     * @brief Stops every module in the group.
     */
    void stop();

    /**
     * @brief Returns the module at the specified index.
     * @param index Zero-based module index.
     * @return Reference to the selected module.
     */
    swerve::SwerveModule& operator[](size_t index);

    /**
     * @brief Returns the module at the specified index.
     * @param index Zero-based module index.
     * @return Read-only reference to the selected module.
     */
    const swerve::SwerveModule& operator[](size_t index) const;

private:
    std::vector<swerve::SwerveModule> modules;
};
} // swerve