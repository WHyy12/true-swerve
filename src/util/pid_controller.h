#pragma once

namespace util {

class PIDController {
public:
    PIDController();
    PIDController(double p, double i, double d);
    PIDController(double p, double i, double d, double integral_min, double integral_max, double output_min, double output_max);

    double calculate(double setpoint, double measurement, double dt);
    void reset();
    void set_integral_limits(double min, double max);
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