// swift-tools-version: 6.0
import PackageDescription

let package = Package(
  name: "FlakeKit",
  targets: [
    .target(name: "FlakeKit"),
    // One target holds both XCTest cases and swift-testing suites. `swift test`
    // runs both and writes their two very different formats into one log.
    .testTarget(name: "FlakeKitTests", dependencies: ["FlakeKit"]),
  ]
)
