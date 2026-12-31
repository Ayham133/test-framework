#include <stdbool.h>
#include <stdio.h>

#include "internal/test_internal.h"
#include "internal/reporter.h"
#include "internal/status.h"


/**
 * @breif Print the running process of the test.
 *
 * @param[in] test Pointer to the requested test.
 */
void report_running(Test *test)
{
    const char *name = test->name;
    const char *suite = suite_get_name(test->suite);
    printf("[" T_YEL "RUN" T_RESET  "      ]"  "  %s [%s]\n", name, suite);
}

/**
 * @breif       print the starter message of the tests.
 */
void reporter_begin_test(void)
{
    printf(T_BLU "=============================================\n" T_RESET);
    printf("Running Tests\n");
    printf(T_BLU "=============================================\n" T_RESET);
}

/**
 * @breif       print the end message of the tests.
 */
void reporter_end_test(void)
{
    printf(T_BLU "=============================================\n" T_RESET);
    printf("End of Tests\n");
    printf(T_BLU "=============================================\n" T_RESET);
}

/**
 * @breif       print the running process of the test.
 *
 * @param test      a pointer to the test.
 */
void reporter_test_run()
{
    const char *name = get_current_test_name();
    const char *suite = get_current_test_suite();
    printf("[" T_YEL "RUN" T_RESET  "      ]"  "  %s [%s]\n", name, suite);
}

/**
 * @breif       print the report on the succeeded test.
 *
 */
void reporter_test_succeeded(Test *test)
{
    const char *name = test->name;
    const double time_ms = test->time;
    printf("[     " T_GRN  "PASS" T_RESET "]"  "  %s (%.3f ms)\n\n", name, time_ms);
}

/**
 * @breif       print the report on the failed test.
 *
 * @param test      a pointer to the test.
 */
void reporter_test_failed(Test *test)
{
    const char *name = test->name;
    printf("[     "     T_RED  "FAIL" T_RESET "]"  "  %s\n\n", name);
}

/**
 * @breif       prints the test summary, total test, number of passed tests, number of failed tests.
 */
void reporter_test_summary(void)
{
    printf(T_BLU "=============================================\n" T_RESET);
    printf("Total tests: " "%zu\n" T_RESET, status_get()->tests_count);
    printf("Passed: " T_GRN"%zu\n" T_RESET, status_get()->passed_count);
    printf("Failed: " T_RED"%zu\n" T_RESET, status_get()->failed_count);
    printf("Disabled: " T_YEL "%zu\n" T_RESET, status_get()->disabled_count);
    printf(T_BLU "=============================================\n" T_RESET);
}

void reporter_no_suites_were_found(const char *suite)
{
    printf(T_RED "No tests found for suite '%s'.\n" T_RESET, suite);
}

void reporter_no_suites_group_were_found()
{
    printf(T_RED "No tests found for suite the current test group.\n" T_RESET);
}
