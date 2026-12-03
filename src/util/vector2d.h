#pragma once

namespace util {

/**
 * @brief Represents a two-dimensional vector.
 */
struct Vector2D {
public:
    /**
     * @brief Horizontal component of the vector.
     */
    double x;

    /**
     * @brief Vertical component of the vector.
     */
    double y;

    /**
     * @brief Creates a vector from its horizontal and vertical components.
     * @param x Horizontal component.
     * @param y Vertical component.
     */
    Vector2D(double x, double y);

    /**
     * @brief Returns the vector magnitude.
     * @return The Euclidean length of the vector.
     */
    double magnitude();

    /**
     * @brief Returns the vector angle in radians.
     * @return The angle measured counterclockwise from the positive x-axis.
     */
    double angle();

    /**
     * @brief Returns the vector angle in degrees.
     * @return The angle measured counterclockwise from the positive x-axis.
     */
    double angle_deg();
};
} // util