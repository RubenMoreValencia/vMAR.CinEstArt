#!/usr/bin/env bash
# Diagnostic only: real NumAlg, no GeoAlgSpa and no full CinEstArt claim.
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd);prefix=${NUMALG_PREFIX:?Specify installed pinned NumAlg prefix};work=${CIN_D_ISOLATED_WORK:-$root/build-d-isolated};mkdir -p "$work"
case $(uname -s) in Darwin) ext=dylib; std=c2x; flag=-dynamiclib;; Linux) ext=so; std=c2x; flag=-shared;; *) exit 2;; esac
cc=${CC:-clang};flags=(-std="$std" -Wall -Wextra -Werror -pedantic -fno-fast-math -ffp-contract=off -I"$root/include" -I"$prefix/include");link=(-L"$prefix/lib" -lvmar_numalg -Wl,-rpath,"$prefix/lib" -lm)
"$cc" "${flags[@]}" -O2 -fPIC "$flag" "$root/src/diagnostic.c" "${link[@]}" -o "$work/libcin_d_isolated.$ext"
for mode in release sanitize; do
 extra=(-O2); if [[ "$mode" == sanitize ]]; then extra=(-g -fsanitize=address,undefined -fno-omit-frame-pointer);fi
 "$cc" "${flags[@]}" "${extra[@]}" "$root/src/diagnostic.c" "$root/tests/test_diagnostic.c" "${link[@]}" -o "$work/test_$mode"
 "$work/test_$mode" | tee "$work/$mode.log"
done
"${PYTHON:-python3}" "$root/reference/oracle_diagnostic.py" --lib "$work/libcin_d_isolated.$ext" --out "$work/oracle.csv"
