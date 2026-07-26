# Issue tracker: GitHub

Greyroom work is tracked in GitHub Issues for
`ovyas24/grayroom`. Run GitHub CLI commands from this repository so the remote
is inferred automatically.

## Conventions

- Create: `gh issue create --title "..." --body-file <file>`
- Read: `gh issue view <number> --comments`
- List: `gh issue list --state open`
- Comment: `gh issue comment <number> --body-file <file>`
- Label: `gh issue edit <number> --add-label "<label>"`
- Close: `gh issue close <number> --comment "<reason>"`

Issue bodies should follow the framing requirements in
`docs/DEVELOPMENT_PROCESS.md`: problem, outcome, non-goals, acceptance criteria,
affected areas, and documentation/changelog impact.

If the owner has explicitly kept a change local and has not authorized external
tracker writes, use a document under `docs/specs/` temporarily. Link it from
the pull request when the change is eventually published.

Pull requests are not treated as new feature requests. A pull request should
link an existing issue or explain why no issue was needed.

When an engineering workflow says to publish work to the issue tracker, create
a GitHub issue. When it says to fetch a ticket, read the issue and its comments.

GitHub Issues and pull requests share a number sequence. If a reference is
ambiguous, try `gh pr view <number>` and then `gh issue view <number>`.
