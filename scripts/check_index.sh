#!/usr/bin/env bash
# Checks that every entry folder is listed in README.md and that every entry
# listed in README.md exists. Exit status 1 if something is missing.
set -euo pipefail
cd "$(dirname "$0")/.."
status=0
for d in */; do
  d=${d%/}
  [ "$d" = scripts ] && continue
  grep -q "](${d}/)" README.md || { echo "not in README.md: $d"; status=1; }
  [ -f "$d/README.md" ] || { echo "no README.md in: $d"; status=1; }
  [ -f "$d/Makefile" ] || { echo "no Makefile in: $d"; status=1; }
done
for d in $(grep -o '](\([a-z0-9-]*\)/)' README.md | sed 's/](\(.*\)\/)/\1/' | sort -u); do
  [ -d "$d" ] || { echo "listed in README.md but missing: $d"; status=1; }
done
[ $status -eq 0 ] && echo "index complete: $(ls -d */ | grep -vc '^scripts/') entries"
exit $status
