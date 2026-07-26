# Building Greyroom

## Supported development environment

The first development target is the owner's x86-64 CachyOS/Arch Linux machine.
Other distributions become supported only after their builds are exercised in
automation or by a maintainer.

## Dependencies

Install the initial application-shell dependencies on Arch/CachyOS:

```bash
sudo pacman -S --needed base-devel cmake ninja qt6-base qt6-declarative
```

The RAW-engine spike will add dependencies separately after the engine choice
has been validated. Do not install or vendor the full RawTherapee dependency
tree merely to satisfy the application-shell build.

## Configure

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
```

## Build

```bash
cmake --build build
```

## Run

```bash
./build/greyroom
```

## Check

```bash
./scripts/check.sh
```

The check script configures a clean build directory, compiles the project, and
runs all registered tests. It does not launch the graphical application.

Completed verification runs are recorded under `docs/verification/`. These
records describe the exact environment and results; the commands are
repeatable, but dependency pinning and distributable reproducible builds are a
later packaging milestone.

## Release build

```bash
cmake -S . -B build-release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
```

Packaging is intentionally deferred until folder portals, removable-drive
behavior, color profiles, and GPU rendering have been verified.
