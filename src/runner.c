#include <stdlib.h>
#include <stdio.h>

#include "../include/test_framework/api.h"
#include "internal/registry.h"
#include "internal/reporter.h"
#include "internal/status.h"
#include "internal/timer.h"


/**
 * @brief       run all the tests in the registery. and report there status.
 *
 * @param [void]
 * @return [void]
 */
bool run_all_tests(void)
{
    if(registry_size() == 0)
        return false;

    reporter_begin_test();
    status_reset();

    // idk if we can get away with un-intialized pointer so just to be safe.
    Test *current = malloc(sizeof(Test));

    // Current allocation failed.
    if(current == NULL)
        return false;

    for(size_t i = 0; i < registry_size(); i++)
    {

        // if the registry_get function failed.
        if(!registry_get(i, current))
            continue;

        status_begin_test();
        // set_current_test_to(current);
        // reporter_set_last_test(true);

        // skip the test if the current test is disabled
        if(current->disabled)
        {
            // registry_inc_disabled_tests();
            // update_current_test_and_report_status(); <-- the above line is literally the same as the content of this function.
            status_add_disabled();
            continue;
        }

       
        // reporter_test_run();

        timer_start();
        // run all the assertion, if any of the assertion failed it will update the last_test_passed in the reporter.
        // and print assertion failed.
        current->function();
        current->time = timer_end();
        // all assertion has been ran
        
        current->passed = status_get()->last_test_passed;
        if(current->passed)
        {
            // reporter_test_succeeded();
            status_get()->passed_count += 1;
        }
        else {
            // reporter_test_failed();
            status_get()->failed_count += 1;
        }
    }

    reporter_test_summary();
    return true;
}
