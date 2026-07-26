# Greyroom

Greyroom is an open-source, local-first, non-destructive photo editor for Linux.
Its goal is a short, calm path from a folder of photographs to a trustworthy
export—including camera RAW files—without a cloud account or catalog ceremony.

The project is at the **foundation stage**. The current executable is a
compileable Qt Quick application shell with a native folder picker. Thumbnail
indexing and the RAW-engine spike are next.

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
sudo pacman -S --needed base-devel cmake ninja qt6-base qt6-declarative
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/greyroom
```

For full instructions, see [Building Greyroom](docs/BUILDING.md).

## Contributing

Changes must include appropriate documentation and an entry under
`CHANGELOG.md` → `Unreleased`. See [CONTRIBUTING.md](CONTRIBUTING.md) and the
[development process](docs/DEVELOPMENT_PROCESS.md).

## License

Greyroom is licensed under GPL-3.0-or-later. See [LICENSE](LICENSE).

