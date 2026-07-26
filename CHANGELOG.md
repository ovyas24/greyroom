# Changelog

All notable user-visible changes to Greyroom are documented in this file.

The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and releases use [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- Working folder-first POC for supported raster and camera RAW files.
- Non-destructive linear-sRGB exposure editing with portable, versioned
  `.greyroom.json` sidecars.
- Atomic JPEG, PNG, and TIFF export using the same adjustment implementation as
  preview, refusing original-path aliases and all existing destinations.
- Corrupt-sidecar recovery that preserves the original sidecar bytes before
  replacement.
- Automated document and image-engine behavior tests plus an optional external
  RAW-file smoke test.
- Initial Qt 6 Quick/QML application shell with a native folder picker.
- C++20 and CMake project foundation.
- Product roadmap and first-party Darkroom research.
- Development, documentation, review, changelog, and release process.
- Contributor guide, pull-request checklist, architecture decision record, and
  repeatable local build/check commands.
