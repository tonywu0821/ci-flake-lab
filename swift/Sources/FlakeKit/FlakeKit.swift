import Foundation

/// See the jest fixture's attempt.js for why the flakiness is manufactured this way.
public func isFirstAttempt() -> Bool {
  guard let a = ProcessInfo.processInfo.environment["GITHUB_RUN_ATTEMPT"] else { return true }
  return a == "1"
}

public func total(_ items: [Int]) -> Int { items.reduce(0, +) }
