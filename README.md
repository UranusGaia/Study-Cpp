# C++ Study

A structured workspace for learning C++ from C++98 to C++23, with standard library coverage.

## Build

```bash
# First time
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j$(nproc)

# Subsequent rebuilds (CMake auto-detects new .cpp files via CONFIGURE_DEPENDS)
cmake --build build -j$(nproc)
```

> **CMake**: use your system cmake, or run `~/cmake/bin/cmake` (downloaded to home dir).

All binaries land in `build/bin/`.

## Run a file

Target names mirror the file path with `/` replaced by `__`:

```bash
./build/bin/standards__cpp11__03_move_semantics
./build/bin/stdlib__containers__vector
./build/bin/stdlib__concurrency__threads
```

## Add a new file

Just create a `.cpp` file anywhere in the tree — the next build picks it up automatically:

```bash
# Example: new C++20 experiment
cat > standards/cpp20/05_my_test.cpp << 'EOF'
#include <iostream>
int main() { std::cout << "hello\n"; }
EOF
cmake --build build -j$(nproc)
./build/bin/standards__cpp20__05_my_test
```

## Structure

```
standards/
├── cpp98/      C++98: RAII, rule-of-three, templates, functors
├── cpp11/      C++11: auto, lambdas, move semantics, smart pointers, variadic templates
├── cpp14/      C++14: generic lambdas, variable templates, relaxed constexpr
├── cpp17/      C++17: structured bindings, if constexpr, optional/variant/any, fold expressions
├── cpp20/      C++20: concepts, ranges, coroutines, spaceship operator
└── cpp23/      C++23: deducing this, ranges::to, views::zip/enumerate/chunk (GCC 14+ for some)

stdlib/
├── containers/     vector, array+span, map, set, list/deque/stack/queue
├── algorithms/     sorting/searching, transforming, querying
├── strings/        string, string_view, regex
├── memory/         unique_ptr, shared_ptr+weak_ptr
├── utilities/      optional/variant/any, pair/tuple
├── numerics/       limits, <numbers>, cmath, random, bit ops
├── io/             streams+formatting, filesystem
├── concurrency/    threads, mutex+cv, atomic+future
├── ranges/         range views, lazy pipelines, custom views
└── type_traits/    queries, transformations, SFINAE, enable_if
```

## Compiler requirements

| Feature                       | Min compiler    |
|-------------------------------|-----------------|
| C++98–C++20 examples          | GCC 13+ ✓       |
| `std::string::contains`       | GCC 13 (C++23)  |
| `std::views::zip/enumerate`   | GCC 13 (C++23)  |
| Deducing `this` (P0847R7)     | GCC 14+         |
| `std::ranges::to`             | GCC 14+         |

## Resources

- https://en.cppreference.com — canonical reference for every standard library facility
- https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines — style guidelines
- Effective Modern C++ (Scott Meyers) — C++11/14 idioms
- C++ Concurrency in Action (Anthony Williams) — threading and atomics
