import Testing

@testable import FlakeKit

// swift-testing, which ships with the Swift 6 toolchain. Nothing about its output
// resembles XCTest's: tests are named with a free-form string, suites nest, a
// failure is an "issue recorded at file:line:column", and the run is drawn with
// symbols rather than words.
@Suite("settlement")
struct SettlementSuite {
  @Test("totals the basket")
  func totalsTheBasket() {
    #expect(total([1200, 800]) == 2000)
  }

  // A parameterised test runs once per argument and carries the argument in its
  // reported name, so two occurrences of one flake are two different names.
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
