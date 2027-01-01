# Qt Grid Strategy — Advanced Programming Coursework

[![CI](https://github.com/hasti-esmailzade/ap_project/actions/workflows/ci.yml/badge.svg)](https://github.com/hasti-esmailzade/ap_project/actions/workflows/ci.yml)

A C++17/Qt Widgets coursework prototype with separate grid views, drag-and-drop entities, timers, resource counters, combat objects and local account screens. This repository preserves the student's source and uses original geometric placeholder graphics instead of unavailable or unlicensed visual assets.

## Build

Requires Qt 6 Widgets, the SVG image-format plugin, qmake and a C++17 compiler. Open the **root** `ap_project.pro` in Qt Creator, or:

```sh
mkdir build && cd build
qmake ../ap_project.pro
make -j4
# Linux:
./GridCoursework
# macOS:
./GridCoursework.app/Contents/MacOS/GridCoursework
```

The root is the maintained build target. The nested `plantsvz/` directory is a historical, incomplete iteration preserved for reference; its missing gameplay sources are not part of the root build.

## Tests

Run the executable with `--smoke-test` (optionally set `QT_QPA_PLATFORM=offscreen`). The test decodes all 19 embedded image aliases, checks grid bounds and occupancy, entity damage and profile records, and tests signup plus rejection of incorrect credentials and successful login using an isolated temporary account store. It opens the main menu and both grid views and runs their event loop.

Validated on macOS with Qt 6.7.1, C++17, clang, and Qt resource/UI/meta-object generators. The executable compiled and the offscreen smoke test passed. ### Local two-player mode

Choose Start from the menu, or run the executable with `--local` to open the local session directly. The two panes share the same authoritative graphics scene: the left player controls defender cards and the right player controls attacker cards. Each has a separate resource counter; invalid placements and insufficient funds are rejected. A round is 3:30 (following the earlier prototype timer): an attacker reaching the left boundary wins, otherwise the defender wins when time expires. New round resets both roles and the board.

Run `--interaction-test` for 37 automated checks using real Qt mouse events, including all 12 cards, exact costs, invalid placement, occupied cells, insufficient funds, role isolation, resource collection and actual timer expiry, damage and projectiles, mine and row attacks, cleanup after 50 cancelled drags, both round outcomes, frozen end state, restart, and the real menu start action. All 37 passed on macOS with Qt 6.7.1 and clang. Both outcome paths were exercised using accelerated test durations; a full 210-second human-played match was not performed. Tests are local/offscreen, not remote or networked. This is coursework, not a production release.

## Local account data

Account data is stored in a local ignored file (`UsersInfo.txt`). The legacy MD4 digest was replaced with SHA-256 for the demo; old MD4 records need resetting or recreation. This prototype does not implement production-grade authentication, password storage or identity verification. Use fictitious test credentials only.
