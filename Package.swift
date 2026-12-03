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
            url: "https://github.com/joonboi/RomM-On-Demand/releases/download/1.0.0-ios-preview.1/RomM-On-Demand.xcframework.zip",
            checksum: "17e639c12d725905558001a27fc232e6f389c36996c11bd7447e599898a0de36"
        )
    ]
)
