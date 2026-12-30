#include <endian.h>
#include <stdbool.h>

#include "internal/status.h"


/**
 *
 * @brief   Static variable to store and access the status.
 *
 */
static RunStatus Status = {
    .disabled_count = 0,
    .passed_count = 0,
    .failed_count = 0,
    .last_test_passed = true,
    .tests_count = 0,
};
/**
 * @brief   Resets all the values of the static variable to there default values.
 */
void status_reset(void)
{
    Status = (RunStatus){
        .disabled_count = 0,
        .passed_count = 0,
        .failed_count = 0,
        .last_test_passed = true,
        .tests_count = 0,
    };
}

/**
 * @brief   Reset the failed flag before running a new test.
 */
void status_begin_test(void)
{
    Status.last_test_passed = true;
    Status.tests_count += 1;
}

/**
 * @brief   Set last_test_passed flag to false. Called by assertions functions.
 */
void status_mark_failed(void)
{
    Status.last_test_passed = false;
}

/**
 * @brief   Increment the number of failed tests.
 */
void status_add_failed_test(void)
{
    Status.failed_count += 1;
}

/**
 * @brief   Increment the number of successful tests.
 */
void status_add_successful_tset(void)
{
    Status.passed_count += 1;
}

/**
 * @brief   Increment the number of disabled tests.
 */
void status_add_disabled(void)
{
    Status.disabled_count += 1;
}

/**
* @brief   Returns a pointer of the static variable Stattus.
*/
RunStatus *status_get(void)
{
    return &Status;
}
