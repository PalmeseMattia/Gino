#include "./include/CUnit/cunit.h"
#include "../file_reader.c"

TEST(capocchia)
{
    char *file_content = read_file("example_file.txt");
    ASSERT_EQUAL_STR(file_content, "capocchia");
}

int main()
{
    run_tests();
}