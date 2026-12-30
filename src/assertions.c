#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "../include/test_framework/api.h"
#include "./internal/test_internal.h"
#include "internal/reporter.h"


/**
 * @brief   build the test.
 *
 * @param condition     the condition to be tested.
 * @param str           a string of the condition, used to print the message of the test itself when reporting.
 * @param file          the name of the file.
 * @param line          the line number.
 */
void test_expect_true(int condition, const char *str, const char *file, int line)
{
    #ifdef Debug
    printf("Running Assertion\n");
    #endif
    if(!condition)
    {
        printf("\tAssertion failed\n");
        printf("\tExpretion: %s\n", str);
        printf("\tFile: %s, at line: %d\n\n", file, line);
        // set_current_test_status_to(false);
        reporter_set_last_test(false);
    }
}

/**
 * Deprecated function
 */
void test_assert_true(int condition, const char *str, const char *file, int line)
{
    test_expect_true(condition, str, file, line);
}

/**
 * @brief   assert the test and check if the pointer is null or not.
 *
 * @param pointer     the ginirc pointer to check if it is null or not.
 * @param str           a string of the condition, used to print the message of the test itself when reporting.
 * @param file          the name of the file.
 * @param line          the line number.
 */
void test_expect_null(void *pointer, const char *str, const char *file, int line)
{
    #ifdef Debug
    printf("Running Assertion\n");
    #endif
    if(pointer != NULL)
    {
        printf("\tAssertion failed\n");
        printf("\tExpretion: %s is not NULL, Expected to be NULL\n", str);
        printf("\tFile: %s, at line: %d\n\n", file, line);
        set_current_test_status_to(false);
    }
}

void test_assert_null(void *pointer, const char *str, const char *file, int line)
{
    test_expect_null(pointer, str, file, line);
}

/**
 * @brief   assert the test and check if the pointer is NOT null or not.
 *
 * @param pointer     the ginirc pointer to check if it is NOT null or not.
 * @param str           a string of the condition, used to print the message of the test itself when reporting.
 * @param file          the name of the file.
 * @param line          the line number.
 */
void test_expect_not_null(void *pointer, const char *str, const char *file, int line)
{
    #ifdef Debug
    printf("Running Assertion\n");
    #endif
    if(pointer == NULL)
    {
        printf("\tAssertion failed\n");
        printf("\tExpretion: %s is NULL, Expected to be Not NULL\n", str);
        printf("\tFile: %s, at line: %d\n\n", file, line);
        set_current_test_status_to(false);
    }
}

void test_assert_not_null(void *pointer, const char *str, const char *file, int line)
{
    test_expect_not_null(pointer, str, file, line);
}
/**
 * @brief   build the test.
 *
 * @param condition     the condition to be tested.
 * @param str           a string of the condition, used to print the message of the test itself when reporting.
 * @param file          the name of the file.
 * @param line          the line number.
 */
void test_expect_false(int condition, const char *str, const char *file, int line)
{
    #ifdef Debug
    printf("Running Assertion\n");
    #endif
    if(condition)
    {
        printf("\tAssertion failed\n");
        printf("\tExpretion: %s is True, Expected to be False.\n", str);
        printf("\tFile: %s, at line: %d\n\n", file, line);
        set_current_test_status_to(false);
    }
}

/**
 * Deprecated function
 */
void test_assert_false(int condition, const char *str, const char *file, int line)
{
    test_expect_false(condition, str, file, line);
}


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
void test_expect_eq_int(int val1, const char *val1_str, int val2, const char *file, int line)
{
#ifdef Debug
    printf("Running Assertion\n");
#endif
    if (val1 != val2) {
        printf("\tAssertion failed\n");
        printf("\tExpected the expression \"%s\" to equal:\n", val1_str);
        printf("\t\t%d\n", val2);
        printf("\tActual value of the expression \"%s\":\n", val1_str);
        printf("\t\t%d\n", val1);
        printf("\tFile: %s, at line: %d\n\n", file, line);
        set_current_test_status_to(false);
    }

}

void test_assert_eq_int(int val1, const char *val1_str, int val2, const char *file, int line)
{
    test_expect_eq_int(val1, val1_str, val2, file, line);
}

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
void test_expect_ne_int(int val1, const char *val1_str, int val2, const char *file, int line)
{
    if(val1_str == NULL || file == NULL)
        return;

    // Expression is as expected. The test passed
    if(val1 != val2)
        return;

    printf("\tAssertion failed\n");
    printf("\tExpected the expression \"%s\" to not equal:\n", val1_str);
    printf("\t\t%d\n", val2);
    printf("\tActual value of the expression \"%s\":\n", val1_str);
    printf("\t\t%d\n", val1);
    printf("\tFile: %s, at line: %d\n\n", file, line);
    set_current_test_status_to(false);
}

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
void test_expect_ne_int32(int32_t val1, const char *val1_str, int32_t val2, const char *file, int line)
{
    if(val1_str == NULL || file == NULL)
        return;

    // Expression is as expected. The test passed
    if(val1 != val2)
        return;

    printf("\tAssertion failed\n");
    printf("\tExpected the expression \"%s\" to not equal:\n", val1_str);
    printf("\t\t%d\n", val2);
    printf("\tActual value of the expression \"%s\":\n", val1_str);
    printf("\t\t%d\n", val1);
    printf("\tFile: %s, at line: %d\n\n", file, line);
    set_current_test_status_to(false);
}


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
void test_expect_ne_int64(int64_t val1, const char *val1_str, int64_t val2, const char *file, int line)
{
    if(val1_str == NULL || file == NULL)
        return;

    // Expression is as expected. The test passed
    if(val1 != val2)
        return;

    printf("\tAssertion failed\n");
    printf("\tExpected the expression \"%s\" to not equal:\n", val1_str);
    printf("\t\t%ld\n", val2);
    printf("\tActual value of the expression \"%s\":\n", val1_str);
    printf("\t\t%ld\n", val1);
    printf("\tFile: %s, at line: %d\n\n", file, line);
    set_current_test_status_to(false);
}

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
void test_expect_eq_int32(int32_t val1, const char *val1_str, int32_t val2, const char *file, int line)
{
#ifdef Debug
    printf("Running Assertion\n");
#endif
    if (val1 != val2) {
        printf("\tAssertion failed\n");
        printf("\tExpected the expression \"%s\" to equal:\n", val1_str);
        printf("\t\t%d\n", val2);
        printf("\tActual value of the expression \"%s\":\n", val1_str);
        printf("\t\t%d\n", val1);
        printf("\tFile: %s, at line: %d\n\n", file, line);
        set_current_test_status_to(false);

    }
}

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
void test_expect_eq_int64(int64_t val1, const char *val1_str, int64_t val2, const char *file, int line)
{
#ifdef Debug
    printf("Running Assertion\n");
#endif
    if (val1 != val2) {
        printf("\tAssertion failed\n");
        printf("\tExpected the expression \"%s\" to equal:\n", val1_str);
        printf("\t\t%ld\n", val2);
        printf("\tActual value of the expression \"%s\":\n", val1_str);
        printf("\t\t%ld\n", val1);
        printf("\tFile: %s, at line: %d\n\n", file, line);
        set_current_test_status_to(false);
    }
}

/**
 * @brief    Compare between the string condition and the string expected and report the resutls.
 *
 * @param[in] condition         The condition to test for.
 * @param[in] expected          The expected resutls for the equation.
 * @param[in] file              The name of the file.
 * @param[in] line              The line number.
 *
 * @note    This assertion looks for both condition and expected are equals. it will fail otherwise.
 * @note    This function will return on null pointers.
 * @note    This function will edit the status of the current_test variable in src/test_internal.c file.
 */
void test_expect_eq_str(const char *condition, const char *expected, const char *file, int line)
{
    #ifdef Debug
    printf("Running Assertion\n");
    #endif

    if(strcmp(condition, expected) != 0)// is the same
    {
        printf("\tAssertion failed\n");
        printf("\t\t%s\n",condition);
        printf("\tExpected:\n");
        printf("\t\t%s\n", expected);
        printf("\tFile: %s, at line: %d\n\n", file, line);
        set_current_test_status_to(false);

    }

}

void test_assert_eq_str(const char *condition, const char *expected, const char *file, int line)
{
    test_expect_eq_str(condition, expected, file, line);
}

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
void test_expect_ne_str(const char *condition, const char *expected, const char *file, int line)
{
#ifdef Debug
    printf("Running Assertion\n");
#endif

    if(strcmp(condition, expected) == 0)// isn't the same
    {
        printf("\tAssertion failed\n");
        printf("\t\t%s\n",condition);
        printf("\tExpected:\n");
        printf("\t\t%s\n", expected);
        printf("\tFile: %s, at line: %d\n\n", file, line);
        set_current_test_status_to(false);

    }

}

void test_assert_not_eq_str(const char *condition, const char *expected, const char *file, int line)
{
    test_expect_ne_str(condition, expected, file, line);
}
