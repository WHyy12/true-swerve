#pragma once

namespace util {

/**
 * @brief Computes proportional-integral-derivative control outputs.
 */
class PIDController {
public:
    /**
     * @brief Creates a PID controller with zero gains and unconstrained output.
     */
    PIDController();

    /**
     * @brief Creates a PID controller with the specified gains.
     * @param p Proportional gain.
     * @param i Integral gain.
     * @param d Derivative gain.
     */
    PIDController(double p, double i, double d);

    /**
     * @brief Creates a PID controller with gains and integral and output limits.
     * @param p Proportional gain.
     * @param i Integral gain.
     * @param d Derivative gain.
     * @param integral_min Minimum accumulated integral error.
     * @param integral_max Maximum accumulated integral error.
     * @param output_min Minimum controller output.
     * @param output_max Maximum controller output.
     */
    PIDController(double p, double i, double d, double integral_min, double integral_max, double output_min, double output_max);

    /**
     * @brief Calculates a clamped PID output for the current measurement.
     * @param setpoint Desired value.
     * @param measurement Current measured value.
     * @param dt Elapsed time since the previous calculation.
     * @return The controller output, limited to the configured output range.
     * @details Non-positive elapsed times produce a proportional-only output
     * without updating the controller's integral or derivative history.
     */
    double calculate(double setpoint, double measurement, double dt);

    /**
     * @brief Clears the accumulated integral and derivative history.
     */
    void reset();

    /**
     * @brief Sets and applies limits to the accumulated integral error.
     * @param min Minimum accumulated integral error.
     * @param max Maximum accumulated integral error.
     */
    void set_integral_limits(double min, double max);

    /**
     * @brief Sets the limits applied to the controller output.
     * @param min Minimum controller output.
     * @param max Maximum controller output.
     */
    void set_output_limits(double min, double max);

private:
    double kP, kI, kD;
    double integral;
    double previous_error;
    double integral_min;
    double integral_max;
    double output_min;
    double output_max;
    bool has_previous_error;
};

} // util