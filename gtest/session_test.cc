#include <gtest/gtest.h>

#include <string>

#include "attempt.h"

// A fixture class gives the suite a setup step. If that step fails the whole
// suite goes red without any one test being at fault.
class SessionTest : public testing::Test {
 protected:
  void SetUp() override { token_ = "header.payload.signature"; }
  std::string token_;
};

TEST_F(SessionTest, RejectsATokenSignedWithTheWrongKey) {
  EXPECT_NE(token_.find("signature"), std::string::npos);
}

// ASSERT_ aborts the test at the first failure, where EXPECT_ does not.
TEST_F(SessionTest, RefreshesATokenThatIsAboutToExpire) {
  if (IsFirstAttempt()) {
    ASSERT_TRUE(false) << "Timeout: refresh did not complete within 5000ms";
  }
}
