# How to use this project as a template

Lets say the new project is called `Fac` and you're going to use the `lmath` namespace to define a class that computes
factorial of large integers, eg 100! 

## []Step1 : edit the standalone and include

First validate that without any modifications `make all` works.  Then edit the files `factorial.h` and `main.cpp` to look like this:

<big><pre>
├── [Makefile](Makefile)
├── include
│   └── lmath
│       └── [factorial.h](include/lmath/factorial.h)
└── standalone
    ├── [CMakeLists.txt](standalone/CMakeLists.txt)
    └── source
        └── [main.cpp](standalone/source/main.cpp)
</pre></big>

No change is needed in `standalone/CMakeLists.txt` unless `main.cpp` needs external libraries.
There is an example in this `CMakeLists.txt` of adding the boost library as an example.
The standalone routine has been renamed from demo to main, so we need to change the default
program run by the `Makefile` from:

```bash
./build/debug/bin/demo
```

to:

```bash
./build/debug/bin/main 10
```

where the test standalone program `main` is run with the argument `10` . So `make debug` should produce something like:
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

## []Step2 : Build testbench

setup the test dir to look like this, including the changes in these 2 files:

<big><pre>
└── test
    ├── [CMakeLists.txt](test/CMakeLists.txt)
    └── source
        └── [010-TestCase.cpp](source/010-TestCase.cpp)
</pre></big>

As a demo, [Catch2](https://github.com/catchorg/Catch2) is used instead of Google Test.
Really the only lines that need alterations are:

```bash
CPMAddPackage("gh:catchorg/Catch2@3.3.2")
...
target_link_libraries(${PROJECT_NAME} Catch2::Catch2WithMain)
```

`make test` should fail with some passing tests but eventually failing because Factorial(0) != 1

## []Step3 : Build benchmark



