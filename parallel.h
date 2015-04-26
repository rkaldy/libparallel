#include <stdarg.h>


typedef void (*thread_fun_t)(va_list);


/*
 * Get current thread ID. The thread ID is unique among threads started by run_parallel() call
 * and it's always an integer between 0 and <num_threads>.
 */
int get_thread_id();


/*
 * Get number of threads in a parallel run the current thread belongs to.
 */
int get_thread_count();


/*
 * Start synchronized section among current parallel run
 */
void sync_start();


/*
 * End synchronized section among current parallel run
 */
void sync_end();


/*
 * Run a function parallel in <num_threads> threads. Each thread is identified by ID retrieved by get_thread_id();
 *
 * @in fun			Function to be run. Takes void* as parameter and unlike pthread_create() it doesn't return anything.
 * @in num_threads	Number of threads. If zero, then creates one thread for each available CPU.
 * @in ...			Function arguments, they are passed as va_list to <fun>.
 */
void run_parallel(thread_fun_t fun, int num_threads, ...);
