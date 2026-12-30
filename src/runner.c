#include <stdlib.h>
#include <stdio.h>

#include "../include/test_framework/api.h"
#include "internal/registry.h"
#include "internal/test_internal.h"
#include "internal/reporter.h"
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

        set_current_test_to(current);
        reporter_set_last_test(true);

        // skip the test if the current test is disabled
        if(current->disabled)
        {
            registry_inc_disabled_tests();
            // update_current_test_and_report_status(); <-- the above line is literally the same as the content of this function.
            continue;
        }

       
        reporter_test_run();

        timer_start();
        // run all the assertion, if any of the assertion failed it will update the last_test_passed in the reporter.
        // and print assertion failed.
        current->function();
        current->time = timer_end();
        // all assertion has been ran
        
        current->passed = reporter_get_last_test_status();
        if(current->passed)
        {
            reporter_test_succeeded();
            registry_inc_passed_tests();
        }
        else {
            reporter_test_failed();
            registry_inc_failed_tests();
        }
        // update_current_test_and_report_status(); <-- no need to a middle man, we can just call the reporter here.
    }

    reporter_test_summary();
    return true;
}
