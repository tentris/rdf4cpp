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

# A markdown file does not turn "#123" into a link.
# The remote has the form git@github.com:owner/repo.git or https://github.com/owner/repo.git.
repo_url=$(git -C "$REPO_DIR" remote get-url origin | sed -E 's#^git@github\.com:#https://github.com/#; s#\.git$##')
if [[ $repo_url != https://github.com/* ]]; then
    echo "Unable to derive the GitHub URL from the remote 'origin'." >&2
    exit 1
fi

# Squash merges end with the pull request number.
# Other commits, such as version bumps, are left out.
# The types that matter most to users come first.
# The other types follow in alphabetical order.
# Titles without a type come last.
# Entries of the same type keep the order of the merges.
entries=$(git -C "$REPO_DIR" log --reverse --format='%s' "$BASE_TAG..HEAD" | awk -v url="$repo_url" '
    BEGIN {
        count = split("feat enhancement fix perf security", first, " ")
        for (i = 1; i <= count; i++) rank[first[i]] = i
    }
    match($0, / \(#[0-9]+\)$/) {
        number = substr($0, RSTART + 3, RLENGTH - 4)
        title = substr($0, 1, RSTART - 1)
        type = match(title, /^[a-z]+(\([^)]*\))?: /) ? title : ""
        sub(/[(:].*/, "", type)
        position = type in rank ? rank[type] : (type != "" ? count + 1 : count + 2)
        printf "%d\t%s\t%d\t- %s ([#%s](%s/pull/%s))\n", position, type, NR, title, number, url, number
    }
' | LC_ALL=C sort -t $'\t' -k1,1n -k2,2 -k3,3n | cut -f4-)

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
