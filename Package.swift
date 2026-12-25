// swift-tools-version: 6.0
import PackageDescription

let package = Package(
    name: "MH3USaveEditor",
    defaultLocalization: "zh-Hans",
    platforms: [
        .macOS(.v15),
    ],
    products: [
        .executable(name: "MH3USaveEditor", targets: ["MH3UApp"]),
    ],
    targets: [
        .target(
            name: "MH3UCore",
            path: "app/MH3U Save Editor/MH3U Save Editor",
            exclude: ["main.cpp"],
            sources: ["mh3u_ds.cpp", "mh3u_se.cpp"],
            publicHeadersPath: ".",
            cxxSettings: [
                .headerSearchPath("."),
                .unsafeFlags(["-std=c++17", "-UDEBUG"]),
            ]
        ),
        .target(
            name: "MH3UCoreBridge",
            dependencies: ["MH3UCore"],
            path: "app/macos/Sources/MH3UCoreBridge",
            publicHeadersPath: "include",
            cxxSettings: [
                .headerSearchPath("../../../../MH3U Save Editor/MH3U Save Editor"),
                .unsafeFlags(["-std=c++17", "-fobjc-arc"]),
            ]
        ),
        .executableTarget(
            name: "MH3UApp",
            dependencies: ["MH3UCoreBridge"],
            path: "app/macos/Sources/MH3UApp"
        ),
    ],
    swiftLanguageModes: [.v5]
)
