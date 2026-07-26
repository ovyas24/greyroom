# POC: non-destructive open, edit, and export

## Outcome

Prove one complete local workflow on the owner's Linux PC: choose a folder,
open a supported raster or camera RAW image, adjust exposure, reopen the saved
edit, and export a rendered copy without modifying the original.

This POC validates product boundaries. It does not claim the rendering quality,
camera coverage, color management, or performance of the intended mature RAW
engine.

## Public test seams

- `EditDocument`: load, validate, and atomically save a versioned
  `.greyroom.json` sidecar while treating the original as immutable.
- `ImageEngine`: open a source image, apply an edit recipe, render a preview,
  and export through the same adjustment implementation.

The owner confirmed continuation of the POC after these seams were proposed in
the foundation handoff.

## Acceptance criteria

- A folder can be opened without importing or copying files.
- Files supported by the installed Qt image plugins are listed, including
  common raster formats and the RAW formats exposed by `kimageformats`/LibRaw.
- Selecting a file renders an asynchronous fitted preview.
- Exposure can be adjusted and is autosaved beside the image in a versioned
  sidecar.
- Closing and reopening an image restores its exposure.
- Export creates JPEG, PNG, or TIFF through the same exposure implementation
  used by preview.
- Export refuses the original path, aliases, and every existing destination,
  and uses an atomic write for a new destination.
- Corrupt or unsupported sidecars open with default edits and a visible
  warning; saving first preserves the corrupt bytes as a backup.
- Automated tests use generated raster fixtures and never depend on private Qt
  or LibRaw implementation details.
- README, build instructions, architecture records, changelog, and verification
  notes describe the real POC limitations.

## Non-goals

- A RawTherapee `rtengine` integration or production-quality RAW development
- More adjustments than exposure
- Recursive browsing, catalogs, ratings, batch export, or metadata editing
- Masks, healing, layers, GPU image processing, or final visual polish
- Packaging or distribution support beyond the owner's current machine

## Recovery rules

- Original files are never write destinations.
- Existing destinations are never replaced during the POC.
- Sidecars are written with `QSaveFile`, so interruption cannot expose a
  partially written JSON file.
- A corrupt sidecar is ignored for rendering. Before replacement, its exact
  bytes are copied once to `<sidecar>.corrupt`.
- If that backup path already exists, saving refuses to replace either file so
  a second corrupt sidecar cannot be silently discarded.
- Exports are encoded and flushed to a temporary file in the destination
  directory, then published with an atomic no-clobber link. A failed encode
  leaves no partial final file, and a concurrent destination creation wins
  without being replaced.
