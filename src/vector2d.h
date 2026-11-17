#pragma once

namespace vector2d {

struct Vector2D {
    double x;
    double y;

    double magnitude();
    double angle();
};

};