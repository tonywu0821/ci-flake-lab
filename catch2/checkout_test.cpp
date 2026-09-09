#include <catch2/catch_test_macros.hpp>

#include "attempt.hpp"

// Catch2 names a test with a free-form string rather than an identifier, and
// prints it on its own line inside a box of dashes. The box is a fixed width, so
// a long name wraps instead of being padded — the opposite of playwright, which
// pads a short name out to the terminal width.
TEST_CASE("totals the basket", "[checkout]") { REQUIRE(total({1200, 800}) == 2000); }

TEST_CASE("applies a discount before tax, and rounds half up", "[checkout]") {
  if (is_first_attempt()) {
    REQUIRE(total({4200}) == 3800);
  }
}

// SECTIONs nest, and a failure inside one is printed under both the test case
// name and the section name, each in its own box. Only the leaf is the test.
TEST_CASE("settlement", "[checkout]") {
  SECTION("rounds to the smallest unit") { REQUIRE(total({100, 1}) == 101); }
  SECTION("rejects a currency with no minor unit") {
    if (is_first_attempt()) {
      REQUIRE(total({100}) == 0);
    }
  }
}
