#pragma once

namespace util {
    
    double deg_to_rad(double deg);
    double rad_to_deg(double rad);
    double clamp(double val, double min, double max);
    int clamp(int val, int min, int max);
} // util