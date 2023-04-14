
Lets say our new project is called `facto` and we're going to define a class that computes factorial of small integers.

# [] Step0 : Replicate!

Clone or fork [fixed-size-string-buffer](https://github.com/d-e-e-p/fixed-size-string-buffer) and first validate that without *any* modifications `make all` works.
You might have to get your environment to resemble one of the runners with latest setup.

```bash
git clone https://github.com/d-e-e-p/fixed-size-string-buffer
cd fixed-size-string-buffer
make all
```

Then checkin fork of project and push to validate actions using [.github/workflows/ci.yml](.github/workflows/ci.yml) execute correctly.
For the steps below, results from ci.yml should be checked after every push.

# [] Step1 : Create standalone/include files

Edit `factorial.h` and `main.cpp` to look like:

<big><pre>
├── [Makefile](Makefile)
├── include
│   └── lmath
│       └── [factorial.h](include/lmath/factorial.h)
├── source
│   └── [factorial.cpp](source/factorial.cpp)
└── standalone
.   ├── [CMakeLists.txt](standalone/CMakeLists.txt)
.   └── source
.       └── [main.cpp](standalone/source/main.cpp)
</pre></big>

No change is needed in `standalone/CMakeLists.txt` for single-include library.
In this case factorial is built in separate .h and .cpp files, so the modidied
`CMakeLists.txt` has an `add_library` command. 
if `main.cpp` needs external libraries, they need to be found and added to this list
using `find_package` or `CPMAddPackage`

There is an example in this `CMakeLists.txt` of adding the boost library as an example.
The standalone routine has been renamed from demo to main, so we need to change the default
program run after debug/release in the `Makefile` from:

```bash
./build/debug/bin/demo
```

to:

```bash
./build/debug/bin/main 10
```

the test standalone program `main` is run with the argument `10` . So `make debug` should produce something like:

```bash
cmake -S standalone -B build/debug -DCMAKE_BUILD_TYPE=Debug
-- The CXX compiler identification is AppleClang 14.0.3.14030022
-- Detecting CXX compiler ABI info
-- Detecting CXX compiler ABI info - done
-- Check for working CXX compiler: /Library/Developer/CommandLineTools/usr/bin/c++ - skipped
-- Detecting CXX compile features
-- Detecting CXX compile features - done
Clang-Tidy finished setting up.
Cppcheck finished setting up.
INFO adding target main from /U/d/f.wiki/standalone/source/main.cpp
-- enable_sanitizer: Address
-- Testing with Address sanitizer
--   Building with Address sanitizer
-- Sanitizer flags:  -fsanitize=address
--  Building with  -fsanitize=address
-- Configuring done
-- Generating done
-- Build files have been written to: /U/d/f.wiki/build/debug
cmake --build build/debug --config Debug
[ 50%] Building CXX object CMakeFiles/main.dir/source/main.cpp.o
/U/d/f.wiki/standalone/source/main.cpp:14:20: warning: implicit conversion changes signedness: 'int' to 'uint32_t' (aka 'unsigned int') [clang-diagnostic-sign-conversion]
    uint32_t num = atoi(argv[1]);
             ~~~   ^~~~~~~~~~~~~
Checking /U/d/f.wiki/standalone/source/main.cpp ...
/U/d/f.wiki/standalone/source/main.cpp:14:20: warning: implicit conversion changes signedness: 'int' to 'uint32_t' (aka 'unsigned int') [-Wsign-conversion]
    uint32_t num = atoi(argv[1]);
             ~~~   ^~~~~~~~~~~~~
1 warning generated.
[100%] Linking CXX executable bin/main
[100%] Built target main
./build/debug/bin/main 10
 10! = 3628800
```

# [] Step2 : Build testbench

setup the test dir to look like this, including the changes in these 2 files:

<big><pre>
└── test
.   ├── [CMakeLists.txt](test/CMakeLists.txt)
.   └── source
.       └── [010-TestCase.cpp](source/010-TestCase.cpp)
</pre></big>

As a demo, [Catch2](https://github.com/catchorg/Catch2) is used instead of Google Test.
Really the only lines that need alterations are:

```bash
CPMAddPackage("gh:catchorg/Catch2@3.3.2")
...
target_link_libraries(${PROJECT_NAME} Catch2::Catch2WithMain)
```

`make test` should pass with something like:
```bash
1: ===============================================================================
1: All tests passed (5 assertions in 2 test cases)
1:
1/1 Test #1: tests ............................   Passed    0.15 sec
```

# [] Step3 : Run benchmark

Again, just for variety, Catch2 is used for benchmarking. this requires a small change in `Makefile` 
where the `unit_bench` command has to be given test to run, ie `unit_bench "*"` runs all tests.

boost is commented out as requirement as in `CMakeLists.txt` :

<big><pre>
├── bench
│   ├── [CMakeLists.txt](bench/CMakeLists.txt)
│   └── source
│       └── [bench_fib.cpp](bench/source/bench_fib.cpp)
</pre></big>

`make bench` should spit out something like:

```bash
./build/bench/bin/unit_bench "*"
Filters: "*"
Randomness seeded to: 737927885

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
unit_bench is a Catch2 v3.3.2 host application.
Run with -? for options

-------------------------------------------------------------------------------
Benchmark Fibonacci
-------------------------------------------------------------------------------
/U/d/f.wiki/bench/source/bench_fib.cpp:10
...............................................................................

benchmark name                       samples       iterations    estimated
                                     mean          low mean      high mean
                                     std dev       low std dev   high std dev
-------------------------------------------------------------------------------
fibonacci 10                                   100         54645          0 ns
                                       0.310592 ns   0.310278 ns   0.311217 ns
                                     0.00217671 ns 0.00129762 ns 0.00369103 ns

...
```

# [] Step4 : Run Coverage

`make coverage` should run correctly using test infrastructure to produce:

```bash

Directory        Line Coverage      Functions coverage
include/lmath	 100.0 %	2 / 2	100.0 %	1 / 1 
test/source	     100.0 %	9 / 9	100.0 %	4 / 4

```

Good luck getting that on a real project.

# [] Step5: Setup cmake install process

Update [install/CMakeLists.txt](install/CMakeLists.txt) with new project name/version and run `make install`
For a header-only library there are no changes needed: see [PackageProject.cmake](https://github.com/TheLartians/PackageProject.cmake) for all the settings.

Single-header-only library is relatively easy to install.  
For more complex cases there should be a step that tries to test the installed version of library.
Running `make validate` runs standalone code against installed location.

# [] Step6: Generate Documentation

Update 'CMakeLists.txt' with project info. You might have to change last line of `Doxyfile` from 
`M_SHOW_UNDOCUMENTED = NO` to `M_SHOW_UNDOCUMENTED = YES` to see all the files that don't have
the special `\\\ @` type tags.

<big><pre>
docs/
├── [CMakeLists.txt](docs/CMakeLists.txt)
├── [Doxyfile](docs/Doxyfile)
├── conf.py
└── pages
.   └── about.dox
</pre></big>

# [] Step7: Copy dot files

There are some dot files in the project that help with error detection and formatting:
- `.ycm_extra_conf.py` : settings for [YouCompleteMe](http://ycm-core.github.io/YouCompleteMe/)
- `.clang-tidy` : config for C++ linter tool [Clang-Tidy](https://clang.llvm.org/extra/clang-tidy/)
- `.clang-format`:  auto format code using [ClangFormat](https://clang.llvm.org/docs/ClangFormat.html)

# [] The End

