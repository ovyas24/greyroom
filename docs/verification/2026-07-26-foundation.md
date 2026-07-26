# Foundation verification — 2026-07-26

## Scope

Verification of the first Greyroom repository foundation and disposable Qt
application shell. This does not verify RAW development, sidecars, image
rendering, export, or Phase 0 product-kernel exit criteria.

## Acceptance criteria

- Establish a buildable C++20 and Qt Quick project on the owner's Linux PC.
- Provide a minimal application shell and folder-dialog path.
- Document build, contribution, review, changelog, and release workflows.
- Maintain an `Unreleased` changelog from the first implementation commit.
- Prepare GitHub issue and pull-request conventions without publishing,
  pushing, or creating external records.

Non-goals are image decoding, RAW processing, persistent edits, export,
packaging, and a final visual design.

## Environment

- x86-64 CachyOS/Arch Linux
- GCC 16.1.1
- Qt 6.11.1 from system packages
- CMake 4.4.0 and Ninja 1.13.0 in an isolated temporary Python environment

The host did not have CMake or Ninja installed, and unattended system package
installation was unavailable. The temporary tools changed no repository
dependencies.

## Automated check

```bash
PATH=/tmp/greyroom-build-tools/bin:$PATH \
GREYROOM_BUILD_DIR=/tmp/greyroom-build-final \
./scripts/check.sh
```

Result: configuration and warning-as-error compilation passed. CTest ran and
reported that no tests are registered. Behavior tests intentionally wait for
confirmation of the public `EditDocument` and `ImageEngine` seams.

## Startup smoke test

```bash
timeout 3 env \
  QT_QPA_PLATFORM=offscreen \
  QT_QUICK_BACKEND=software \
  /tmp/greyroom-build-final/greyroom
```

Result: `timeout` returned 124, showing that the window and event loop remained
alive for the full smoke-test interval. An earlier QML property collision was
found and fixed before this successful run.

## Manual UI note

The shell was not approved for final visual design. It exists to validate the
Qt toolchain, top-level workspace structure, and native folder-dialog path
without coupling UI state to a RAW engine. Interactive visual acceptance on the
owner's desktop remains part of the next slice's pull-request verification.

## Review

The provisional commit was reviewed against repository standards and the
product roadmap before its final amendment.

- The dependency record now states Qt's purpose, Linux validation, maintenance
  signal, and license compatibility.
- This record supplies the required bootstrap acceptance criteria and manual
  UI verification note.
- Reproducibility language now distinguishes repeatable commands from a pinned
  build environment.
- Repeated folder state and open-folder actions were consolidated in QML.
- The shell remains explicitly disposable until the Phase 0 image-engine spike
  proves the processing architecture.

The outstanding roadmap requirements are deliberate next work, not completed
claims: engine comparison, immutable originals, sidecars, preview/export
parity, one real adjustment, export recovery, and performance measurements.
