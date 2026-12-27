#include <stdlib.h>

#include "../include/test_framework/api.h"

// Multiable Assertion in a single test,
// so you could have a daynamic testing enviroment.
TEST(equals, Math)
{
    ASSERT_TRUE(1 == 1);
    ASSERT_TRUE(1 == 1);
    ASSERT_FALSE(1 != 1);
    ASSERT_TRUE(1 == 1);
    ASSERT_TRUE(1 == 1);
}

TEST(null_test, Null)
{
    ASSERT_NULL(NULL);
}

int max(int a, int b){return (a > b)?a:b;}

TEST(eq_int, EQ)
{
    ASSERT_EQ_INT(max(2, 1), 1);
}

TEST(str_cmp_same, STR)
{
    const char *str1 = "HI";
    const char *str2 = "HI";

    ASSERT_EQ_STR(str1, str2);
}

TEST(str_cmp_not_same, STR)
{
    const char *str1 = "NOt HI";
    const char *str2 = "HI";

    ASSERT_NOT_EQ_STR(str1, str2);
}

TEST(int32_fail, INT32)
{
    int32_t x = 10;
    int32_t y = 20;

    // This assertion should fail
    ASSERT_EQ_INT32(x, y);
}


int main(void)
{
    run_all_tests();

    end_tests();
    return EXIT_SUCCESS;
}
