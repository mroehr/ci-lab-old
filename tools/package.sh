#!/usr/bin/env bash
# Creates a package with a version from the verified program.
# For a version tag (e.g. v1.0.0) the package carries the name of the tag,
# otherwise the short form of the commit.
#
# Usage: tools/package.sh <program>
set -euo pipefail

PROGRAM="${1:?Usage: tools/package.sh <program>}"

if [ "${GITHUB_REF_TYPE:-}" = "tag" ]; then
    VERSION="$GITHUB_REF_NAME"
else
    VERSION="dev-$(git rev-parse --short HEAD 2> /dev/null || echo local)"
fi

NAME="ice-warning-$VERSION-linux-x64"
mkdir -p "dist/$NAME"
cp "$PROGRAM" "dist/$NAME/ice_warning"
chmod +x "dist/$NAME/ice_warning"
cp README.md "dist/$NAME/"
echo "$VERSION" > "dist/$NAME/VERSION"
tar -czf "dist/$NAME.tar.gz" -C dist "$NAME"
echo "Package created: dist/$NAME.tar.gz"
