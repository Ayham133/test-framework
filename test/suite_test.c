#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "../include/test_framework/api.h"
#include "../src/internal/suite.h"

// TEST(suite_group_init_not_null, Suitegroup)
// {
//     SuiteGroup *group = suite_group_init();
//
//     EXPECT_EQ_INT(suite_group_size(group), 0);
//     EXPECT_NOT_NULL(group);
// }
//
// TEST(suite_group_add, Suitegroup)
// {
//     SuiteGroup *group = suite_group_init();
//
//     suite_group_add(group, "Math");
//
//     EXPECT_EQ_INT(suite_group_size(group), 1);
//
//     Suite *current = suite_group_get(group, 0 );
//
//     EXPECT_NOT_NULL(current);
//     EXPECT_TRUE(strcpy(suite_get_name(current), "Math") != 0);
// }
//
// TEST(suite_group_add_null, Suitegroup)
// {
//     SuiteGroup *group = suite_group_init();
//
//     EXPECT_FALSE(suite_group_add(group, NULL));
//     EXPECT_EQ_INT(suite_group_size(group), 0);
// }
//
// TEST(suite_group_add_to_null_group, Suitegroup)
// {
//     SuiteGroup *group = NULL;
//     EXPECT_FALSE(suite_group_add(group, NULL));
// }
//
// TEST(str_eq, String)
// {
//     EXPECT_TRUE(true);
// }
//
// TEST(subtract, Math)
// {
//     EXPECT_EQ_INT(1-1, 0);
// }


TEST(new_update, GUT)
{
    EXPECT_TRUE(true);
    EXPECT_TRUE(false);
}

TEST(new_update_2, GUT)
{
    EXPECT_TRUE(true);
}

int main(void)
{
    // SuiteGroup *group = suite_group_init();
    // suite_group_add(group, "Suitegroup");
    // suite_group_add(group, "Math");

    // filter_suite_group(group);
    run_all_tests();
    end_tests();
    return EXIT_SUCCESS;
}
