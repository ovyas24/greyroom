# Contributing to Greyroom

Thank you for helping build Greyroom.

## Before changing code

1. Read the [product roadmap](docs/greyroom-linux-product-roadmap.md).
2. Read the [development process](docs/DEVELOPMENT_PROCESS.md).
3. Check the relevant architecture decision records under `docs/architecture/`.
4. Define the user-visible outcome and acceptance criteria.
5. Identify the public seam to test and confirm it before writing behavior
   tests.

## Build and check

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

Or run the repository check:

```bash
./scripts/check.sh
```

## Required for every change

- Preserve original media files.
- Add or update tests at an agreed public seam when behavior changes.
- Update affected user, architecture, or build documentation.
- Add a concise entry under `CHANGELOG.md` → `Unreleased` for user-visible
  changes.
- Run the repository checks.
- Review the final diff for scope, safety, specification fit, and documented
  standards.

## Commit style

Use a short imperative subject:

```text
Add versioned edit sidecar
Fix preview and export profile mismatch
Document RawTherapee engine build
```

Keep unrelated changes in separate commits.

