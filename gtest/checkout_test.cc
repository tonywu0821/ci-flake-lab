#include <gtest/gtest.h>

#include <string>

#include "attempt.h"

TEST(CheckoutTest, TotalsTheBasket) { EXPECT_EQ(Total({1200, 800}), 2000); }

TEST(CheckoutTest, AppliesADiscountBeforeTaxAndRoundsHalfUp) {
  if (IsFirstAttempt()) {
    EXPECT_EQ(Total({4200}), 3800) << "discount was applied after tax";
  }
}

// EXPECT_ keeps going after it fails, so one test can report two failures. The
// test is still one ticket.
TEST(CheckoutTest, ReportsEveryLineItem) {
  if (IsFirstAttempt()) {
    EXPECT_EQ(Total({100}), 200);
    EXPECT_EQ(Total({300}), 400);
  }
}

// A parameterised suite is named `Instantiation/Suite.Test/index`, and in the
// footer list only, gtest appends `, where GetParam() = …` to that name. The
// comma matters: GitHub's workflow-command parser splits annotation properties on
// commas, and anything reading the two lists has to agree on the name.
class CurrencyTest : public testing::TestWithParam<std::string> {};

TEST_P(CurrencyTest, RoundsToTheSmallestUnit) {
  if (IsFirstAttempt() && GetParam() == "JPY") {
    FAIL() << "expected no minor unit for " << GetParam();
  }
}

INSTANTIATE_TEST_SUITE_P(Settlement, CurrencyTest, testing::Values("AUD", "JPY"));
