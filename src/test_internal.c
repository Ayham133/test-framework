#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "internal/test_internal.h"
#include "internal/suite.h"
#include "internal/registry.h"

/**
 * @brief   Initiate a test pointer.
 *
 * @param[in] name      The name of the test.
 * @param[in] suite     The suite of the test.
 * @param[in] function  Pointer function.
 *
 * @return Pointer of the new test.
 *
 * @note This function will return NULL if the pointer function is NULL.
 * @note This function will return NULL if the allocation for the string 'name' failed.
 * @note This function will return NULL if the allocation for the string 'suite' failed.
 */
Test *test_init(const char *name, const char *suit,  TestFunction function)
{
    if(function == NULL)
        return NULL;

    unsigned name_len  = strlen(name);
    unsigned suite_len = strlen(suit);

    Test *new_test = malloc(sizeof(Test));

    new_test->name = malloc(name_len + 1);
    if(new_test->name == NULL)
    {
        free(new_test);
        return NULL;
    }
    memcpy(new_test->name, name, name_len + 1);

    new_test->suite = malloc(suite_len + 1);
    if(new_test->suite == NULL)
    {
        free(new_test->name);
        free(new_test);
        return NULL;
    }
    memcpy(new_test->suite, suit, suite_len + 1);

    new_test->function = function;
    new_test->passed = true;
    new_test->disabled = false;

    return new_test;
}

/**
 * @brief       end this test session, and free the memory.
 *
 * @example     this function is advised to be place at the end
 *              of your main function, after you run_all_tests function.
 *
 * @note: this function will return if there were no tests to free, or the registery is empty.
 */
void end_tests(void)
{
    registry_destroy();
}
