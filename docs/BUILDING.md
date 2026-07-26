# Building Greyroom

## Supported development environment

The first development target is the owner's x86-64 CachyOS/Arch Linux machine.
Other distributions become supported only after their builds are exercised in
automation or by a maintainer.

## Dependencies

Install the initial application-shell dependencies on Arch/CachyOS:

```bash
sudo pacman -S --needed base-devel cmake ninja qt6-base qt6-declarative \
    qt6-imageformats kimageformats libraw
```

`qt6-imageformats` supplies additional raster encoders such as TIFF.
`kimageformats` supplies the Qt RAW image plugin, and `libraw` provides its
camera-file decoding backend. These are POC runtime dependencies; they are not
the final mature RAW-engine selection.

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

Open a folder immediately:

```bash
./build/greyroom /path/to/photos
```

## Check

```bash
./scripts/check.sh
```

The check script configures a clean build directory, compiles the project, and
runs all registered tests. It does not launch the graphical application.

To include a real camera RAW file in the image-engine test:

```bash
GREYROOM_RAW_SAMPLE=/path/to/camera-file.dng ./scripts/check.sh
```

The sample remains outside the repository. The test decodes it, renders an
exposure-adjusted preview, exports a PNG into a temporary directory, and
confirms the original bytes did not change.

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
