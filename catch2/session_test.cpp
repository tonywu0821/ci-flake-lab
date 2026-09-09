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
