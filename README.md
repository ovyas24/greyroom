# Greyroom

Greyroom is an open-source, local-first, non-destructive photo editor for Linux.
Its goal is a short, calm path from a folder of photographs to a trustworthy
export—including camera RAW files—without a cloud account or catalog ceremony.

The project has a working **proof of concept**. The current executable can
browse a local folder, open common raster and camera RAW files supported by the
installed Qt plugins, apply a non-destructive exposure adjustment, restore that
edit from a portable sidecar, and export a rendered JPEG, PNG, or TIFF copy.

This is not yet a production RAW developer. The POC uses KDE's
`kimageformats` Qt plugin backed by LibRaw, whose basic conversion is suitable
for validating the workflow boundary but not the intended final rendering
quality.

## POC workflow

1. Open a folder; Greyroom lists supported images without importing them.
2. Select a file and adjust exposure from -3 to +3 EV.
3. Greyroom atomically autosaves
   `<original-name>.greyroom.json` beside the original.
4. Use **Export copy** or `Ctrl+E` to write JPEG, PNG, or TIFF.

The POC refuses every existing export destination, including original paths and
aliases, so exporting cannot replace another photograph.

## Product direction

- Browse folders and mounted drives in place
- Never modify original files
- Store reversible edits in portable sidecars
- Use one mature RAW pipeline for both preview and export
- Provide a focused, keyboard-friendly Linux desktop workflow
- Remain fully open source under GPLv3

Read the [product roadmap](docs/greyroom-linux-product-roadmap.md) for scope,
phases, architecture, and success criteria.

## Build

On Arch Linux or CachyOS:

```bash
sudo pacman -S --needed base-devel cmake ninja qt6-base qt6-declarative \
    qt6-imageformats kimageformats libraw
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/greyroom
```

An optional folder can be opened at startup:

```bash
./build/greyroom /path/to/photos
```

For full instructions, see [Building Greyroom](docs/BUILDING.md).

## POC limitations

- Exposure is the only interactive adjustment.
- RAW conversion uses LibRaw's basic conversion through `kimageformats`.
- Color-managed monitor output, camera/lens profiles, thumbnails, undo/redo,
  crop, and production performance work remain future milestones.
- RAW compatibility depends on the installed LibRaw and image-plugin versions;
  test files from the cameras that matter to you are still required.

See the [POC specification](docs/specs/poc-edit-export.md) and
[verification record](docs/verification/2026-07-26-poc-edit-export.md).

## Contributing

Changes must include appropriate documentation and an entry under
`CHANGELOG.md` → `Unreleased`. See [CONTRIBUTING.md](CONTRIBUTING.md) and the
[development process](docs/DEVELOPMENT_PROCESS.md).

## License

Greyroom is licensed under GPL-3.0-or-later. See [LICENSE](LICENSE).
