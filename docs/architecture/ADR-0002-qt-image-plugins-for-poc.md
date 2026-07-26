# ADR-0002: Qt image plugins for the workflow POC

- **Status:** Accepted for POC; expected to be superseded for RAW development
- **Date:** 2026-07-26

## Context

The first usable proof must validate Greyroom's file, edit, preview, sidecar,
and export boundaries without first completing a large integration with an
unstable internal RAW engine API.

The owner's system already provides KDE `kimageformats` 6.28.0 and LibRaw
0.22.2. The `kimg_raw` Qt plugin exposes common camera formats through
`QImageReader`. LibRaw describes its built-in conversion as basic and outside
its production-quality rendering focus, so this path cannot satisfy Greyroom's
final quality target.

## Decision

- Implement the Greyroom-owned `ImageEngine` boundary with `QImageReader` and
  `QImageWriter` for the POC.
- Discover supported input formats from installed Qt image plugins rather than
  maintaining a hard-coded camera-extension list.
- Apply exposure once in Greyroom-owned code after converting to sRGB and
  linearizing each channel. Preview and export call that same implementation.
- Encode to a same-directory temporary file and publish it with an atomic
  no-clobber link. Refuse source aliases and all existing destinations.
- Keep all Qt and LibRaw-specific behavior behind `ImageEngine`; no LibRaw
  types appear in application, QML, document, or test interfaces.
- Continue the RawTherapee `rtengine` evaluation before claiming production RAW
  development quality.

## Dependency due diligence

- **KDE kimageformats:** provides the optional RAW `QImage` plugin; the
  installed package reports LGPL-2.0-only/LGPL-3.0-only.
- **LibRaw:** provides camera decoding for the plugin; the installed package
  reports CDDL-1.0/LGPL-2.1-only.
- **Qt Image Formats:** supplies additional raster plugins and reports
  GPL-3.0-only/LGPL-3.0-only options.

These licenses are compatible with Greyroom's GPL-3.0-or-later distribution
model for this dynamically linked POC. Packaging must retain dependency license
notices and comply with the selected library terms.

Maintenance and availability evidence:

- <https://github.com/KDE/kimageformats>
- <https://github.com/LibRaw/LibRaw>
- Arch/CachyOS system packages were installed and exercised on 2026-07-26.

## Consequences

### Positive

- A real camera RAW file follows the same open/edit/preview/export flow as PNG.
- The processing boundary can be exercised now with no vendored dependency.
- Preview decoding and final export run away from the QML UI thread.
- Tests remain independent of private KDE and LibRaw types.

### Negative

- RAW appearance and camera coverage depend on the host plugin versions.
- LibRaw's basic conversion is not comparable to RawTherapee or darktable.
- The POC keeps only the currently selected decoded image in memory and has no
  thumbnail or multi-image cache.
- Only sRGB output and one exposure adjustment are implemented.

## Supersession criteria

Replace this POC renderer after a mature engine adapter demonstrates better
quality, acceptable interactive latency, deterministic preview/export parity,
build reproducibility, camera coverage for the owner's files, and compatible
licensing. `EditDocument` and `ImageEngine` callers should not need to change.
