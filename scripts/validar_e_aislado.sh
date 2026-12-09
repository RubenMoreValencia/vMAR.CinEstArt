#!/usr/bin/env bash
# Native E solver + D + actual NumAlg, independent analytic callbacks; not full articulated IK.
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd);prefix=${NUMALG_PREFIX:?Specify installed pinned NumAlg prefix};work=${CIN_E_ISOLATED_WORK:-$root/build-e-isolated};mkdir -p "$work"
case $(uname -s) in Darwin) ext=dylib; flag=-dynamiclib;; Linux) ext=so; flag=-shared;; *) exit 2;; esac
cc=${CC:-clang};flags=(-std=c2x -Wall -Wextra -Werror -pedantic -fno-fast-math -ffp-contract=off -I"$root/include" -I"$prefix/include");link=(-L"$prefix/lib" -lvmar_numalg -Wl,-rpath,"$prefix/lib" -lm)
"$cc" "${flags[@]}" -O2 -fPIC "$flag" "$root/src/inverse.c" "$root/src/diagnostic.c" "${link[@]}" -o "$work/libcin_e_isolated.$ext"
for mode in release sanitize; do
 extra=(-O2); if [[ "$mode" == sanitize ]]; then extra=(-g -fsanitize=address,undefined -fno-omit-frame-pointer);fi
 "$cc" "${flags[@]}" "${extra[@]}" "$root/src/inverse.c" "$root/src/diagnostic.c" "$root/tests/test_inverse.c" "${link[@]}" -o "$work/test_$mode"
 "$work/test_$mode" | tee "$work/$mode.log"
done
"${PYTHON:-python3}" "$root/reference/oracle_inverse.py" --lib "$work/libcin_e_isolated.$ext" --out "$work/oracle.csv"
"${PYTHON:-python3}" "$root/reference/study_inverse.py" --lib "$work/libcin_e_isolated.$ext" --out "$work/study.csv"
