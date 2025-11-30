/*
 * libparallel – A simple C parallel processing library
 * 
 * Copyright (c) 2012, Robert Káldy <robert@antonio.cz>
 * All rights reserved.
 * 
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 * 
 * * Redistributions of source code must retain the above copyright notice, this
 * list of conditions and the following disclaimer.
 * 
 * * Redistributions in binary form must reproduce the above copyright notice,
 * this list of conditions and the following disclaimer in the documentation
 * and/or other materials provided with the distribution.
 * 
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 * 
 */

#ifndef PARALLEL_H
#define PARALLEL_H

#include <stdarg.h>

#ifdef __cplusplus
extern "C"{
#endif


/**
 * Signature expected by `run_parallel()`.
 * Each worker receives the variadic arguments as a `va_list` that must be
 * consumed in the same order they were provided to `run_parallel()`.
 */
typedef void (*thread_fun_t)(va_list);


/**
 * Returns the zero-based identifier of the calling worker thread.
 *
 * The identifier is unique for the duration of a single `run_parallel()` call
 * and ranges between 0 and `get_thread_count() - 1`.
 */
int get_thread_id();


/**
 * Returns the total number of threads participating in the current parallel run.
 */
int get_thread_count();


/**
 * Acquires the implicit mutex shared by all threads spawned by the current
 * `run_parallel()` invocation. Use this to protect short critical sections.
 */
void sync_start();


/**
 * Releases the mutex locked by `sync_start()`.
 */
void sync_end();


/**
 * Launches `fun` concurrently in `num_threads` worker threads.
 *
 * @param fun         Worker routine executed by every thread. Arguments are
 *                    exposed via the `va_list` passed to the function.
 * @param num_threads Number of threads to create. Pass 0 to spawn one worker
 *                    per online CPU.
 * @param ...         Variadic arguments forwarded to every worker thread.
 *
 * The call returns only after every worker has finished executing. Thread
 * identifiers and synchronization primitives exposed by this header are scoped
 * to a single `run_parallel()` invocation and can be safely reused in the next
 * call.
 */
void run_parallel(thread_fun_t fun, int num_threads, ...);


#ifdef __cplusplus
}       // extern "C"
#endif

#endif  // PARALLEL_H
