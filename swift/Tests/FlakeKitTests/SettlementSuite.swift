import Testing

@testable import FlakeKit

// swift-testing, which ships with the Swift 6 toolchain. Nothing about its output
// resembles XCTest's: tests are named with a free-form string, a failure is an
// issue recorded at file:line:column with only the file's basename, and the run
// is drawn with symbols rather than words.
//
// Suites nest, but the nesting is not recoverable from the log: tests run in
// parallel, so `Suite "refunds" started` is printed after a test that is not in
// it. A test's reported name is the test's own name and nothing above it.
@Suite("settlement")
struct SettlementSuite {
  @Test("totals the basket")
  func totalsTheBasket() {
    #expect(total([1200, 800]) == 2000)
  }

  // This comment is here to be found in the log. swift-testing lifts the source
  // comments above a test into its output as `↳` lines under the failure, so
  // anything reading those lines as the error message reads this instead.
  @Test("rounds to the smallest unit", arguments: ["AUD", "JPY"])
  func roundsToTheSmallestUnit(currency: String) {
    if isFirstAttempt() && currency == "JPY" {
      Issue.record("expected no minor unit for \(currency)")
    }
  }

  @Suite("refunds")
  struct RefundSuite {
    @Test("reverses the original capture")
    func reversesTheOriginalCapture() {
      if isFirstAttempt() {
        #expect(total([4200]) == 0)
      }
    }
  }
}
