#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
na=${NUMALG_SOURCE:-$HOME/Downloads/vMAR.NumAlg}
geo=${GEOALGSPA_SOURCE:-$HOME/Downloads/vMAR.GeoAlgSpa}
work=${CIN_WORK:-$root/build-mpf4exta}
mkdir -p "$work"; work=$(cd "$work" && pwd)
prefix="$work/prefix"; ev="$work/evidence"
mkdir -p "$ev"; rm -f "$ev/native-pass.txt" "$ev/installed.sha256" "$ev/python-final-pass.txt" "$ev/R-final-pass.txt"
mode=${1:-all}
[[ "$mode" == deps || "$mode" == all || "$mode" == native ]] || exit 2
run(){ local log=$1; shift; "$@" 2>&1 | tee "$ev/$log.log"; }
run NumAlg-lock bash "$root/scripts/verify_dependency.sh" NumAlg "$na"
run GeoAlgSpa-lock bash "$root/scripts/verify_dependency.sh" GeoAlgSpa "$geo"
build_dep(){ local name=$1 src=$2; run "$name-configure" cmake -S "$src" -B "$work/$name" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DCMAKE_INSTALL_LIBDIR=lib -DCMAKE_INSTALL_PREFIX="$prefix" -DCMAKE_PREFIX_PATH="$prefix"; run "$name-build" cmake --build "$work/$name" --parallel 4; run "$name-install" cmake --install "$work/$name"; }
case $(uname -s) in Darwin) ext=dylib;; Linux) ext=so;; *) echo Unsupported OS >&2; exit 1;; esac
if [[ "$mode" != native ]]; then
 rm -f "$ev/dependencies.sha256"
 build_dep NumAlg "$na"; build_dep GeoAlgSpa "$geo"
 (cd "$prefix/lib" && shasum -a 256 "libvmar_numalg.$ext" "libvmar_geoalgspa.$ext") > "$ev/dependencies.sha256"
else
 (cd "$prefix/lib" && shasum -a 256 -c "$ev/dependencies.sha256") | tee "$ev/dependencies-integrity.log"
fi
if [[ "$mode" == deps ]]; then echo "Dependencies installed: $prefix"; exit 0; fi
run cin-configure cmake -S "$root" -B "$work/release" -DCMAKE_BUILD_TYPE=Release -DCIN_CORE_ONLY=OFF -DCIN_SANITIZE=OFF -DBUILD_TESTING=ON -DCMAKE_INSTALL_LIBDIR=lib -DCMAKE_INSTALL_PREFIX="$prefix" -DCMAKE_PREFIX_PATH="$prefix"
run cin-build cmake --build "$work/release" --parallel 4
run cin-ctest ctest --test-dir "$work/release" --output-on-failure -V
run cin-install cmake --install "$work/release"
# Preserve all A symbols and expose B symbols in the installed binary.
if [[ "$ext" == dylib ]]; then nm -gU "$prefix/lib/libvmar_cinestart.$ext"; else nm -D --defined-only "$prefix/lib/libvmar_cinestart.$ext"; fi | awk '{print $NF}' | sed 's/^_//' | sort -u > "$ev/public-symbols.txt"
while IFS= read -r sym; do grep -Fxq "$sym" "$ev/public-symbols.txt" || { echo "Missing symbol: $sym" >&2; exit 1; }; done < <(cat "$root/docs/public_symbols_A.txt" "$root/docs/public_symbols_B.txt" "$root/docs/public_symbols_C.txt" "$root/docs/public_symbols_D.txt" "$root/docs/public_symbols_E.txt" "$root/docs/public_symbols_EXT_A.txt")
echo '30 required A+B+C+D+E+EXT-A public symbols PASS' | tee "$ev/symbol-gate.log"

run san-configure cmake -S "$root" -B "$work/sanitize" -DCMAKE_BUILD_TYPE=Debug -DCIN_CORE_ONLY=OFF -DCIN_SANITIZE=ON -DBUILD_TESTING=ON -DCMAKE_PREFIX_PATH="$prefix"
run san-build cmake --build "$work/sanitize" --parallel 4
run san-ctest ctest --test-dir "$work/sanitize" --output-on-failure -V
run consumer-configure cmake -S "$root/examples" -B "$work/consumer" -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$prefix"
run consumer-build cmake --build "$work/consumer" --parallel 4
run consumer_B "$work/consumer/cin_consumer"
run consumer_C "$work/consumer/cin_consumer_C"
run consumer_D "$work/consumer/cin_consumer_D"
run consumer_E "$work/consumer/cin_consumer_E"
run consumer_EXT_A "$work/consumer/cin_consumer_EXT_A"
(cd "$prefix/lib" && shasum -a 256 "libvmar_numalg.$ext" "libvmar_geoalgspa.$ext" "libvmar_cinestart.$ext") > "$ev/installed.sha256"
printf '%s\n' 'MP-F4-EXT-A 1.1.0 NATIVE PASS' > "$ev/native-pass.txt"
echo "MP-F4-EXT-A 1.1.0 NATIVE PASS; evidence: $ev"
