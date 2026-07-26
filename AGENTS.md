# Greyroom repository instructions

## Product invariants

- Never modify original media.
- All edits are non-destructive and recoverable.
- Preview and export must use the same adjustment definitions.
- The application remains local-first and usable without an account or
  network.

## Architecture

- C++20 application and processing code
- Qt 6 Quick/QML interface
- RawTherapee `rtengine` is the preferred RAW engine candidate
- Dependency-specific types stay behind Greyroom-owned interfaces
- Persistent edits use versioned sidecars; caches and indexes are rebuildable

Read the ADRs under `docs/architecture/` before changing these boundaries.

## Required workflow

- Follow `docs/DEVELOPMENT_PROCESS.md`.
- Confirm a public test seam before adding behavior tests.
- Run `./scripts/check.sh`.
- Update affected documentation.
- Update `CHANGELOG.md` under `Unreleased` for user-visible changes.
- Review standards and specification fit before committing.

## Agent skills

### Issue tracker

Work is tracked in the repository's GitHub Issues. See
`docs/agents/issue-tracker.md`.

### Triage labels

Use the five canonical triage states documented in
`docs/agents/triage-labels.md`.

### Domain docs

Greyroom uses a single product context and keeps architecture decisions under
`docs/architecture/`. See `docs/agents/domain.md`.
