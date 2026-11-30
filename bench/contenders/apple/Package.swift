// swift-tools-version: 5.10
import PackageDescription
let package = Package(
    name: "HEManAppleComparison",
    platforms: [.macOS(.v14)],
    products: [.executable(name: "apple_compare", targets: ["AppleCompare"])],
    dependencies: [.package(path: "../../../third_party/swift-he")],
    targets: [.executableTarget(
        name: "AppleCompare",
        dependencies: [.product(name: "HomomorphicEncryption", package: "swift-he")],
        swiftSettings: [.unsafeFlags(["-cross-module-optimization"], .when(configuration: .release))]
    )]
)
