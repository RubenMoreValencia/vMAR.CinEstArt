```
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/prefix/lib/cmake/vmar_geoalgspa/vmar_geoalgspaConfig.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/prefix/lib/cmake/vmar_geoalgspa/vmar_geoalgspaConfigVersion.cmake
Dependencies installed: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/prefix
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.CinEstArt_MP-F4-B_0.3.0 % bash scripts/validar_mpf4b_c23.sh native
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
-- Build files have been written to: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/release
[ 30%] Building C object CMakeFiles/vmar_cinestart.dir/src/joint.c.o
[ 30%] Building C object CMakeFiles/vmar_cinestart.dir/src/fk.c.o
[ 30%] Building C object CMakeFiles/vmar_cinestart.dir/src/core.c.o
[ 40%] Linking C shared library libvmar_cinestart.dylib
[ 40%] Built target vmar_cinestart
[ 50%] Building C object CMakeFiles/test_joint.dir/tests/test_joint.c.o
[ 60%] Building C object CMakeFiles/test_core.dir/tests/test_core.c.o
[ 70%] Building C object CMakeFiles/test_fk.dir/tests/test_fk.c.o
[ 80%] Linking C executable test_joint
[ 90%] Linking C executable test_core
[ 90%] Built target test_joint
[100%] Linking C executable test_fk
[100%] Built target test_core
[100%] Built target test_fk
Internal ctest changing into directory: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/release
UpdateCTestConfiguration  from :/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/release/DartConfiguration.tcl
Parse Config file:/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/release/DartConfiguration.tcl
UpdateCTestConfiguration  from :/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/release/DartConfiguration.tcl
Parse Config file:/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/release/DartConfiguration.tcl
Test project /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/release
Constructing a list of tests
Done constructing a list of tests
Updating test list for fixtures
Added 0 tests to meet fixture requirements
Checking test dependency graph...
Checking test dependency graph end
test 1
    Start 1: core

1: Test command: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/release/test_core
1: Test timeout computed to be: 1500
1: MP-F4-A core: 181 checks PASS
1/3 Test #1: core .............................   Passed    1.92 sec
test 2
    Start 2: joint

2: Test command: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/release/test_joint
2: Test timeout computed to be: 1500
2: MP-F4-A joint oracle PASS
2: 535 checks
2/3 Test #2: joint ............................   Passed    0.49 sec
test 3
    Start 3: fk

3: Test command: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/release/test_fk
3: Test timeout computed to be: 1500
3: MP-F4-B FK: 18330 checks PASS
3/3 Test #3: fk ...............................   Passed    0.60 sec

100% tests passed, 0 tests failed out of 3

Total Test time (real) =   3.02 sec
-- Install configuration: "Release"
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/prefix/lib/libvmar_cinestart.0.3.0.dylib
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/prefix/lib/libvmar_cinestart.0.dylib
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/prefix/lib/libvmar_cinestart.dylib
-- Up-to-date: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/prefix/include
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/prefix/include/vmar_cinestart
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/prefix/include/vmar_cinestart/core.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/prefix/include/vmar_cinestart/fk.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/prefix/include/vmar_cinestart/cinestart.h
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/prefix/lib/cmake/vmar_cinestart/cinTargets.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/prefix/lib/cmake/vmar_cinestart/cinTargets-release.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/prefix/lib/cmake/vmar_cinestart/vmar_cinestartConfig.cmake
-- Installing: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/prefix/lib/cmake/vmar_cinestart/vmar_cinestartConfigVersion.cmake
14 required A+B public symbols PASS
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
-- Build files have been written to: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/sanitize
[ 10%] Building C object CMakeFiles/vmar_cinestart.dir/src/joint.c.o
[ 20%] Building C object CMakeFiles/vmar_cinestart.dir/src/core.c.o
[ 30%] Building C object CMakeFiles/vmar_cinestart.dir/src/fk.c.o
[ 40%] Linking C shared library libvmar_cinestart.dylib
[ 40%] Built target vmar_cinestart
[ 50%] Building C object CMakeFiles/test_core.dir/tests/test_core.c.o
[ 60%] Building C object CMakeFiles/test_fk.dir/tests/test_fk.c.o
[ 70%] Building C object CMakeFiles/test_joint.dir/tests/test_joint.c.o
[ 80%] Linking C executable test_joint
[ 90%] Linking C executable test_core
[100%] Linking C executable test_fk
[100%] Built target test_joint
[100%] Built target test_core
[100%] Built target test_fk
Internal ctest changing into directory: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/sanitize
UpdateCTestConfiguration  from :/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/sanitize/DartConfiguration.tcl
Parse Config file:/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/sanitize/DartConfiguration.tcl
UpdateCTestConfiguration  from :/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/sanitize/DartConfiguration.tcl
Parse Config file:/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/sanitize/DartConfiguration.tcl
Test project /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/sanitize
Constructing a list of tests
Done constructing a list of tests
Updating test list for fixtures
Added 0 tests to meet fixture requirements
Checking test dependency graph...
Checking test dependency graph end
test 1
    Start 1: core

1: Test command: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/sanitize/test_core
1: Test timeout computed to be: 1500
1: MP-F4-A core: 181 checks PASS
1/3 Test #1: core .............................   Passed    1.48 sec
test 2
    Start 2: joint

2: Test command: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/sanitize/test_joint
2: Test timeout computed to be: 1500
2: MP-F4-A joint oracle PASS
2: 535 checks
2/3 Test #2: joint ............................   Passed    0.62 sec
test 3
    Start 3: fk

3: Test command: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/sanitize/test_fk
3: Test timeout computed to be: 1500
3: MP-F4-B FK: 18330 checks PASS
3/3 Test #3: fk ...............................   Passed    0.95 sec

100% tests passed, 0 tests failed out of 3

Total Test time (real) =   3.07 sec
-- The C compiler identification is AppleClang 17.0.0.17000604
-- Detecting C compiler ABI info
-- Detecting C compiler ABI info - done
-- Check for working C compiler: /Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/bin/cc - skipped
-- Detecting C compile features
-- Detecting C compile features - done
-- Configuring done
-- Generating done
-- Build files have been written to: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/consumer
[ 50%] Building C object CMakeFiles/cin_consumer.dir/consumer.c.o
[100%] Linking C executable cin_consumer
[100%] Built target cin_consumer
MP-F4-B installed consumer PASS: x=2.00320145927499 y=1.36745442309046
MP-F4-B 0.3.0 NATIVE PASS; evidence: /Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0/build-mpf4b/evidence
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.CinEstArt_MP-F4-B_0.3.0 % PYTHON="$HOME/.venvs/vmar-geo/bin/python"

LIB="$PWD/build-mpf4b/prefix/lib/libvmar_cinestart.dylib"
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.CinEstArt_MP-F4-B_0.3.0 % "$PYTHON" reference/oracle.py \
    --lib "$LIB" \
    --out "$PWD/build-mpf4b/evidence/python_A.csv" \
    --full
Python independent oracle: 3648/3648 PASS; full=True
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.CinEstArt_MP-F4-B_0.3.0 % "$PYTHON" reference/oracle_fk.py \
    --lib "$LIB" \
    --out "$PWD/build-mpf4b/evidence/python_B.csv"
Python MP-F4-B RUNTIME C23 parity: 30133/30133 PASS; max_abs_error=8.44e-15
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.CinEstArt_MP-F4-B_0.3.0 % "$PYTHON" benchmarks/fk.py \
    --lib "$LIB" \
    --out "$PWD/build-mpf4b/evidence/benchmark_fk.csv"
```