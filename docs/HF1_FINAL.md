# MP-F4-Final HF1 — 1.0.0 (2026-12-09)

macOS user-reported evidence for the original candidate: seven suites Release and sanitizer, 93,889 checks per modality; 26 symbols, four consumers; 230,553 Python oracle checks, 4 pytest; 199,600 R oracle checks. R CMD check completed with two warnings (deployment target mismatch and non-ASCII R string). Python metadata deprecation was nonfatal. Consolidation blocked correctly by the missing R receipt; HF1 adds explicit receipt checks.

Changes: inspect the minimum deployment target of each installed dylib and use the maximum for R compilation and linking; escape the single accented R code string; remove unsupported R check option; SPDX MIT and license file in Python packaging (setuptools >=77); promote both roxygen metadata fields. Mathematical sources, ABI, native gate and installed binaries unchanged. Preserve the old local logs and receipts in the excluded build directory; rerun R and Python only. No new R PASS claimed until actual zero-warning check. No remote actions. Scientific limitations remain as recorded in the consolidated specification.

## Recorded outcome (2026-12-09)

HF1 was applied and rerun on the researcher's Intel macOS system. R selected deployment target 15.7, generated namespace/Rd with roxygen2 and obtained [R CMD check Status: OK](../evidence/Final_local_gates/R-check.log) (without manual or vignettes). Python rebuilt and installed the SPDX-MIT wheel, passed [4/4 pytest](../evidence/Final_local_gates/python-pytest.log) and 230,553 oracle checks. R repeated 199,600 checks. The native gate was preserved. All three receipts and identical binary fingerprints were consolidated. MP-F4-Final-DOC records this outcome without changing sources, binaries or experimental data.
