#!/usr/bin/env bash
# Usage: ./new-day.sh <day> [<day>...]
# Copies template/ to day-NN/, substituting the dayNN namespace.
# Existing day directories are skipped, never overwritten.
set -euo pipefail
cd "$(dirname "$0")"

for arg in "$@"; do
    nn=$(printf '%02d' "$((10#$arg))")
    dir="day-$nn"
    if [[ -e $dir ]]; then
        echo "skip: $dir already exists" >&2
        continue
    fi
    cp -r template "$dir"
    find "$dir" -type f -exec sed -i "s/dayNN/day$nn/g" {} +
    echo "created: $dir"
done
