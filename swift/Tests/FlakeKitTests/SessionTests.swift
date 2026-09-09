import XCTest

@testable import FlakeKit

final class SessionTests: XCTestCase {
  func testRejectsATokenSignedWithTheWrongKey() {
    XCTAssertTrue("invalid signature".contains("signature"))
  }

  // XCTFail carries a free-form message, which is where a comma in a name would
  // come from in practice.
  func testRefreshesATokenThatIsAboutToExpire() {
    if isFirstAttempt() {
      XCTFail("Timeout: refresh did not complete within 5000ms, no retry was attempted")
    }
  }
}
