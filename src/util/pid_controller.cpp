#include "util/pid_controller.h"
#include "util/math_utils.h"

namespace util {

PIDController::PIDController()
    : kP(0), kI(0), kD(0),
      integral(0), previous_error(0),
      integral_min(-1e9), integral_max(1e9),
      output_min(-1e9), output_max(1e9),
      has_previous_error(false) {}

PIDController::PIDController(double p, double i, double d)
    : kP(p), kI(i), kD(d),
      integral(0), previous_error(0),
      integral_min(-1e9), integral_max(1e9),
      output_min(-1e9), output_max(1e9),
      has_previous_error(false) {}

PIDController::PIDController(double p, double i, double d, double integral_min, double integral_max, double output_min, double output_max)
    : kP(p), kI(i), kD(d),
      integral(0), previous_error(0),
      integral_min(integral_min), integral_max(integral_max),
      output_min(output_min), output_max(output_max),
      has_previous_error(false) {}

double PIDController::calculate(double setpoint, double measurement, double dt) {
    double error = setpoint - measurement;

    if (dt <= 0) {
        return clamp(kP * error, output_min, output_max);
    }

    integral += error * dt;
    integral = clamp(integral, integral_min, integral_max);

    double derivative = 0;
    if (has_previous_error) {
        derivative = (error - previous_error) / dt;
    }

    previous_error = error;
    has_previous_error = true;

    double output = (kP * error) + (kI * integral) + (kD * derivative);
    return clamp(output, output_min, output_max);
}

void PIDController::reset() {
    integral = 0;
    previous_error = 0;
    has_previous_error = false;
}

void PIDController::set_integral_limits(double min, double max) {
    integral_min = min;
    integral_max = max;
    integral = clamp(integral, integral_min, integral_max);
}

void PIDController::set_output_limits(double min, double max) {
    output_min = min;
    output_max = max;
}

} // util