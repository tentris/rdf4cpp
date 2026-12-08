#!/usr/bin/env bash
# Usage: scripts/update-changelog.sh <current-version> <new-version>
# Adds the section of the new version to CHANGELOG.md.
# The section lists the pull requests merged since the current version.
set -euo pipefail

REPO_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CUR_VERSION="${1:?usage: $0 <current-version> <new-version>}"
NEW_VERSION="${2:?usage: $0 <current-version> <new-version>}"
CHANGELOG="$REPO_DIR/CHANGELOG.md"
BASE_TAG="v$CUR_VERSION"

if ! git -C "$REPO_DIR" rev-parse --quiet --verify "refs/tags/$BASE_TAG" > /dev/null; then
    echo "Tag $BASE_TAG not found. Run 'git fetch --tags' first." >&2
    exit 1
fi

if grep -qE "^## v${NEW_VERSION//./\\.}( |$)" "$CHANGELOG"; then
    echo "CHANGELOG.md already has a section for v$NEW_VERSION." >&2
    exit 1
fi

# Squash merges end with the pull request number.
# Other commits, such as version bumps, are left out.
# The entry keeps the title without the number.
entries=$(git -C "$REPO_DIR" log --reverse --format='- %s' "$BASE_TAG..HEAD" | sed -nE 's/ \(#[0-9]+\)$//p')

# The list shows whether a pull request is missing from the section.
left_out=$(git -C "$REPO_DIR" log --reverse --format='%h %s' "$BASE_TAG..HEAD" | grep -vE ' \(#[0-9]+\)$' || true)
if [[ -n "$left_out" ]]; then
    echo "Commits left out of CHANGELOG.md:" >&2
    sed 's/^/  /' <<< "$left_out" >&2
fi

section=$(printf '## v%s - %s\n\n%s' "$NEW_VERSION" "$(date +%F)" "$entries")

# The environment passes the section to awk unchanged.
# With -v, awk would expand backslashes in pull request titles.
updated=$(section="$section" awk '
    !done && /^## / { print ENVIRON["section"]; print ""; done = 1 }
    { print }
    END { if (!done) { print ""; print ENVIRON["section"] } }
' "$CHANGELOG")

printf '%s\n' "$updated" > "$CHANGELOG"
