#pragma once

namespace util {

/**
 * @brief Portable replacement for the non-standard M_PI constant.
 */
constexpr double PI = 3.141592653589793;

/**
 * @brief Converts an angle from degrees to radians.
 * @param deg Angle in degrees.
 * @return The angle in radians.
 */
double deg_to_rad(double deg);

/**
 * @brief Converts an angle from radians to degrees.
 * @param rad Angle in radians.
 * @return The angle in degrees.
 */
double rad_to_deg(double rad);

/**
 * @brief Clamps a floating-point value to an inclusive range.
 * @param val Value to clamp.
 * @param min Minimum allowed value.
 * @param max Maximum allowed value.
 * @return The clamped value.
 */
double clamp(double val, double min, double max);

/**
 * @brief Clamps an integer value to an inclusive range.
 * @param val Value to clamp.
 * @param min Minimum allowed value.
 * @param max Maximum allowed value.
 * @return The clamped value.
 */
int clamp(int val, int min, int max);

/**
 * @brief Returns a non-negative remainder for a positive divisor.
 * @param dividend Value to divide.
 * @param divisor Divisor used to calculate the remainder.
 * @return The remainder, normalized to the divisor's range.
 */
int mod(int dividend, int divisor);

/**
 * @brief Returns a floating-point remainder for a positive divisor.
 * @param dividend Value to divide.
 * @param divisor Divisor used to calculate the remainder.
 * @return The remainder, normalized to the divisor's range.
 */
double fmod(double dividend, double divisor);
} // util