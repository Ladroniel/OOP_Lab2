#include <catch2/catch_all.hpp>
#include "Binary.h"

TEST_CASE("Binary equality", "[binary]") {
    Binary a("1011");
    Binary b("1011");
    REQUIRE(a == b);
}

TEST_CASE("Binary inequality", "[binary]") {
    Binary a("1011");
    Binary b("0011");
    REQUIRE(!(a == b));
}

TEST_CASE("Invalid string throws", "[binary]") {
    REQUIRE_THROWS_AS(Binary("10a1"), std::invalid_argument);
}
