#pragma once

namespace util {

// M_PI is known to be non-standard and may not be defined by all compilers, so this is a portable replacement.
constexpr double PI = 3.141592653589793;
    
double deg_to_rad(double deg);
double rad_to_deg(double rad);
double clamp(double val, double min, double max);
int clamp(int val, int min, int max);
int mod(int dividend, int divisor);
double fmod(double dividend, double divisor);
} // util