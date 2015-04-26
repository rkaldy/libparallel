#include <stdio.h>
#include <pthread.h>
#include <ucw/lib.h>
#include <ucwplus/asorts.h>
#include <CuTest.h>
#include "parallel.h"

#define THREAD_COUNT	200


pthread_mutex_t mutex;


void thread_fun(va_list ap) {
	int* ids = va_arg(ap, int*);
	int* count = va_arg(ap, int*);
	sync_start();
		ids[(*count)++] = get_thread_id();
	sync_end();
}


void test_threads(CuTest* c) {
	int ids[THREAD_COUNT];
	int expected[THREAD_COUNT];
	int count = 0;

	for (int i = 0; i < THREAD_COUNT; i++) {
		expected[i] = i;
	}
	pthread_mutex_init(&mutex, NULL);

	run_parallel(thread_fun, THREAD_COUNT, ids, &count);

	CuAssertIntEquals_Msg(c, "thread count", THREAD_COUNT, count); 
	ints_sort(ids, THREAD_COUNT);
	CuAssertIntArray(c, ids, expected, THREAD_COUNT, "id");

	pthread_mutex_destroy(&mutex);
}


void get_default_thread_count(va_list ap) {
	int* count = va_arg(ap, int*);
	*count = get_thread_count();
}


void test_default_threads(CuTest* c) {
	int count;
	run_parallel(get_default_thread_count, 0, &count);
	CuAssertIntEquals_Msg(c, "thread count", PROCESSOR_COUNT, count);
}
