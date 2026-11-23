#pragma once

namespace util {
    
struct Vector2D {
public:
    double x;
    double y;

    Vector2D(double x, double y);
    double magnitude();
    double angle();
    double angle_deg();
};
} // util