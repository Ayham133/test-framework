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

    for(size_t i = 0; i < registry_size(); i++)
    {
        Test *current;

        // if the registry_get function failed.
        if(!registry_get(i, &current))
            continue;

        status_begin_test();

        // skip the test if the current test is disabled
        if(current->disabled)
        {
            status_add_disabled();
            continue;
        }

       

        report_running(current);
        timer_start();
        // run all the assertion, if any of the assertion failed it will update the last_test_passed in the reporter.
        // and print assertion failed.
        current->function();
        current->time = timer_end();
        // all assertion has been ran
        
        current->passed = status_get()->last_test_passed;
        if(current->passed)
        {
            reporter_test_succeeded(current);
            status_get()->passed_count += 1;
        }
        else {
            reporter_test_failed(current);
            status_get()->failed_count += 1;
        }
    }

    reporter_test_summary();
    return true;
}
