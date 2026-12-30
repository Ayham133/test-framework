#ifndef STATUS_H
#define STATUS_H



#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif

    /**
     * @brief house all the status info about the tests
     */
    typedef struct RunStatus {

        size_t passed_count;
        size_t failed_count;
        size_t disabled_count;
        size_t tests_count;
        bool last_test_passed;
    }RunStatus;

    /**
     * @brief   Resets all the values of the static variable to there default values.
     */
    void status_reset(void);

    /**
     * @brief   Reset the failed flag before running a new test.
     */
    void status_begin_test(void);

    /**
     * @brief   Set last_test_passed flag to false. Called by assertions functions.
     */
    void status_mark_failed(void);

    /**
     * @brief   Increment the number of failed tests.
     */
    void status_add_failed_test(void);

    /**
     * @brief   Increment the number of successful tests.
     */
    void status_add_successful_tset(void);

    /**
     * @brief   Increment the number of disabled tests.
     */
    void status_add_disabled(void);

    /**
     * @brief   Returns a pointer of the static variable Stattus.
     */
    RunStatus *status_get(void);

#ifdef __cplusplus
}
#endif
#endif // STATUS_H

