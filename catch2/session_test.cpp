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

// Two levels of SECTION. The indent does not step with the level — both come out
// at two spaces — so the depth is not in the log at all.
TEST_CASE("refunds", "[session]") {
  SECTION("partial") {
    SECTION("leaves the remainder capturable") {
      if (is_first_attempt()) {
        REQUIRE(total({100, 200}) == 0);
      }
    }
  }
}

// A SECTION name too long for the box. A test case's continuation comes back to
// column zero, which is what tells it apart from a section; whether a section's
// continuation does the same, or stays at the section indent, is the one thing
// the earlier logs could not answer.
TEST_CASE("disputes", "[session]") {
  SECTION("declines to reopen a dispute that was already resolved in the merchant's favour by the acquirer") {
    if (is_first_attempt()) {
      REQUIRE(total({7}) == 8);
    }
  }
}
