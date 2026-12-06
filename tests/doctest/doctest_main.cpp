#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "util/math_utils.h"

TEST_CASE("Math Utilities Test: Modulo") {
    CHECK(util::mod(-10, 360) == 350);
    CHECK(util::mod(10, 360) == 10);
    CHECK(util::mod(360, 360) == 0);
    CHECK(util::mod(370, 360) == 10);
    CHECK(util::mod(-370, 360) == 350);
}

TEST_CASE("Math Utilities Test: Clamp") {
    CHECK(util::clamp(5, 0, 10) == 5);
    CHECK(util::clamp(-5, 0, 10) == 0);
    CHECK(util::clamp(15, 0, 10) == 10);
}