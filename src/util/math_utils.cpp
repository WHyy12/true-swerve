#include <cmath>

namespace util {
    
double deg_to_rad(double deg) {
    return deg * 3.141592653589793 / 180.0;
}

double rad_to_deg(double rad) {
    return rad * 180.0 / 3.141592653589793;
}

double clamp(double val, double min, double max) {
    return val < min ? min : (val > max ? max : val);
}

int clamp(int val, int min, int max) {
    return val < min ? min : (val > max ? max : val);
}

// These modulo functions return a non-negative remainder for positive divisors. 
// Works well for wrapping angles into a range such as [0, 360).
int mod(int dividend, int divisor) {
    int rem = dividend % divisor;
    if ((rem != 0) && ((rem < 0) != (divisor < 0))) {
        rem += divisor;
    }
    return rem;
}

double fmod(double dividend, double divisor) {
    return dividend - divisor * std::floor(dividend / divisor);
}
} // util