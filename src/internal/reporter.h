#ifndef REPORTER_H
#define REPORTER_H

// Regular text
#include "test_internal.h"
#define T_BLK "\033[0;30m"
#define T_RED "\033[0;31m"
#define T_GRN "\033[0;32m"
#define T_YEL "\033[0;33m"
#define T_BLU "\033[0;34m"
#define T_MAG "\033[0;35m"
#define T_CYN "\033[0;36m"
#define T_WHT "\033[0;37m"

// Reset
#define T_RESET "\033[0m"

void reporter_set_last_test(bool status);

bool reporter_get_last_test_status();

/**
 * @breif       print the starter message of the tests.
 */
void reporter_begin_test(void);

/**
 * @breif       print the end message of the tests.
 */
void reporter_end_test(void);

/**
 * @breif       print the running process of the test.
 */
void reporter_test_run(void);

/**
 * @breif Print the running process of the test.
 *
 * @param[in] test Pointer to the requested test.
 */
void report_running(Test *test);

/**
 * @breif       print the report on the failed test.
 *
 * @param test      a pointer to the test.
 */
void reporter_test_failed(void);

/**
 * @breif       print the report on the succeeded test.
 *
 * @param name      the name of the test.
 */
void reporter_test_succeeded(void);

void reporter_no_suites_were_found(const char *suite);

void reporter_no_suites_group_were_found();

/**
 * @breif       prints the test summary, total test, number of passed tests, number of failed tests.
 */
void reporter_test_summary(void);
#endif // !REPORTER_H
