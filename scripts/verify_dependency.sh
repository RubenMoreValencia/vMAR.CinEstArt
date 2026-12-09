#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
name=${1:?NumAlg or GeoAlgSpa}; src=${2:?source directory}
case "$name" in
 NumAlg) commit=695af3e311f42e9b931d9541d01bc447bd61f5cf;;
 GeoAlgSpa) commit=1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804;;
 *) echo "Unknown dependency: $name" >&2; exit 2;;
esac
src=$(cd "$src" && pwd)
if [[ -e "$src/.git" ]]; then
 actual=$(git -C "$src" rev-parse HEAD)
 [[ "$actual" == "$commit" ]] || { echo "$name: HEAD $actual differs from $commit" >&2; exit 1; }
 echo "$name: Git HEAD $actual"
else
 echo "$name: ZIP/source distribution without .git; checking pinned build blobs from $commit"
fi
count=0
while read -r expected path; do
 [[ -n "$path" && -f "$src/$path" ]] || { echo "MISSING $name/$path" >&2; exit 1; }
 actual=$(git hash-object --no-filters -- "$src/$path")
 [[ "$actual" == "$expected" ]] || { echo "MISMATCH $name/$path expected=$expected actual=$actual" >&2; exit 1; }
 count=$((count+1))
done < "$root/docs/$name-build.blobs"
echo "$name: $count pinned build-input blobs PASS (not a full-tree certification)"
