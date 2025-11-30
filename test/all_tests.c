

/* This is auto-generated code. Edit at your own peril. */
#include <stdio.h>
#include <stdlib.h>

#include <CuTest.h>


extern void test_threads(CuTest*);
extern void test_default_threads(CuTest*);


int RunAllTests(void) 
{
    CuString *output = CuStringNew();
    CuSuite* suite = CuSuiteNew();


    SUITE_ADD_TEST(suite, test_threads);
    SUITE_ADD_TEST(suite, test_default_threads);

    CuSuiteRun(suite);
    CuSuiteSummary(suite, output);
    CuSuiteDetails(suite, output);
    printf("%s\n", output->buffer);
    CuStringDelete(output);
    CuSuiteDelete(suite);
	return suite->failCount;
}

int main(void)
{
    return RunAllTests();
}

