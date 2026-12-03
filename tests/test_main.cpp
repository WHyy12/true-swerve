#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "util/math_utils.h"

TEST_CASE("Python-like modulo function") {
    CHECK(util::mod(-10, 360) == 350);
    CHECK(util::mod(10, 360) == 10);
    CHECK(util::mod(-370, 360) == 350);
    CHECK(util::mod(370, 360) == 10);
}