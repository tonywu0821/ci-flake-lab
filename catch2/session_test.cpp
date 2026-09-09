#include <catch2/catch_test_macros.hpp>

#include <stdexcept>
#include <string>

#include "attempt.hpp"

TEST_CASE("rejects a token signed with the wrong key", "[session]") {
  REQUIRE(std::string("invalid signature").find("signature") != std::string::npos);
}

// An uncaught exception is reported differently from a failed assertion: there is
// no expression to expand, and the reason line is prefixed rather than indented
// under a `FAILED:` heading.
TEST_CASE("refreshes a token that is about to expire", "[session]") {
  if (is_first_attempt()) {
    throw std::runtime_error("Timeout: refresh did not complete within 5000ms");
  }
}

// Longer than the 79-character box, so Catch2 wraps it. A wrapped continuation is
// indented exactly as a SECTION is, which is the only thing distinguishing the two
// and the reason this test is here.
TEST_CASE(
    "refuses to refresh a session token whose signature was produced by a key that has since been rotated out",
    "[session]") {
  if (is_first_attempt()) {
    REQUIRE(total({1}) == 2);
  }
}

// Two levels of SECTION, so the indent actually steps twice.
TEST_CASE("refunds", "[session]") {
  SECTION("partial") {
    SECTION("leaves the remainder capturable") {
      if (is_first_attempt()) {
        REQUIRE(total({100, 200}) == 0);
      }
    }
  }
}
