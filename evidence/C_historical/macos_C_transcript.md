```
./tests/test_core.c: OK
./tests/test_differential.c: OK
./tests/test_fk.c: OK
./tests/test_joint.c: OK
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.CinEstArt_MP-F4-C_0.4.0 % export NUMALG_SOURCE="$HOME/Downloads/vMAR.NumAlg"

export GEOALGSPA_SOURCE="$HOME/Downloads/vMAR.GeoAlgSpa"

export MACOSX_DEPLOYMENT_TARGET="15.7"

bash scripts/validar_mpf4c_c23.sh deps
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
-- Build files have been written to: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/NumAlg
[  5%] Building C object CMakeFiles/vmar_numalg.dir/src/exact.c.o
[ 17%] Building C object CMakeFiles/vmar_numalg.dir/src/spectral.c.o
[ 17%] Building C object CMakeFiles/vmar_numalg.dir/src/numalg.c.o
[ 23%] Building C object CMakeFiles/vmar_numalg.dir/src/linear.c.o
[ 29%] Building C object CMakeFiles/vmar_numalg.dir/src/ffi.c.o
[ 35%] Building C object CMakeFiles/vmar_numalg.dir/src/differential.c.o
[ 41%] Linking C shared library libvmar_numalg.dylib
[ 41%] Built target vmar_numalg
[ 47%] Building C object CMakeFiles/numalg_bench_C.dir/benchmarks/bench_spectral.c.o
[ 52%] Building C object CMakeFiles/numalg_hilbert.dir/benchmarks/hilbert.c.o
[ 58%] Building C object CMakeFiles/numalg_bench_B.dir/benchmarks/bench_linear.c.o
[ 64%] Building C object CMakeFiles/numalg_bench.dir/benchmarks/bench.c.o
[ 70%] Linking C executable numalg_hilbert
[ 76%] Linking C executable numalg_bench_C
[ 82%] Linking C executable numalg_bench
[ 82%] Built target numalg_hilbert
[ 88%] Linking C executable numalg_bench_B
[ 94%] Building C object CMakeFiles/numalg_adversarial.dir/benchmarks/adversarial.c.o
[ 94%] Built target numalg_bench_C
[ 94%] Built target numalg_bench
[ 94%] Built target numalg_bench_B
[100%] Linking C executable numalg_adversarial
[100%] Built target numalg_adversarial
-- Install configuration: "Release"
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/lib/libvmar_numalg.dylib
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_numalg
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_numalg/differential.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_numalg/numalg.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_numalg/status.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_numalg/types.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_numalg/linear.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_numalg/matrix.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_numalg/factorization.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_numalg/workspace.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_numalg/diagnostics.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_numalg/spectral.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_numalg/vector.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_numalg/ffi.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/lib/cmake/vmar_numalg/vmar_numalgTargets.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/lib/cmake/vmar_numalg/vmar_numalgTargets-release.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/lib/cmake/vmar_numalg/vmar_numalgConfig.cmake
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
-- Build files have been written to: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/GeoAlgSpa
[ 21%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/bridge.c.o
[ 21%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/fundamentals.c.o
[ 21%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/geoalgspa.c.o
[ 28%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/fundamentals_bridge.c.o
[ 35%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/lie.c.o
[ 42%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/lie_bridge.c.o
[ 50%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/spatial.c.o
[ 57%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/geometry.c.o
[ 64%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/interpolation.c.o
[ 71%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/differential.c.o
[ 78%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/geometry_bridge.c.o
[ 92%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/integration_bridge.c.o
[ 92%] Building C object CMakeFiles/vmar_geoalgspa.dir/src/integration.c.o
[100%] Linking C shared library libvmar_geoalgspa.dylib
[100%] Built target vmar_geoalgspa
-- Install configuration: "Release"
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/lib/libvmar_geoalgspa.1.0.0.dylib
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/lib/libvmar_geoalgspa.0.dylib
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/lib/libvmar_geoalgspa.dylib
-- Up-to-date: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_geoalgspa
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_geoalgspa/spatial.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_geoalgspa/integration.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_geoalgspa/geoalgspa.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_geoalgspa/geometry.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/lib/cmake/vmar_geoalgspa/vmar_geoalgspaTargets.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/lib/cmake/vmar_geoalgspa/vmar_geoalgspaTargets-release.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/lib/cmake/vmar_geoalgspa/vmar_geoalgspaConfig.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/lib/cmake/vmar_geoalgspa/vmar_geoalgspaConfigVersion.cmake
Dependencies installed: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.CinEstArt_MP-F4-C_0.4.0 % bash scripts/validar_mpf4c_c23.sh native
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
-- Build files have been written to: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/release
[  7%] Building C object CMakeFiles/vmar_cinestart.dir/src/joint.c.o
[ 15%] Building C object CMakeFiles/vmar_cinestart.dir/src/core.c.o
[ 23%] Building C object CMakeFiles/vmar_cinestart.dir/src/differential.c.o
[ 30%] Building C object CMakeFiles/vmar_cinestart.dir/src/fk.c.o
[ 38%] Linking C shared library libvmar_cinestart.dylib
[ 38%] Built target vmar_cinestart
[ 46%] Building C object CMakeFiles/test_fk.dir/tests/test_fk.c.o
[ 53%] Building C object CMakeFiles/test_differential.dir/tests/test_differential.c.o
[ 61%] Building C object CMakeFiles/test_joint.dir/tests/test_joint.c.o
[ 69%] Building C object CMakeFiles/test_core.dir/tests/test_core.c.o
[ 76%] Linking C executable test_joint
[ 84%] Linking C executable test_core
[ 92%] Linking C executable test_fk
[ 92%] Built target test_joint
[ 92%] Built target test_core
[ 92%] Built target test_fk
[100%] Linking C executable test_differential
[100%] Built target test_differential
Internal ctest changing into directory: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/release
UpdateCTestConfiguration  from :/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/release/DartConfiguration.tcl
Parse Config file:/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/release/DartConfiguration.tcl
UpdateCTestConfiguration  from :/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/release/DartConfiguration.tcl
Parse Config file:/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/release/DartConfiguration.tcl
Test project /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/release
Constructing a list of tests
Done constructing a list of tests
Updating test list for fixtures
Added 0 tests to meet fixture requirements
Checking test dependency graph...
Checking test dependency graph end
test 1
    Start 1: core

1: Test command: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/release/test_core
1: Test timeout computed to be: 1500
1: MP-F4-A core: 181 checks PASS
1/4 Test #1: core .............................   Passed    2.38 sec
test 2
    Start 2: joint

2: Test command: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/release/test_joint
2: Test timeout computed to be: 1500
2: MP-F4-A joint oracle PASS
2: 535 checks
2/4 Test #2: joint ............................   Passed    0.53 sec
test 3
    Start 3: fk

3: Test command: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/release/test_fk
3: Test timeout computed to be: 1500
3: MP-F4-B FK: 18330 checks PASS
3/4 Test #3: fk ...............................   Passed    0.76 sec
test 4
    Start 4: differential

4: Test command: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/release/test_differential
4: Test timeout computed to be: 1500
4: MP-F4-C differential: 74321 checks PASS
4/4 Test #4: differential .....................   Passed    1.17 sec

100% tests passed, 0 tests failed out of 4

Total Test time (real) =   4.86 sec
-- Install configuration: "Release"
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/lib/libvmar_cinestart.0.4.0.dylib
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/lib/libvmar_cinestart.0.dylib
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/lib/libvmar_cinestart.dylib
-- Up-to-date: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_cinestart
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_cinestart/differential.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_cinestart/core.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_cinestart/fk.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/include/vmar_cinestart/cinestart.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/lib/cmake/vmar_cinestart/cinTargets.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/lib/cmake/vmar_cinestart/cinTargets-release.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/lib/cmake/vmar_cinestart/vmar_cinestartConfig.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/prefix/lib/cmake/vmar_cinestart/vmar_cinestartConfigVersion.cmake
19 required A+B+C public symbols PASS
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
-- Build files have been written to: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/sanitize
[  7%] Building C object CMakeFiles/vmar_cinestart.dir/src/joint.c.o
[ 15%] Building C object CMakeFiles/vmar_cinestart.dir/src/fk.c.o
[ 23%] Building C object CMakeFiles/vmar_cinestart.dir/src/differential.c.o
[ 30%] Building C object CMakeFiles/vmar_cinestart.dir/src/core.c.o
[ 38%] Linking C shared library libvmar_cinestart.dylib
[ 38%] Built target vmar_cinestart
[ 53%] Building C object CMakeFiles/test_joint.dir/tests/test_joint.c.o
[ 53%] Building C object CMakeFiles/test_differential.dir/tests/test_differential.c.o
[ 61%] Building C object CMakeFiles/test_fk.dir/tests/test_fk.c.o
[ 69%] Building C object CMakeFiles/test_core.dir/tests/test_core.c.o
[ 76%] Linking C executable test_joint
[ 84%] Linking C executable test_core
[ 92%] Linking C executable test_fk
[100%] Linking C executable test_differential
[100%] Built target test_core
[100%] Built target test_joint
[100%] Built target test_differential
[100%] Built target test_fk
Internal ctest changing into directory: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/sanitize
UpdateCTestConfiguration  from :/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/sanitize/DartConfiguration.tcl
Parse Config file:/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/sanitize/DartConfiguration.tcl
UpdateCTestConfiguration  from :/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/sanitize/DartConfiguration.tcl
Parse Config file:/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/sanitize/DartConfiguration.tcl
Test project /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/sanitize
Constructing a list of tests
Done constructing a list of tests
Updating test list for fixtures
Added 0 tests to meet fixture requirements
Checking test dependency graph...
Checking test dependency graph end
test 1
    Start 1: core

1: Test command: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/sanitize/test_core
1: Test timeout computed to be: 1500
1: MP-F4-A core: 181 checks PASS
1/4 Test #1: core .............................   Passed    1.41 sec
test 2
    Start 2: joint

2: Test command: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/sanitize/test_joint
2: Test timeout computed to be: 1500
2: MP-F4-A joint oracle PASS
2: 535 checks
2/4 Test #2: joint ............................   Passed    0.62 sec
test 3
    Start 3: fk

3: Test command: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/sanitize/test_fk
3: Test timeout computed to be: 1500
3: MP-F4-B FK: 18330 checks PASS
3/4 Test #3: fk ...............................   Passed    0.93 sec
test 4
    Start 4: differential

4: Test command: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/sanitize/test_differential
4: Test timeout computed to be: 1500
4: MP-F4-C differential: 74321 checks PASS
4/4 Test #4: differential .....................   Passed    1.09 sec

100% tests passed, 0 tests failed out of 4

Total Test time (real) =   4.07 sec
-- The C compiler identification is AppleClang 17.0.0.17000604
-- Detecting C compiler ABI info
-- Detecting C compiler ABI info - done
-- Check for working C compiler: /Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/bin/cc - skipped
-- Detecting C compile features
-- Detecting C compile features - done
-- Configuring done
-- Generating done
-- Build files have been written to: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/consumer
[ 50%] Building C object CMakeFiles/cin_consumer.dir/consumer.c.o
[ 50%] Building C object CMakeFiles/cin_consumer_C.dir/consumer_C.c.o
[100%] Linking C executable cin_consumer_C
[100%] Linking C executable cin_consumer
[100%] Built target cin_consumer_C
[100%] Built target cin_consumer
MP-F4-B installed consumer PASS: x=2.00320145927499 y=1.36745442309046
MP-F4-C installed consumer PASS: vx=-0.448729138656985 vy=0.815117739156297
MP-F4-C 0.4.0 NATIVE PASS; evidence: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/evidence
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.CinEstArt_MP-F4-C_0.4.0 % PYTHON="$HOME/.venvs/vmar-geo/bin/python"

LIB="$PWD/build-mpf4c/prefix/lib/libvmar_cinestart.dylib"
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.CinEstArt_MP-F4-C_0.4.0 % "$PYTHON" reference/oracle.py \
    --lib "$LIB" \
    --out "$PWD/build-mpf4c/evidence/python_A.csv" \
    --full
Python independent oracle: 3648/3648 PASS; full=True
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.CinEstArt_MP-F4-C_0.4.0 % "$PYTHON" reference/oracle_fk.py \
    --lib "$LIB" \
    --out "$PWD/build-mpf4c/evidence/python_B.csv"
Python MP-F4-B RUNTIME C23 parity: 30133/30133 PASS; max_abs_error=8.44e-15
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.CinEstArt_MP-F4-C_0.4.0 % "$PYTHON" reference/oracle_diff.py \
    --lib "$LIB" \
    --out "$PWD/build-mpf4c/evidence/python_C.csv"
Python MP-F4-C RUNTIME C23: 113843/113843 PASS; max_abs_error=1.60595e-09
{'reference_FD': 22830, 'velocity': 18264, 'jacobian': 51975, 'tangent': 15195, 'native_FD': 4485, 'analytic_2R': 1089, 'contract': 5}
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.CinEstArt_MP-F4-C_0.4.0 % "$PYTHON" benchmarks/differential.py \
    --lib "$LIB" \
    --out "$PWD/build-mpf4c/evidence/benchmark_C.csv"
Benchmark C written: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0/build-mpf4c/evidence/benchmark_C.csv
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.CinEstArt_MP-F4-C_0.4.0 % cat build-mpf4c/evidence/benchmark_C.csv
bodies,nq,shape,depth,leaves,operation,directions,reps,median_us,min_us,max_us,platform,library_sha256
1,0,chain,0,1,fk,0,10,27.422,25.923,46.571,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
1,0,chain,0,1,jacobians,0,10,49.544,48.091,78.552,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
1,0,chain,0,1,velocities,1,10,42.2005,30.529,60.402,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
1,0,chain,0,1,tangents,1,10,50.6285,49.609,59.338,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
1,0,chain,0,1,tangents,8,10,55.825500000000005,54.613,60.065,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
1,0,chain,0,1,tangents,16,10,61.093999999999994,60.341,68.12,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
1,0,chain,0,1,tangents,32,10,73.967,72.449,77.514,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
1,0,tree,0,1,fk,0,10,26.6165,26.236,30.157,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
1,0,tree,0,1,jacobians,0,10,49.585,48.33,54.026,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
1,0,tree,0,1,velocities,1,10,48.114000000000004,32.814,112.233,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
1,0,tree,0,1,tangents,1,10,56.8155,54.453,160.888,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
1,0,tree,0,1,tangents,8,10,89.868,65.542,322.965,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
1,0,tree,0,1,tangents,16,10,141.0825,83.035,728.642,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
1,0,tree,0,1,tangents,32,10,133.1765,83.701,405.844,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
16,15,chain,15,1,fk,0,10,446.2725,437.458,774.916,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
16,15,chain,15,1,jacobians,0,10,944.717,730.58,2106.651,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
16,15,chain,15,1,velocities,1,10,741.928,679.376,811.103,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
16,15,chain,15,1,tangents,1,10,1211.2835,760.537,2714.803,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
16,15,chain,15,1,tangents,8,10,1145.783,812.006,1476.062,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
16,15,chain,15,1,tangents,16,10,1085.991,886.01,1802.982,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
16,15,chain,15,1,tangents,32,10,1569.883,1105.072,2206.613,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
16,15,tree,4,8,fk,0,10,513.4045,436.964,606.918,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
16,15,tree,4,8,jacobians,0,10,785.375,540.006,1225.889,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
16,15,tree,4,8,velocities,1,10,747.1405,671.378,1230.555,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
16,15,tree,4,8,tangents,1,10,858.37,590.912,1539.334,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
16,15,tree,4,8,tangents,8,10,628.465,595.325,737.521,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
16,15,tree,4,8,tangents,16,10,1035.0865,656.223,1315.817,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
16,15,tree,4,8,tangents,32,10,799.0935,777.662,1499.938,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
17,16,chain,16,1,fk,0,10,551.171,465.984,1047.057,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
17,16,chain,16,1,jacobians,0,10,810.4175,777.455,1520.028,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
17,16,chain,16,1,velocities,1,10,741.4575,723.223,1584.019,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
17,16,chain,16,1,tangents,1,10,1060.948,806.221,1596.565,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
17,16,chain,16,1,tangents,8,10,1982.68,1013.055,5478.569,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
17,16,chain,16,1,tangents,16,10,1125.0210000000002,947.366,1434.85,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
17,16,chain,16,1,tangents,32,10,1305.3805,1092.629,2571.679,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
17,16,tree,4,9,fk,0,10,473.134,466.67,2292.792,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
17,16,tree,4,9,jacobians,0,10,558.011,552.697,605.766,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
17,16,tree,4,9,velocities,1,10,990.5980000000001,715.958,2262.698,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
17,16,tree,4,9,tangents,1,10,594.9875,561.471,1618.707,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
17,16,tree,4,9,tangents,8,10,965.3310000000001,652.759,1672.962,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
17,16,tree,4,9,tangents,16,10,1037.6644999999999,729.291,1425.752,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
17,16,tree,4,9,tangents,32,10,1015.105,818.251,1527.184,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
64,63,chain,63,1,fk,0,10,1914.951,1775.905,3571.101,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
64,63,chain,63,1,jacobians,0,10,3231.075,2988.049,5112.096,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
64,63,chain,63,1,velocities,1,10,3285.059,2823.94,4253.301,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
64,63,chain,63,1,tangents,1,10,3212.9885,3054.918,5269.859,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
64,63,chain,63,1,tangents,8,10,3949.3590000000004,3322.463,5048.282,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
64,63,chain,63,1,tangents,16,10,5026.856,3532.705,20193.002,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
64,63,chain,63,1,tangents,32,10,4654.5005,4181.246,6348.932,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
64,63,tree,6,32,fk,0,10,2006.0425,1791.139,4093.353,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
64,63,tree,6,32,jacobians,0,10,1992.4085,1875.021,2937.733,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
64,63,tree,6,32,velocities,1,10,3365.2709999999997,2755.85,5761.886,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
64,63,tree,6,32,tangents,1,10,2463.0874999999996,1940.038,3094.309,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
64,63,tree,6,32,tangents,8,10,2324.1825,2166.424,3270.808,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
64,63,tree,6,32,tangents,16,10,3066.48,2439.807,6142.893,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
64,63,tree,6,32,tangents,32,10,3184.8824999999997,2918.425,4545.66,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
128,127,chain,127,1,fk,0,10,4761.386,3621.201,8885.26,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
128,127,chain,127,1,jacobians,0,10,6885.075,6035.663,8924.705,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
128,127,chain,127,1,velocities,1,10,6177.6205,5610.371,10931.035,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
128,127,chain,127,1,tangents,1,10,6867.187,6024.813,7776.166,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
128,127,chain,127,1,tangents,8,10,8034.5895,6886.239,19030.417,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
128,127,chain,127,1,tangents,16,10,8348.121,7082.209,12011.23,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
128,127,chain,127,1,tangents,32,10,9903.2275,8348.73,10903.171,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
128,127,tree,7,64,fk,0,10,3793.6695,3498.116,5540.362,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
128,127,tree,7,64,jacobians,0,10,4820.9505,3689.71,16062.764,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
128,127,tree,7,64,velocities,1,10,6209.8330000000005,5626.389,8543.67,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
128,127,tree,7,64,tangents,1,10,4257.818499999999,3813.668,5844.86,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
128,127,tree,7,64,tangents,8,10,5402.978,4266.721,8911.647,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
128,127,tree,7,64,tangents,16,10,5760.959999999999,4667.991,10300.724,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
128,127,tree,7,64,tangents,32,10,7403.3135,5472.209,14877.602,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
256,255,chain,255,1,fk,0,10,8532.233,7727.965,9810.582,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
256,255,chain,255,1,jacobians,0,10,13895.8485,13093.092,17944.376,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
256,255,chain,255,1,velocities,1,10,13532.688,12684.078,22824.077,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
256,255,chain,255,1,tangents,1,10,14044.213,13188.296,16457.134,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
256,255,chain,255,1,tangents,8,10,15509.9005,13739.331,28480.91,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
256,255,chain,255,1,tangents,16,10,17142.9335,16650.246,21899.329,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
256,255,chain,255,1,tangents,32,10,19801.4655,17990.38,29422.128,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
256,255,tree,8,128,fk,0,10,8579.532500000001,7394.403,10062.838,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
256,255,tree,8,128,jacobians,0,10,9330.8685,7926.945,21788.7,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
256,255,tree,8,128,velocities,1,10,12985.9875,12107.107,14152.152,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
256,255,tree,8,128,tangents,1,10,9334.21,7552.624,18440.43,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
256,255,tree,8,128,tangents,8,10,9644.529,8178.962,12483.702,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
256,255,tree,8,128,tangents,16,10,10943.621,9449.048,12530.119,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
256,255,tree,8,128,tangents,32,10,13300.7765,11446.999,21304.469,macOS-15.7.9-x86_64-i386-64bit-Mach-O,d86afab3362aea4a8c417b7f28be0df05f643c2318b5269bbcb6290773fceaa3
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.CinEstArt_MP-F4-C_0.4.0 % 
```