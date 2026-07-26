# Greyroom Development Process

This document is the operational definition of done for Greyroom. Its purpose
is to ensure that implementation, documentation, tests, changelog entries, and
release records evolve together.

## Sources of truth

| Concern | Source |
|---|---|
| Product direction and phase scope | `docs/greyroom-linux-product-roadmap.md` |
| Architectural decisions | `docs/architecture/ADR-*.md` |
| Current user-visible changes | `CHANGELOG.md` → `Unreleased` |
| Build and verification commands | `docs/BUILDING.md` |
| Contribution requirements | `CONTRIBUTING.md` |
| Planned unit of work | GitHub issue, or an owner-approved local spec, with acceptance criteria |

If code and documentation disagree, the change is incomplete.

## Change workflow

### 1. Frame the work

Create or select a GitHub issue containing:

- User problem or engineering risk
- Intended outcome
- Explicit non-goals
- Acceptance criteria
- Files or systems likely to be affected
- Required documentation and changelog impact

Prefer a thin vertical slice that ends in observable value.

When the owner explicitly keeps work local and has not authorized issue-tracker
writes, record the same information under `docs/specs/`. Link that spec when
the work is later published. Externally coordinated feature and bug work uses a
GitHub issue.

### 2. Confirm test seams

Behavior tests must exercise public boundaries rather than internal helpers.
Write the proposed seam in the issue and confirm it before writing the test.

The first proposed seams are:

- `EditDocument`: load, validate, migrate, and atomically save a versioned
  non-destructive sidecar.
- `ImageEngine`: open an original, apply an edit recipe, render a preview, and
  export through the same adjustment definitions.

Tests must not couple themselves to RawTherapee private types or QML object
trees.

### 3. Create a branch

Use a descriptive branch:

```text
feature/edit-sidecar
feature/folder-index
fix/export-profile
docs/release-process
```

The repository's first local bootstrap may establish this policy on the default
branch. All later implementation work follows the branch workflow.

### 4. Implement vertically

For agreed behavior seams, use red → green:

1. Add one failing test that expresses user-observable behavior.
2. Add only enough production code to pass.
3. Repeat for the next behavior.
4. Refactor only during the review stage.

For UI-only work, provide a focused manual verification note or screenshot in
the pull request until stable UI automation is available.

### 5. Update records during the change

Before considering the implementation complete:

- Add user-visible changes to `CHANGELOG.md` under `Unreleased`.
- Update build instructions when dependencies or commands change.
- Update the roadmap when scope or sequencing changes.
- Add an ADR when choosing or reversing a consequential architecture decision.
- Update README status when the usable product stage changes.

### 6. Verify

Run:

```bash
./scripts/check.sh
```

For image-processing changes, also run the reference-image corpus and confirm:

- Original file hash is unchanged.
- Preview and export use the same edit definitions.
- Expected output checks pass.
- Unsupported files fail clearly without partial output.

### 7. Review

Review the final change along two axes:

- **Standards:** Does it follow this process, the contributor guide, ADRs,
  safety rules, and repository conventions?
- **Specification:** Does it meet the issue acceptance criteria without
  unrelated expansion?

Address blocking findings before commit.

### 8. Commit and open a pull request

Use an imperative commit subject and keep the commit focused. Push the branch
and open a pull request using the repository template. Link the issue and state
the exact verification performed. Owner-approved local work instead links its
specification and dated verification record in the commit or later pull
request.

## Definition of done

A change is done only when all applicable items are true:

- Acceptance criteria are met.
- Originals remain immutable.
- Tests cover agreed public behavior.
- The full check command passes.
- Documentation matches the implementation.
- `CHANGELOG.md` contains an `Unreleased` entry when users would notice the
  change.
- Architecture changes have an ADR.
- The diff has passed standards and specification review.
- The focused change is committed.

## Changelog policy

Use these headings under `Unreleased`:

- `Added`
- `Changed`
- `Deprecated`
- `Removed`
- `Fixed`
- `Security`

Write for users, not for the compiler. Do not list routine refactors, formatting,
or dependency churn unless they affect behavior, compatibility, security, or
contributors.

Good:

```text
- Added non-destructive exposure edits for supported RAW files.
```

Avoid:

```text
- Added ExposureModel class and three signal connections.
```

Every pull request checks whether a changelog entry is required. “No changelog”
is acceptable only with a reason in the pull request.

## Release process

1. Confirm the target roadmap milestone and close or defer its open issues.
2. Run the complete test and reference-image corpus on the target machine.
3. Verify that all original-file hashes remain unchanged.
4. Choose the semantic version.
5. Update the version in `CMakeLists.txt`.
6. Rename `CHANGELOG.md` → `Unreleased` entries to
   `VERSION — YYYY-MM-DD`, then create a fresh empty `Unreleased` section.
7. Update README status, compatibility matrix, and build/package instructions.
8. Build the release configuration and intended Linux packages.
9. Test packages on a clean user profile.
10. Commit the release preparation.
11. Create an annotated Git tag: `vMAJOR.MINOR.PATCH`.
12. Push the commit and tag.
13. Create a GitHub Release using the matching changelog section.
14. Verify release downloads and record any packaging correction in the next
    `Unreleased` section.

Do not tag a release when the changelog, version, and executable disagree.

## Versioning policy

- **Patch:** compatible fixes and small improvements
- **Minor:** backward-compatible capabilities or edit-schema versions with
  automatic migration
- **Major:** deliberate compatibility breaks or migrations that cannot be
  automatically reversed

Edit sidecar schema versions are separate from application versions.

## Dependency and license process

Before adding a dependency:

1. Record what problem it solves.
2. Verify maintenance status and Linux availability.
3. Record its license and compatibility with GPLv3.
4. Prefer a narrow adapter around dependencies that affect image processing or
   persistent data.
5. Update build instructions and attribution material.

Vendored forks must record their upstream revision, local patches, and update
procedure.
