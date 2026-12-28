#include "../include/test_framework/api.h"
#include "internal/registry.h"
#include "internal/test_internal.h"
#include "internal/reporter.h"
#include "internal/timer.h"
#include <stdlib.h>


void update_current_test_and_report_status()
{
    if(get_current_test()->disabled)
    {
        registry_inc_disabled_tests();
        return;
    }
    if(get_current_test_stattus())
    {
        reporter_test_succeeded();
        registry_inc_passed_tests();
    }
    else{
        reporter_test_failed();
        registry_inc_failed_tests();
    }

}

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

        // skip the test if the current test is disabled
        if(current->disabled)
        {
            update_current_test_and_report_status();
            continue;
        }

       
        reporter_test_run();

        timer_start();
        current->function();
        set_current_test_execution_time_to(timer_end());

        update_current_test_and_report_status();
    }

    reporter_test_summary();

    return true;
}
