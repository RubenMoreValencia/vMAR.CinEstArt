#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
na=${NUMALG_SOURCE:-$HOME/Downloads/vMAR.NumAlg}
geo=${GEOALGSPA_SOURCE:-$HOME/Downloads/vMAR.GeoAlgSpa}
work=${CIN_WORK:-$root/build-cin-h02}
mkdir -p "$work"; work=$(cd "$work" && pwd)
prefix="$work/prefix"; ev="$work/evidence"
mkdir -p "$ev"
mode=${1:-all}
[[ "$mode" == deps || "$mode" == all || "$mode" == native || "$mode" == python ]] || exit 2
if [[ "$mode" == deps || "$mode" == all ]]; then
  rm -f "$ev/native-pass.txt" "$ev/python-pass.txt"
elif [[ "$mode" == native ]]; then
  rm -f "$ev/native-pass.txt"
elif [[ "$mode" == python ]]; then
  rm -f "$ev/python-pass.txt"
fi
run(){ local log=$1; shift; "$@" 2>&1 | tee "$ev/$log.log"; }
case $(uname -s) in Darwin) ext=dylib;; Linux) ext=so;; *) echo Unsupported OS >&2; exit 1;; esac

if [[ "$mode" != python && "$mode" != native ]]; then
  run NumAlg-lock bash "$root/scripts/verify_dependency.sh" NumAlg "$na"
  run GeoAlgSpa-lock bash "$root/scripts/verify_dependency.sh" GeoAlgSpa "$geo"
  build_dep(){
    local name=$1 src=$2
    run "$name-configure" cmake -S "$src" -B "$work/$name" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DCMAKE_INSTALL_LIBDIR=lib -DCMAKE_INSTALL_PREFIX="$prefix" -DCMAKE_PREFIX_PATH="$prefix"
    run "$name-build" cmake --build "$work/$name" --parallel 4
    run "$name-install" cmake --install "$work/$name"
  }
  rm -f "$ev/dependencies.sha256"
  build_dep NumAlg "$na"; build_dep GeoAlgSpa "$geo"
  (cd "$prefix/lib" && shasum -a 256 "libvmar_numalg.$ext" "libvmar_geoalgspa.$ext") > "$ev/dependencies.sha256"
  [[ "$mode" == deps ]] && { echo "CIN-H02 dependencies PASS: $prefix"; exit 0; }
elif [[ "$mode" == native ]]; then
  (cd "$prefix/lib" && shasum -a 256 -c "$ev/dependencies.sha256") | tee "$ev/dependencies-integrity.log"
fi

if [[ "$mode" != python ]]; then
  run cin-configure cmake -S "$root" -B "$work/release" -DCMAKE_BUILD_TYPE=Release -DCIN_CORE_ONLY=OFF -DCIN_SANITIZE=OFF -DBUILD_TESTING=ON -DCMAKE_INSTALL_LIBDIR=lib -DCMAKE_INSTALL_PREFIX="$prefix" -DCMAKE_PREFIX_PATH="$prefix"
  run cin-build cmake --build "$work/release" --parallel 4
  run cin-ctest ctest --test-dir "$work/release" --output-on-failure -V
  run cin-install cmake --install "$work/release"
  if [[ "$ext" == dylib ]]; then nm -gU "$prefix/lib/libvmar_cinestart.$ext"; else nm -D --defined-only "$prefix/lib/libvmar_cinestart.$ext"; fi | awk '{print $NF}' | sed 's/^_//' | sort -u > "$ev/public-symbols.txt"
  cat "$root"/docs/public_symbols_{A,B,C,D,E,EXT_A,H02}.txt | while IFS= read -r sym; do
    [[ -z "$sym" ]] && continue
    grep -Fxq "$sym" "$ev/public-symbols.txt" || { echo "Missing symbol: $sym" >&2; exit 1; }
  done
  echo 'CIN-H02 API/ABI: 37/37 required public symbols PASS' | tee "$ev/symbol-gate.log"
  run san-configure cmake -S "$root" -B "$work/sanitize" -DCMAKE_BUILD_TYPE=Debug -DCIN_CORE_ONLY=OFF -DCIN_SANITIZE=ON -DBUILD_TESTING=ON -DCMAKE_PREFIX_PATH="$prefix"
  run san-build cmake --build "$work/sanitize" --parallel 4
  run san-ctest ctest --test-dir "$work/sanitize" --output-on-failure -V
  run consumer-configure cmake -S "$root/examples" -B "$work/consumer" -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$prefix"
  run consumer-build cmake --build "$work/consumer" --parallel 4
  for name in cin_consumer cin_consumer_C cin_consumer_D cin_consumer_E cin_consumer_EXT_A cin_consumer_CIN_H02; do
    run "$name" "$work/consumer/$name"
  done
  (cd "$prefix/lib" && shasum -a 256 "libvmar_numalg.$ext" "libvmar_geoalgspa.$ext" "libvmar_cinestart.$ext") > "$ev/installed.sha256"
  printf '%s\n' 'vMAR.CinEstArt 1.2.0 CIN-H02 NATIVE PASS' > "$ev/native-pass.txt"
  [[ "$mode" == native ]] && { cat "$ev/native-pass.txt"; exit 0; }
fi

if [[ "$mode" == python || "$mode" == all ]]; then
  test "$(cat "$ev/native-pass.txt")" = 'vMAR.CinEstArt 1.2.0 CIN-H02 NATIVE PASS'
  (cd "$prefix/lib" && shasum -a 256 -c "$ev/installed.sha256")
  py=${PYTHON:-python3}; site="$work/python-site"; src="$work/python-src"
  "$py" -c 'import numpy, pytest, setuptools; print("Python tools PASS")'
  rm -rf "$site" "$src"; mkdir -p "$site"; cp -R "$root/bindings/python" "$src"
  run python-install "$py" -m pip install --no-deps --no-build-isolation --target "$site" "$src"
  lib="$prefix/lib/libvmar_cinestart.$ext"
  (cd "$work" && env -u CIN_TEST_ISOLATED PYTHONPATH="$site" CINESTART_LIB="$lib" "$py" -m pytest -q "$src/tests") 2>&1 | tee "$ev/python-pytest.log"
  "$py" "$root/reference/oracle_motion2.py" --lib "$lib" --out "$ev/python_EXT_A.csv" 2>&1 | tee "$ev/python_EXT_A.log"
  "$py" "$root/benchmarks/prepared.py" --lib "$lib" --out "$ev/benchmark_CIN_H02.csv" | tee "$ev/benchmark_CIN_H02.log"
  printf '%s\n' 'vMAR.CinEstArt 1.2.0 CIN-H02 PYTHON PASS' > "$ev/python-pass.txt"
  cat "$ev/python-pass.txt"
fi
