#!/usr/bin/env bash
# Promotes only generated R documentation from the checked package; no remote actions.
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd); work=${CIN_WORK:-$root/build-mpf4exta}; work=$(cd "$work" && pwd); ev="$work/evidence"
# Explicit checks: missing receipts must stop immediately, even in conditional contexts.
require_receipt() {
 local file="$1" expected="$2"
 if [[ ! -f "$ev/$file" ]] || [[ $(cat "$ev/$file") != "$expected" ]]; then
  echo "Gate pendiente o invalido: $file; no consolidar." >&2; exit 1
 fi
}
require_receipt native-pass.txt 'MP-F4-EXT-A 1.1.0 NATIVE PASS'
require_receipt R-final-pass.txt 'MP-F4-EXT-A 1.1.0 R PASS'
require_receipt python-final-pass.txt 'MP-F4-EXT-A 1.1.0 PYTHON PASS'
cmp "$ev/installed.sha256" "$ev/R-installed.sha256"; cmp "$ev/installed.sha256" "$ev/python-installed.sha256"
(cd "$work/prefix/lib" && shasum -a 256 -c "$ev/installed.sha256")
(cd "$root" && shasum -a 256 -c SHA256SUMS >/dev/null)
# Validate the checked archive hash and use its exact documentation, not a mutable staging tree.
shasum -a 256 -c "$ev/R-package-sha256.log"
stage=$(mktemp -d); trap 'rm -rf "$stage"' EXIT
tar -xzf "$work/vmar.cinestart_1.1.0.tar.gz" -C "$stage"
src="$stage/vmar.cinestart"; dst="$root/bindings/R/package/vmar.cinestart"
# All wrapper and registration sources must still match before promoting generated docs.
diff -r "$src/R" "$dst/R"; diff "$src/src/init.c" "$dst/src/init.c"
cp "$src/NAMESPACE" "$dst/NAMESPACE"
rm -rf "$dst/man"; cp -R "$src/man" "$dst/man"
# Preserve the exact roxygen version fields from the checked archive.
python3 - "$src/DESCRIPTION" "$dst/DESCRIPTION" <<'PYCODE'
from pathlib import Path
import re,sys
src,dst=map(Path,sys.argv[1:]);s=src.read_text();d=dst.read_text()
for field in ('RoxygenNote','Config/roxygen2/version'):
 pattern=r'^'+re.escape(field)+r':.*$';m=re.search(pattern,s,re.M)
 if m:
  d=re.sub(pattern,lambda _:m.group(),d,flags=re.M) if re.search(pattern,d,re.M) else d.rstrip()+'\n'+m.group()+'\n'
dst.write_text(d,encoding='utf-8')
PYCODE
# Copy receipts, logs and benchmark summaries only; raw local oracle directories remain outside tracked history.
out="$root/evidence/EXT_A/local_gates"; mkdir -p "$out"
for name in native-pass.txt R-final-pass.txt python-final-pass.txt installed.sha256 R-installed.sha256 python-installed.sha256 R-package-sha256.log R-check.log R-roxygen.log python-pytest.log public-symbols.txt cin-ctest.log san-ctest.log benchmark_E.csv benchmark_nonlinear.csv benchmark_EXT_A.csv python_EXT_A.csv python_EXT_A.log R_EXT_A.csv R_EXT_A.log consumer_EXT_A.log; do cp "$ev/$name" "$out/$name"; done
python3 "$root/scripts/manifest_final.py" --write
python3 "$root/scripts/manifest_final.py"
echo 'MP-F4-EXT-A 1.1.0 local gates recorded. Review F5-S preflight and scope before publication.'
