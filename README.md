# Test Framework

A lightweight unit testing framework for C, built from scratch.

The goal of this project is to provide a simple, easy-to-use testing framework while learning how real testing frameworks are designed internally.

## Features

- Automatic test registration
- Dynamic test registry
- Simple `TEST()` macro
- Assertion macros
- Test runner
- Test reporting
- Test suites
- Test timing
- Test disabling and enabling
- Suite filtering
- Shared library support
- Memory Management
- Clean public API

---

## Project Structure

```
.
├── include/
│   └── test_framework          
│        └── api.h          # Public API
├── src/
│   ├── internal/
│   │    ├── registry.h
│   │    ├── reporter.h
│   │    ├── runner.h
│   │    ├── test_internal.h
│   │    ├── suite.h
│   │    └── timer.h
│   ├── assertions.c
│   ├── registry.c
│   ├── reporter.c
│   ├── runner.c
│   ├── timer.c
│   ├── suite.c
│   ├── filter.c
│   └── test_internal.c
├── example/
│   └── simple_test.c
├── test/
│   └── suite_test.c
└── CMakeLists.txt
```

---

## Building

Clone the repository:

```bash
git clone https://github.com/Ayham133/test-framework.git
cd test-framework
```

Configure the project:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
```

Build:

```bash
cmake --build build
```

---

## Writing Tests

Include the public header:

```c
#include <test.h>
```

Create a test:

```c
TEST(add, Math)
{
    EXPECT_TRUE(2 + 2 == 4);
}
```

Run all registered tests, then end the test session (this frees its memory):

```c
int main(void)
{
    run_all_tests();
    end_tests();
}
```

---

## Disabling Tests

Include the public header:

```c
#include <test.h>
```

Create a test:

```c
TEST(add, Math)
{
    EXPECT_TRUE(2 + 2 == 4);
}
```

Disable tests before running them:

```c
int main(void)
{
    disable("add");

    run_all_tests();
    end_tests();
}
```

---

## Filtering Suites

Include the public header:

```c
#include <test.h>
```

Create a test:

```c
TEST(add, Math)
{
    EXPECT_TRUE(2 + 2 == 4);
}

TEST(true, Bool)
{
    EXPECT_TRUE(true);
}

TEST(null, Pointers)
{
    EXPECT_NULL(NULL);
}
```

Filter the Math and Bool suites:

```c
int main(void)
{

    SuiteGroup *group = suite_group_init();
    suite_group_add(group, "Bool");
    suite_group_add(group, "Math");

    filter_suite_group(group);
    run_all_tests();
    end_tests();
    return EXIT_SUCCESS;
}
```

Filter one suite:

```c
int main(void)
{
    filter_suite("Bool");
    run_all_tests();
    end_tests();
    return EXIT_SUCCESS;
}
```

---

## Example Output

```text
=========================================================
Running Tests
=========================================================
[RUN      ]  equals [Math]
[     PASS]  equals (0.004 ms)

[RUN      ]  eq_int [EQ]
        Assertion failed
        Expected the expression "max(2, 1)" to equal:
                1
        Actual value of the expression "max(2, 1)":
                2
        File: example/simple_test.c, at line: 22

[     FAIL]  eq_int

=========================================================
Total tests: 2
Passed: 1
Failed: 1
Disabled: 0
=========================================================
```

---

## Assertions

Currently implemented:

- `EXPECT_TRUE(expression)`
- `EXPECT_FALSE(expression)`
- `EXPECT_NULL(pointer)`
- `EXPECT_NOT_NULL(pointer)`
- `EXPECT_EQ_INT(val1, val2)`
- `EXPECT_EQ_INT32(val1, val2)`
- `EXPECT_EQ_INT64(val1, val2)`
- `EXPECT_NE_INT(val1, val2)`
- `EXPECT_NE_INT32(val1, val2)`
- `EXPECT_NE_INT64(val1, val2)`
- `EXPECT_EQ_STR(str1, str2)`
- `EXPECT_NE_STR(str1, str2)`

---

## Deprecations

The following are deprecated since v0.6.0 and will be removed in v0.7.0:

| Deprecated | Use instead |
| --- | --- |
| `ASSERT_TRUE(expression)` | `EXPECT_TRUE(expression)` |
| `ASSERT_FALSE(expression)` | `EXPECT_FALSE(expression)` |
| `ASSERT_NULL(expression)` | `EXPECT_NULL(expression)` |
| `ASSERT_NOT_NULL(expression)` | `EXPECT_NOT_NULL(expression)` |
| `ASSERT_EQ_INT(a, b)` | `EXPECT_EQ_INT(a, b)` |
| `ASSERT_EQ_STR(a, b)` | `EXPECT_EQ_STR(a, b)` |
| `ASSERT_NOT_EQ_STR(a, b)` | `EXPECT_NE_STR(a, b)` |
| `test_assert_true()` | `test_expect_true()` |
| `test_assert_false()` | `test_expect_false()` |
| `test_assert_eq_str()` | `test_expect_eq_str()` |
| `test_assert_not_eq_str()` | `test_expect_not_eq_str()` |
| `test_assert_null()` | `test_expect_null()` |
| `test_assert_not_null()` | `test_expect_not_null()` |
| `test_assert_eq_int()` | `test_expect_eq_int()` |

The old names still work and behave as before, but supported compilers and editors show a deprecation warning.

To disable deprecation warnings, define the following macro **before** including the header file:

```c

#define API_DISABLE_DEPRECATION_WARNINGS // <--- Will disable any deprecation.

#include <test.h> // <--- Including the test.h library

```

---

## Function in the public API

Currently implemented:

- `void register_test(const char *name, const char *suit, void(*function)(void));`
- `void disable(const char *name);`
- `void enable(const char *name);`
- `SuiteGroup *suite_group_init();`
- `void filter_suite(const char *suite);`
- `void filter_suite_group(SuiteGroup *group);`
- `bool suite_group_add(SuiteGroup *suite_group, const char *suite);`
- `bool run_all_tests(void);`
- `void end_tests(void);`

---

## Design

The framework is composed of several independent modules:

```
TEST()
   │
   ▼
Automatic Registration
   │
   ▼
Registry
   │
   ▼
Runner
   │
   ▼
Assertions
   │
   ▼
Reporter
```

The user only interacts with the public API exposed by `test.h`.

---

## Requirements

- C99 or newer
- CMake 3.10+

---

## Version

Current version:

```
v0.6.0
```

---

## Changelog

### v0.6.0

- Added `EXPECT_TRUE` and `EXPECT_FALSE`.
- Added `EXPECT_NULL` and `EXPECT_NOT_NULL`.
- Added `EXPECT_EQ_INT32`, `EXPECT_EQ_INT64`, and `EXPECT_EQ_INT`.
- Added `EXPECT_NE_INT32`, `EXPECT_NE_INT64`, and `EXPECT_NE_INT`.
- Added `EXPECT_EQ_STR` and `EXPECT_NE_STR`.
- Deprecated `ASSERT_TRUE` and `ASSERT_FALSE`.
- Deprecated `ASSERT_NULL` and `ASSERT_NOT_NULL`.
- Deprecated `ASSERT_EQ_STR` and `ASSERT_NOT_EQ_STR`.
- Deprecated `ASSERT_EQ_INT`

---

## Future Plans

- Additional assertion macros
- Fixtures (setup/teardown)

---

## License

This project is licensed under the MIT License.
