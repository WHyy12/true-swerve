#include <iostream>
#include <thread>
#include <chrono>
#include "util/math_utils.h"
#include "util/pid_controller.h"

int main() {
    util::PIDController pid = util::PIDController(0.5, 0.1, 0, -0.1, 0.1, -12, 12);
    double current_pos = 0.0;
    double target = 180.0;
    auto last_time = std::chrono::steady_clock::now();

    // This simulates the PID controller for 100 time steps
    for (int i = 0; i <= 200; i++) {
        auto now = std::chrono::steady_clock::now();
        double dt = std::chrono::duration<double>(now - last_time).count();
        last_time = now;

        double power = pid.calculate(target, current_pos, dt);
        current_pos += power * 0.1; // Fake physics response
        // current_pos = util::clamp(current_pos, 0.0, target - 10); // Fake a stuck motor to see how the PID controller responds to a persistent error
        
        // Only print every 10 time steps for logging brevity.
        if (i % 5 == 0 || current_pos == target - 10) {
            std::cout << i << ", " << current_pos << ", " << power << ", " << dt << "\n";
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    return 0;
}