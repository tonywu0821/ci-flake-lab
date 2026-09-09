import XCTest

@testable import FlakeKit

// XCTest names a case `-[Module.Class method]` on Apple platforms and
// `Class.method` on Linux, and prints the same failure twice: once as a
// `file:line: error:` line and once as `Test Case '…' failed`.
final class CheckoutTests: XCTestCase {
  func testTotalsTheBasket() {
    XCTAssertEqual(total([1200, 800]), 2000)
  }

  func testAppliesADiscountBeforeTaxAndRoundsHalfUp() {
    if isFirstAttempt() {
      XCTAssertEqual(total([4200]), 3800, "discount was applied after tax")
    }
  }

  // The suite is reported failed as well as the case, so the same flake is
  // visible at two levels.
  func testReportsEveryLineItem() {
    if isFirstAttempt() {
      XCTAssertEqual(total([100]), 200)
      XCTAssertEqual(total([300]), 400)
    }
  }
}
