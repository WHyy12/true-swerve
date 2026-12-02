#include "util/vector2d.h"
#include "util/math_utils.h"
#include <cmath>

namespace util {
    
Vector2D::Vector2D(double x, double y) : x(x), y(y) {}

double Vector2D::magnitude() {
    return std::sqrt(x*x + y*y);
}

double Vector2D::angle() {
    return std::atan2(y, x);
}

double Vector2D::angle_deg() {
    return std::atan2(y, x) * 180 / util::PI;
}
} // util