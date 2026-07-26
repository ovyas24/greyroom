# POC edit/export verification — 2026-07-26

## Scope

Verification of the workflow defined in
`docs/specs/poc-edit-export.md`: folder-first selection, versioned
non-destructive edits, one exposure adjustment, shared preview/export
processing, real RAW decoding, and original-file protection.

## Environment

- x86-64 CachyOS/Arch Linux
- GCC 16.1.1
- Qt 6.11.1
- KDE kimageformats 6.28.0
- LibRaw 0.22.2
- CMake 4.4.0 and Ninja 1.13.0 from the isolated temporary build environment

## Generated-fixture tests

The `edit_document` test verifies:

- Version 1 sidecar serialization and reload
- Semantic validation of persisted and in-memory edit recipes
- Exposure persistence
- Atomic sidecar save
- Original bytes remain unchanged
- Corrupt sidecars open with default edits
- Corrupt bytes are preserved at `.greyroom.json.corrupt` before replacement
- A second corrupt sidecar is not replaced when a prior backup already exists

The `image_engine` test verifies:

- Content-based discovery accepts a readable image with an unknown extension
  and rejects unreadable bytes with a familiar image extension
- A known +1 EV worked example in linearized sRGB
- Preview and PNG export produce matching adjusted pixels
- Original bytes remain unchanged
- Export refuses a symlink that resolves to the original
- Export refuses to replace any other existing image
- Atomic publication refuses a dangling destination link, covering a
  directory entry that `QFileInfo::exists()` does not report
- A failed open clears prior decoded state
- Non-finite exposure recipes are rejected before rendering or export
- An undecodable camera-suffixed file reports a decode error, keeps its bytes,
  and produces no export

## Full repository check

```bash
PATH=/tmp/greyroom-build-tools/bin:$PATH \
GREYROOM_BUILD_DIR=/tmp/greyroom-poc-verification-final \
GREYROOM_RAW_SAMPLE=/tmp/greyroom-pixel2xl-sample.dng \
./scripts/check.sh
```

Result: the clean warning-as-error build completed and both CTest targets
passed, including the configured DNG run. Total CTest time was approximately
7.4 seconds.

## Real RAW test

The external sample was the CC0 Google Pixel 2 XL DNG from the
raw.pixls.us camera-file corpus:

- Source:
  <https://raw.pixls.us/data/Google/Pixel%202%20XL/IMG_20180109_080629.dng>
- SHA-256:
  `5541093a369f0487fef92bcd1f5fef1be6e4e3cec2aa4d52ad38d2211f3309d7`
- Size: approximately 24 MB

The optional test:

```bash
GREYROOM_RAW_SAMPLE=/tmp/greyroom-pixel2xl-sample.dng \
    /tmp/greyroom-poc-verification-final/image_engine_test \
    opensConfiguredRawSample
```

Result: the LibRaw-backed Qt plugin decoded the DNG, Greyroom rendered a
640×480-bounded +0.5 EV preview, exported a full PNG, and confirmed the DNG
bytes remained unchanged. The preview-only run completed in approximately
0.6 seconds; the full decode/export verification completed in approximately
4.9 seconds on this machine.

## Application smoke test

A temporary folder containing the public DNG and a generated PNG was passed as
the startup folder:

```bash
timeout 7 env \
  QT_QPA_PLATFORM=offscreen \
  QT_QUICK_BACKEND=software \
  /tmp/greyroom-poc-verification-final/greyroom /tmp/<sample-folder>
```

Result: the background folder probe discovered the files, created the RAW
preview request, and kept its QML window/event loop alive for the seven-second
interval without warnings. Folder changes carry a revision so a completed
older scan cannot replace the results for a newer folder.

## Honest limitations

- The shell has not received owner visual acceptance on the real desktop.
- Only exposure is editable.
- The RAW result is LibRaw's basic conversion, not a mature scene-referred
  photographic pipeline.
- Only the current decoded image is cached; no thumbnail or multi-image cache
  exists.
- One public DNG does not establish compatibility with the owner's cameras.
- Monitor ICC handling, output-profile choice, lens correction, highlight
  recovery, denoise, crop processing, undo/redo, and packaging remain pending.
