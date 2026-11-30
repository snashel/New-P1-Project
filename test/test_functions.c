#include "functions.h"

#define TEST(description, condition) do { \
    if (condition) { \
        printf("[PASS] %s\n", description); \
    } else { \
        printf("[FAIL] %s\n", description); \
        printf("       Condition: %s\n", #condition); \
        printf("       File: %s, Line: %d\n", __FILE__, __LINE__); \
    } \
} while (0)

int main(void)
{
    TEST("test test", 1 == 2);
    TEST("test test 2", 2 == 2);
    return 0;
}