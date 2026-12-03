// swift-tools-version: 5.9
import PackageDescription

// Experimental iOS/iPadOS device build; not a production release.
let package = Package(
    name: "RomM-On-Demand",
    platforms: [.iOS(.v17)],
    products: [.library(name: "RomMOnDemand", targets: ["RomMOnDemand"])],
    targets: [
        .binaryTarget(
            name: "RomMOnDemand",
            path: "RomM-On-Demand.xcframework"
        )
    ]
)
