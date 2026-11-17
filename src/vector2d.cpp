#include "vector2d.h"
#include <cmath>

struct Vector2D {
    double x;
    double y;

    double magnitude() {
        return std::sqrt(x*x + y*y);
    }

    double angle() {
        return std::atan2(y, x);
    }

    double angle_deg() {
        return angle() * 180 / M_PI;
    }
};