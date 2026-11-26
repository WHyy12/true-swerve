#pragma once

namespace util {

class PIDController {
    private:
        double kP, kI, kD;
        double integral;
        double previous_error;
        double integral_min;
        double integral_max;
        double output_min;
        double output_max;
        bool has_previous_error;

    public:
        PIDController();
        PIDController(double p, double i, double d);

        double calculate(double setpoint, double measurement, double dt);
        void reset();
        void set_integral_limits(double min, double max);
        void set_output_limits(double min, double max);
};

} // util