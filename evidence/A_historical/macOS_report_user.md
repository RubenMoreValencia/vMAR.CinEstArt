```
./scripts/verify_dependency.sh: OK
./src/core.c: OK
./src/joint.c: OK
./tests/test_core.c: OK
./tests/test_joint.c: OK
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.CinEstArt_MP-F4-A_0.2.0_HF1 % export NUMALG_SOURCE="$HOME/Downloads/vMAR.NumAlg"

export GEOALGSPA_SOURCE="$HOME/Downloads/vMAR.GeoAlgSpa"

export MACOSX_DEPLOYMENT_TARGET="15.7"

bash scripts/validar_mpf4a_c23.sh deps
NumAlg: ZIP/source distribution without .git; checking pinned build blobs from 695af3e311f42e9b931d9541d01bc447bd61f5cf
NumAlg: 31 pinned build-input blobs PASS (not a full-tree certification)
GeoAlgSpa: ZIP/source distribution without .git; checking pinned build blobs from 1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804
GeoAlgSpa: 20 pinned build-input blobs PASS (not a full-tree certification)
-- The C compiler identification is AppleClang 17.0.0.17000604
-- Detecting C compiler ABI info
-- Detecting C compiler ABI info - done
-- Check for working C compiler: /Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/bin/cc - skipped
-- Detecting C compile features
-- Detecting C compile features - done
-- Configuring done
-- Generating done
-- Build files have been written to: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/NumAlg
[  5%] Building C object CMakeFiles/vmar_numalg.dir/src/spectral.c.o
[ 17%] Building C object CMakeFiles/vmar_numalg.dir/src/linear.c.o
[ 17%] Building C object CMakeFiles/vmar_numalg.dir/src/numalg.c.o
[ 23%] Building C object CMakeFiles/vmar_numalg.dir/src/exact.c.o
[ 29%] Building C object CMakeFiles/vmar_numalg.dir/src/ffi.c.o
[ 35%] Building C object CMakeFiles/vmar_numalg.dir/src/differential.c.o
[ 41%] Linking C shared library libvmar_numalg.dylib
[ 41%] Built target vmar_numalg
[ 52%] Building C object CMakeFiles/numalg_bench.dir/benchmarks/bench.c.o
[ 52%] Building C object CMakeFiles/numalg_bench_C.dir/benchmarks/bench_spectral.c.o
[ 58%] Building C object CMakeFiles/numalg_hilbert.dir/benchmarks/hilbert.c.o
[ 64%] Building C object CMakeFiles/numalg_bench_B.dir/benchmarks/bench_linear.c.o
[ 70%] Linking C executable numalg_hilbert
[ 76%] Linking C executable numalg_bench_C
[ 82%] Linking C executable numalg_bench
[ 82%] Built target numalg_hilbert
[ 88%] Linking C executable numalg_bench_B
[ 88%] Built target numalg_bench_C
[ 88%] Built target numalg_bench
[ 94%] Building C object CMakeFiles/numalg_adversarial.dir/benchmarks/adversarial.c.o
[ 94%] Built target numalg_bench_B
[100%] Linking C executable numalg_adversarial
[100%] Built target numalg_adversarial
-- Install configuration: "Release"
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/lib/libvmar_numalg.dylib
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_numalg
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_numalg/differential.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_numalg/numalg.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_numalg/status.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_numalg/types.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_numalg/linear.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_numalg/matrix.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_numalg/factorization.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_numalg/workspace.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_numalg/diagnostics.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_numalg/spectral.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_numalg/vector.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_numalg/ffi.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/lib/cmake/vmar_numalg/vmar_numalgTargets.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/lib/cmake/vmar_numalg/vmar_numalgTargets-release.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/lib/cmake/vmar_numalg/vmar_numalgConfig.cmake
-- The C compiler identification is AppleClang 17.0.0.17000604
-- Detecting C compiler ABI info
-- Detecting C compiler ABI info - done
-- Check for working C compiler: /Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/bin/cc - skipped
-- Detecting C compile features
-- Detecting C compile features - done
-- Looking for vmar_na_ad_layout
-- Looking for vmar_na_ad_layout - found
-- Looking for vmar_na_ad_run
-- Looking for vmar_na_ad_run - found
-- Configuring done
-- Generating done
-- Build files have been written to: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/GeoAlgSpa
-- Configuring done
-- Generating done
-- Build files have been written to: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/GeoAlgSpa
[ 28%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/fundamentals.c.o
[ 28%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/fundamentals_bridge.c.o
[ 28%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/geoalgspa.c.o
[ 28%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/bridge.c.o
[ 35%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/lie.c.o
[ 42%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/lie_bridge.c.o
[ 50%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/spatial.c.o
[ 57%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/geometry.c.o
[ 64%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/interpolation.c.o
[ 71%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/differential.c.o
[ 78%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/geometry_bridge.c.o
[ 85%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/integration.c.o
[ 92%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/integration_bridge.c.o
[100%] Linking C shared library libvmar_geoalgspa.dylib
[100%] Built target vmar_geoalgspa
-- Install configuration: "Release"
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/lib/libvmar_geoalgspa.1.0.0.dylib
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/lib/libvmar_geoalgspa.0.dylib
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/lib/libvmar_geoalgspa.dylib
-- Up-to-date: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_geoalgspa
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_geoalgspa/spatial.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_geoalgspa/integration.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_geoalgspa/geoalgspa.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_geoalgspa/geometry.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/lib/cmake/vmar_geoalgspa/vmar_geoalgspaTargets.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/lib/cmake/vmar_geoalgspa/vmar_geoalgspaTargets-release.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/lib/cmake/vmar_geoalgspa/vmar_geoalgspaConfig.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/lib/cmake/vmar_geoalgspa/vmar_geoalgspaConfigVersion.cmake
Dependencies installed: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.CinEstArt_MP-F4-A_0.2.0_HF1 % bash scripts/validar_mpf4a_c23.sh native
NumAlg: ZIP/source distribution without .git; checking pinned build blobs from 695af3e311f42e9b931d9541d01bc447bd61f5cf
NumAlg: 31 pinned build-input blobs PASS (not a full-tree certification)
GeoAlgSpa: ZIP/source distribution without .git; checking pinned build blobs from 1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804
GeoAlgSpa: 20 pinned build-input blobs PASS (not a full-tree certification)
libvmar_numalg.dylib: OK
libvmar_geoalgspa.dylib: OK
-- The C compiler identification is AppleClang 17.0.0.17000604
-- Detecting C compiler ABI info
-- Detecting C compiler ABI info - done
-- Check for working C compiler: /Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/bin/cc - skipped
-- Detecting C compile features
-- Detecting C compile features - done
-- Looking for vmar_na_ad_run
-- Looking for vmar_na_ad_run - found
-- Looking for vmar_na_ad_layout
-- Looking for vmar_na_ad_layout - found
-- Configuring done
-- Generating done
-- Build files have been written to: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/release
-- Configuring done
-- Generating done
-- Build files have been written to: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/release
[ 28%] Building C object CMakeFiles/vmar_cinestart.dir/src/joint.c.o
[ 28%] Building C object CMakeFiles/vmar_cinestart.dir/src/core.c.o
[ 42%] Linking C shared library libvmar_cinestart.dylib
[ 42%] Built target vmar_cinestart
[ 71%] Building C object CMakeFiles/test_joint.dir/tests/test_joint.c.o
[ 71%] Building C object CMakeFiles/test_core.dir/tests/test_core.c.o
[ 85%] Linking C executable test_joint
[100%] Linking C executable test_core
[100%] Built target test_core
[100%] Built target test_joint
Internal ctest changing into directory: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/release
UpdateCTestConfiguration  from :/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/release/DartConfiguration.tcl
Parse Config file:/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/release/DartConfiguration.tcl
UpdateCTestConfiguration  from :/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/release/DartConfiguration.tcl
Parse Config file:/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/release/DartConfiguration.tcl
Test project /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/release
Constructing a list of tests
Done constructing a list of tests
Updating test list for fixtures
Added 0 tests to meet fixture requirements
Checking test dependency graph...
Checking test dependency graph end
test 1
    Start 1: core

1: Test command: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/release/test_core
1: Test timeout computed to be: 1500
1: MP-F4-A core: 181 checks PASS
1/2 Test #1: core .............................   Passed    1.49 sec
test 2
    Start 2: joint

2: Test command: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/release/test_joint
2: Test timeout computed to be: 1500
2: MP-F4-A joint oracle PASS
2: 535 checks
2/2 Test #2: joint ............................   Passed    0.39 sec

100% tests passed, 0 tests failed out of 2

Total Test time (real) =   1.89 sec
-- Install configuration: "Release"
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/lib/libvmar_cinestart.0.2.0.dylib
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/lib/libvmar_cinestart.0.dylib
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/lib/libvmar_cinestart.dylib
-- Up-to-date: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_cinestart
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_cinestart/core.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/include/vmar_cinestart/cinestart.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/lib/cmake/vmar_cinestart/cinTargets.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/lib/cmake/vmar_cinestart/cinTargets-release.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/lib/cmake/vmar_cinestart/vmar_cinestartConfig.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/prefix/lib/cmake/vmar_cinestart/vmar_cinestartConfigVersion.cmake
-- The C compiler identification is AppleClang 17.0.0.17000604
-- Detecting C compiler ABI info
-- Detecting C compiler ABI info - done
-- Check for working C compiler: /Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/bin/cc - skipped
-- Detecting C compile features
-- Detecting C compile features - done
-- Looking for vmar_na_ad_run
-- Looking for vmar_na_ad_run - found
-- Looking for vmar_na_ad_layout
-- Looking for vmar_na_ad_layout - found
-- Configuring done
-- Generating done
-- Build files have been written to: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/sanitize
-- Configuring done
-- Generating done
-- Build files have been written to: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/sanitize
[ 28%] Building C object CMakeFiles/vmar_cinestart.dir/src/core.c.o
[ 28%] Building C object CMakeFiles/vmar_cinestart.dir/src/joint.c.o
[ 42%] Linking C shared library libvmar_cinestart.dylib
[ 42%] Built target vmar_cinestart
[ 71%] Building C object CMakeFiles/test_joint.dir/tests/test_joint.c.o
[ 71%] Building C object CMakeFiles/test_core.dir/tests/test_core.c.o
[ 85%] Linking C executable test_joint
[100%] Linking C executable test_core
[100%] Built target test_core
[100%] Built target test_joint
Internal ctest changing into directory: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/sanitize
UpdateCTestConfiguration  from :/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/sanitize/DartConfiguration.tcl
Parse Config file:/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/sanitize/DartConfiguration.tcl
UpdateCTestConfiguration  from :/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/sanitize/DartConfiguration.tcl
Parse Config file:/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/sanitize/DartConfiguration.tcl
Test project /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/sanitize
Constructing a list of tests
Done constructing a list of tests
Updating test list for fixtures
Added 0 tests to meet fixture requirements
Checking test dependency graph...
Checking test dependency graph end
test 1
    Start 1: core

1: Test command: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/sanitize/test_core
1: Test timeout computed to be: 1500
1: MP-F4-A core: 181 checks PASS
1/2 Test #1: core .............................   Passed    1.15 sec
test 2
    Start 2: joint

2: Test command: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/sanitize/test_joint
2: Test timeout computed to be: 1500
2: MP-F4-A joint oracle PASS
2: 535 checks
2/2 Test #2: joint ............................   Passed    0.40 sec

100% tests passed, 0 tests failed out of 2

Total Test time (real) =   1.55 sec
-- The C compiler identification is AppleClang 17.0.0.17000604
-- Detecting C compiler ABI info
-- Detecting C compiler ABI info - done
-- Check for working C compiler: /Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/bin/cc - skipped
-- Detecting C compile features
-- Detecting C compile features - done
-- Configuring done
-- Generating done
-- Build files have been written to: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/consumer
-- Configuring done
-- Generating done
-- Build files have been written to: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/consumer
[ 50%] Building C object CMakeFiles/cin_consumer.dir/consumer.c.o
[100%] Linking C executable cin_consumer
[100%] Built target cin_consumer
R00=0.877583, t0=1
MP-F4-A HF1 NATIVE PASS; evidence: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-A_0.2.0_HF1/build-mpf4a/evidence
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.CinEstArt_MP-F4-A_0.2.0_HF1 % "$HOME/.venvs/vmar-geo/bin/python" \
    reference/oracle.py \
    --lib "$PWD/build-mpf4a/prefix/lib/libvmar_cinestart.dylib" \
    --out "$PWD/build-mpf4a/evidence/python.csv" \
    --full
Python independent oracle: 3648/3648 PASS; full=True
```