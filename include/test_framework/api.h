#ifndef API_H
#define API_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 *  Deprecation Macros
 */
#if defined(API_DISABLE_DEPRECATION_WARNINGS)
#  define API_DEPRECATED(msg)
// for C23
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L 
#  define API_DEPRECATED(msg) [[deprecated(msg)]]
// for GCC compiler
#elif defined(__GNUC__) || defined(__clang__)
#  define API_DEPRECATED(msg) __attribute__((deprecated(msg)))
// for MS compiler
#elif defined(_MSC_VER)
#  define API_DEPRECATED(msg) __declspec(deprecated(msg))
// any other unkown compiler
#else
#  define API_DEPRECATED(msg)
#endif

#define TEST(name, suite)                    \
    void test_##name(void);             \
    \
    static void register_##name(void)   \
    __attribute__((constructor));       \
    \
    static void register_##name(void)   \
    {                                   \
        register_test(#name, #suite, test_##name); \
    }                                   \
    \
    void test_##name(void)


#define REGISTER_TEST(name) \
    register_test(name, #name)

/*
 *
 *==================== Booleans Assertions ====================
 *
 */

// Deprecated Macro
#define ASSERT_TRUE(condition)  \
    test_assert_true((condition), #condition, __FILE__, __LINE__)

// Deprecated Macro
#define ASSERT_FALSE(condition) \
    test_assert_false((condition), #condition, __FILE__, __LINE__)

#define EXPECT_TRUE(condition)  \
    test_expect_true((condition), #condition, __FILE__, __LINE__)

#define EXPECT_FALSE(condition) \
    test_expect_false((condition), #condition, __FILE__, __LINE__)


/*
 *
 *==================== Pointers Assertions ====================
 *
 */

// Deprecated Macro
#define ASSERT_NULL(pointer)    \
    test_assert_null((pointer), #pointer, __FILE__, __LINE__)

// Deprecated Macro
#define ASSERT_NOT_NULL(pointer)   \
    test_assert_not_null((pointer), #pointer, __FILE__, __LINE__)

#define EXPECT_NULL(pointer) \
    test_expect_null((pointer), #pointer, __FILE__, __LINE__)

#define EXPECT_NOT_NULL(pointer) \
    test_expect_not_null((pointer), #pointer, __FILE__, __LINE__)

/*
 *
 *==================== Integer Assertions ====================
 *
 */
// Deprecated Macro
#define ASSERT_EQ_INT(val1, val2)  \
    test_assert_eq_int((val1), #val1, val2, __FILE__, __LINE__)

#define EXPECT_EQ_INT(val1, val2)  \
    test_expect_eq_int((val1), #val1, val2, __FILE__, __LINE__)

#define EXPECT_EQ_INT32(val1, val2)  \
    test_expect_eq_int32((val1), #val1, val2, __FILE__, __LINE__)

#define EXPECT_EQ_INT64(val1, val2)  \
    test_expect_eq_int64((val1), #val1, val2, __FILE__, __LINE__)

#define EXPECT_NE_INT(val1, val2)   \
    test_expect_ne_int((val1), #val1, val2, __FILE__, __LINE__)

#define EXPECT_NE_INT32(val1, val2)   \
    test_expect_ne_int32((val1), #val1, val2, __FILE__, __LINE__)

#define EXPECT_NE_INT64(val1, val2)   \
    test_expect_ne_int64((val1), #val1, val2, __FILE__, __LINE__)

/*
 *
 *==================== String Assertions ====================
 *
 */
// Deprecated Macro
#define ASSERT_EQ_STR(condition, expected) \
    test_assert_eq_str((condition), (expected), __FILE__, __LINE__)

// Deprecated Macro
#define ASSERT_NOT_EQ_STR(condition, expected) \
    test_assert_not_eq_str((condition), (expected), __FILE__, __LINE__)

#define EXPECT_EQ_STR(condition, expected) \
    test_expect_eq_str((condition), (expected), __FILE__, __LINE__)

#define EXPECT_NOT_EQ_STR(condition, expected) \
    test_expect_not_eq_str((condition), (expected), __FILE__, __LINE__)

#ifdef __cplusplus
extern "C"{
#endif
    typedef void (*TestFunction)(void);

    typedef struct Test Test;

    typedef struct SuiteGroup SuiteGroup;

    /**
     * @brief       Build test, assertion an int equation test with the equation and the expected resutls.
     *
     * @param[in] val1         The condition to test for.
     * @param[in] val1_str     The stringfied version of the condition, used for output.
     * @param[in] val2         The actual expected resutls for the equation.
     * @param[in] file         The name of the file.
     * @param[in] line         The line number.
     *
     * @note    This function will edit the status of the current_test variable in src/test_internal.c file.
     */
    void test_expect_eq_int(int val1, const char *val1_str, int val2, const char *file, int line);

    /**
     * @deprecated Since 0.6.0, will be removed in 0.7.0. Use EXPECT_EQ_INT() / test_expect_eq_int instead.
     */
    API_DEPRECATED("use EXPECT_EQ_INT() instead of ASSERT_EQ_INT()")
    void test_assert_eq_int(int val1, const char *val1_str, int val2, const char *file, int line);

    /**
     * @brief       Build test, Expect val1 and val2 to be equal.
     *
     * @param[in] val1         The condition to test for.
     * @param[in] val1_str     The stringfied version of the condition, used for output.
     * @param[in] val2         The actual expected resutls for the equation.
     * @param[in] file         The name of the file.
     * @param[in] line         The line number.
     *
     * @note    This function will edit the status of the current_test variable in src/test_internal.c file.
     * @note    This function will return if the val1_str or file are null.
     */
    void test_expect_ne_int(int val1, const char *val1_str, int val2, const char *file, int line);

    /**
     * @brief       Build test, Expect val1 and val2 to be equal.
     *
     * @param[in] val1         The condition to test for.
     * @param[in] val1_str     The stringfied version of the condition, used for output.
     * @param[in] val2         The actual expected resutls for the equation.
     * @param[in] file         The name of the file.
     * @param[in] line         The line number.
     *
     * @note    This function will edit the status of the current_test variable in src/test_internal.c file.
     * @note    This function will return if the val1_str or file are null.
     */
    void test_expect_ne_int32(int32_t val1, const char *val1_str, int32_t val2, const char *file, int line);

    /**
     * @brief       Build test, Expect val1 and val2 to be equal.
     *
     * @param[in] val1         The condition to test for.
     * @param[in] val1_str     The stringfied version of the condition, used for output.
     * @param[in] val2         The actual expected resutls for the equation.
     * @param[in] file         The name of the file.
     * @param[in] line         The line number.
     *
     * @note    This function will edit the status of the current_test variable in src/test_internal.c file.
     * @note    This function will return if the val1_str or file are null.
     */
    void test_expect_ne_int64(int64_t val1, const char *val1_str, int64_t val2, const char *file, int line);

    /**
     * @brief       Build test, assertion an int32_t equation test with the equation and the expected resutls.
     *
     * @param[in] val1         The condition to test for.
     * @param[in] val1_str     The stringfied version of the condition, used for output.
     * @param[in] val2         The actual expected resutls for the equation.
     * @param[in] file         The name of the file.
     * @param[in] line         The line number.
     *
     * @note This function will edit the status of the current_test variable in src/test_internal.c file.
     */
    void test_expect_eq_int32(int32_t val1, const char *val1_str, int32_t val2, const char *file, int line);

    /**
     * @brief       Build test, assertion an int64_t equation test with the equation and the expected resutls.
     *
     * @param[in] val1         The condition to test for.
     * @param[in] val1_str     The stringfied version of the condition, used for output.
     * @param[in] val2         The actual expected resutls for the equation.
     * @param[in] file         The name of the file.
     * @param[in] line         The line number.
     *
     * @note This function will edit the status of the current_test variable in src/test_internal.c file.
     */
    void test_expect_eq_int64(int64_t val1, const char *val1_str, int64_t val2, const char *file, int line);

    /**
     * @brief    compare condition with expected and report the resutls.
     *
     * @param condition         the condition to test for.
     * @param expected          the expected resutls for the equation.
     * @param file              the name of the file.
     * @param line              the line number.
     *
     * @note    this assertion looks for the if both condition and expected are equals. it will file if otherwise.
     * @note    this function will return if the any input are null, or any other errors.
     * @note    this function will edit the status of the current_test variable in src/test_internal.c file.
     */
    void test_expect_eq_str(const char *condition, const char *expected, const char *file, int line);

    /**
     * @deprecated Since 0.6.0, will be removed in 0.7.0. Use EXPECT_EQ_STR() / test_expect_eq_str instead.
     */
    API_DEPRECATED("use EXPECT_EQ_STR() instead of ASSERT_EQ_STR()")
    void test_assert_eq_str(const char *condition, const char *expected, const char *file, int line);

    /**
     * @brief    compare condition with expected and report the resutls.
     *
     * @param condition         the condition to test for.
     * @param expected          the expected resutls for the equation.
     * @param file              the name of the file.
     * @param line              the line number.
     *
     * @note    this assertion looks for the if both condition and expected are not equals. it will file if otherwise.
     * @note    this function will return if the any input are null, or any other errors.
     * @note    this function will edit the status of the current_test variable in src/test_internal.c file.
     */
    void test_expect_not_eq_str(const char *condition, const char *expected, const char *file, int line);

    /**
     * @deprecated Since 0.6.0, will be removed in 0.7.0. Use EXPECT_NOT_EQ_STR() / test_expect_not_eq_str instead.
     */
    API_DEPRECATED("use EXPECT_NOT_EQ_STR() instead of ASSERT_NOT_EQ_STR()")
    void test_assert_not_eq_str(const char *condition, const char *expected, const char *file, int line);

    /**
     * @brief   build the test.
     *
     * @param condition     The condition to be tested.
     * @param str           A string of the condition, used to print the message of the test itself when reporting.
     * @param file          The name of the file.
     * @param line          The line number.
     */
    void test_expect_true(int condition, const char *str, const char *file, int line);

    /**
     * @deprecated Since 0.6.0, will be removed in 0.7.0. Use EXPECT_TRUE() / test_expect_true instead.
     */
    API_DEPRECATED("use EXPECT_TRUE() instead of ASSERT_TRUE()")
    void test_assert_true(int condition, const char *str, const char *file, int line);

    /**
     * @brief   build the test.
     *
     * @param condition     the condition to be tested.
     * @param str           a string of the condition, used to print the message of the test itself when reporting.
     * @param file          the name of the file.
     * @param line          the line number.
     */
    void test_expect_false(int condition, const char *str, const char *file, int line);

    /**
     * @deprecated Since 0.6.0, will be removed in 0.7.0. Use EXPECT_FALSE() instead.
     */
    API_DEPRECATED("use EXPECT_FALSE() instead of ASSERT_FALSE()")
    void test_assert_false(int condition, const char *str, const char *file, int line);

    /**
     * @brief   build the test. tests the condition if it is equal to the actual.
     *
     * @param condition             the condition to be tested.
     * @param condition_str         a string of the condition, used to print the message of the test itself when reporting.
     * @param actual_str            a string of the actual, used to print the message of the test itself when reporting.
     * @param file                  the name of the file.
     * @param line                  the line number.
     */
    void test_assert_eq(int condition, int actual, const char *condition_str, const char *actual_str, const char *file, int line);

    /**
     * @brief   assert the test and check if the pointer is null or not.
     *
     * @param pointer     the ginirc pointer to check if it is null or not.
     * @param str           a string of the condition, used to print the message of the test itself when reporting.
     * @param file          the name of the file.
     * @param line          the line number.
     */
    void test_expect_null(void *pointer, const char *str, const char *file, int line);

    /**
     * @deprecated Since 0.6.0, will be removed in 0.7.0. Use EXPECT_NULL() / test_expect_null instead.
     */
    API_DEPRECATED("use EXPECT_NULL() instead of ASSERT_NULL()")
    void test_assert_null(void *pointer, const char *str, const char *file, int line);

    /**
     * @brief   assert the test and check if the pointer is NOT null or not.
     *
     * @param pointer     the ginirc pointer to check if it is NOT null or not.
     * @param str           a string of the condition, used to print the message of the test itself when reporting.
     * @param file          the name of the file.
     * @param line          the line number.
     */
    void test_expect_not_null(void *pointer, const char *str, const char *file, int line);

    /**
     * @deprecated Since 0.6.0, will be removed in 0.7.0. Use EXPECT_NOT_NULL() / test_expect_not_null instead.
     */
    API_DEPRECATED("use EXPECT_NOT_NULL() instead of ASSERT_NOT_NULL()")
    void test_assert_not_null(void *pointer, const char *str, const char *file, int line);

    /**
     * @brief       register tests to the test registery.
     *
     * @param   function        a pointer to the test function.
     * @param   name            a string that containes the name of the function.
     * @param   suit            the suit of the test.
     */
    void register_test(const char *name, const char *suit, void(*function)(void));

    /**
     * @brief       allows the user to disable a test by its name.
     * 
     * Loop through the registery and make the
     * boolean value of disabled to true.
     *
     * @param name      the name of the test to be disabled.
     *
     * @Note: the function will return if the registery is
     * NULL or the registery does not containe the name of
     * the test.
     */
    void disable(const char *name);

    /**
     * @brief       allows the user to enable a disabled test.
     *
     * Loop through the registery and make the
     * boolean value of disabled to false.
     *
     * @param name  the name of the disabled test to be enabled.
     *
     * @Note: the function will return if the registery is
     * NULL or the registery does not containe the name of
     * the test.
     */
    void enable(const char *name);

    /**
     * @brief       filters specific suite group in the registery.
     *
     * Loop through the registery and make any test with different suite than
     * any of the suites in this group disabled.
     *
     * @example: if the user filter_suite_group(group1),
     * and group1 = {"Math", "Pointers"}, then the runner
     * will only run the tests with a suite "Math" and "Pointers"
     *
     * @param group     the group to filter by
     *
     * @Note: the function will return if the registery is
     * empty(aka, doesn't containe any tests) or this specific
     * suite group wasn't found in the registery.
     */
    void filter_suite_group(SuiteGroup *group);

    /**
     * @brief       filters specific test suite in the registery.
     *
     * Loop through the registery and make any test with different suite than
     * this specific suite, disabled.
     *
     * @example: if the user filter_suite(Math),
     * then any other test with different suite will be disabled.
     *
     * @param suite     the specific suite to filter for
     *
     * @Note: the function will return if the registery is
     * empty(aka, doesn't containe any tests) or this specific
     * suite wasn't found in the registery.
     */
    void filter_suite(const char *suite);

    /**
     *
     * @brief       initiate a suite group.
     *
     * Allocating new memory for a suite group.
     *
     * @param [void]
     * @return      return the pointer for the new SuiteGroup.
     *
     * @Note:
     */
    SuiteGroup *suite_group_init();

    /**
     * @brief       add a new suite to this suite_group
     *
     * allcoate memory for a new Suite and if the suite_group
     * is full, resize it and then add the new suite.
     *
     * @param suite_group       the list to add to.
     * @param suite             the name of the suite that will be added.
     *
     * @return [bool]           return ture if the adding process successeded
     *                          false otherwise.
     *
     * @Note: this function will return false if this suite_group is null or empyt,
     * or if the suite string is null or '\0', and this function will return false
     * for any other errors.
     */
    bool suite_group_add(SuiteGroup *suite_group, const char *suite);

    /**
     * @brief       run all the tests in the registery. and report there status.
     *
     * @param [void]
     * @return [void]
     */
    bool run_all_tests(void);

    /**
     * @brief       end this test session, and free the memory.
     *
     * @example     this function is advised to be place at the end
     *              of your main function, after you run_all_tests function.
     *
     * @note: this function will return if there were no tests to free, or the registery is empty.
     */
    void end_tests(void);

#ifdef __cplusplus
}
#endif

#endif // !API_H
