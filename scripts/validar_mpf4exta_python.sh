#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd); work=${CIN_WORK:-$root/build-mpf4exta}; work=$(cd "$work" && pwd)
ev="$work/evidence"; prefix="$work/prefix"; py=${PYTHON:-$HOME/.venvs/vmar-geo/bin/python}
test "$(cat "$ev/native-pass.txt")" = 'MP-F4-EXT-A 1.1.0 NATIVE PASS'
(cd "$prefix/lib" && shasum -a 256 -c "$ev/installed.sha256")
case $(uname -s) in Darwin) ext=dylib;; Linux) ext=so;; *) exit 2;; esac
lib="$prefix/lib/libvmar_cinestart.$ext"; rm -f "$ev/python-final-pass.txt"
"$py" -c 'import numpy, pytest, setuptools; print(numpy.__version__,pytest.__version__)'
site="$work/python-site"; rm -rf "$site"; mkdir -p "$site"
# Copy staging source; pip must not pollute publication folder.
rm -rf "$work/python-src"; cp -R "$root/bindings/python" "$work/python-src"
"$py" -m pip install --no-deps --no-build-isolation --target "$site" "$work/python-src" 2>&1 | tee "$ev/python-install.log"
(cd "$work" && env -u CIN_TEST_ISOLATED PYTHONPATH="$site" CINESTART_LIB="$lib" "$py" -m pytest -q "$work/python-src/tests") 2>&1 | tee "$ev/python-pytest.log"
for spec in 'oracle.py A --full' 'oracle_fk.py B' 'oracle_diff.py C' 'oracle_diagnostic.py D --full' 'oracle_inverse.py E --full'; do
 read -r file block option <<< "$spec"; args=(); [[ -z "$option" ]] || args+=("$option")
 "$py" "$root/reference/$file" --lib "$lib" --out "$ev/python_$block.csv" ${option:+"$option"} 2>&1 | tee "$ev/python_$block.log"
done
"$py" "$root/reference/study_inverse.py" --lib "$lib" --out "$ev/study_E.csv" --full | tee "$ev/study_E.log"
"$py" "$root/benchmarks/inverse.py" --lib "$lib" --out "$ev/benchmark_E.csv"
"$py" "$root/benchmarks/inverse_nonlinear.py" --lib "$lib" --out "$ev/benchmark_nonlinear.csv"
"$py" "$root/reference/oracle_motion2.py" --lib "$lib" --out "$ev/python_EXT_A.csv" 2>&1 | tee "$ev/python_EXT_A.log"
"$py" "$root/benchmarks/motion2.py" --lib "$lib" --out "$ev/benchmark_EXT_A.csv"
cp "$ev/installed.sha256" "$ev/python-installed.sha256"
printf '%s\n' 'MP-F4-EXT-A 1.1.0 PYTHON PASS' > "$ev/python-final-pass.txt"
cat "$ev/python-final-pass.txt"
