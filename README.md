# libparallel

`libparallel` is a lightweight helper library that makes it straightforward to fan work out to multiple POSIX threads. It wraps the bookkeeping around thread creation, argument passing, and synchronization so you can focus on the work each thread needs to perform.

## Building and Installing

You can either include `parallel.c`/`parallel.h` directly in your project or build the shared library:

```bash
mkdir -p build
cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build .
cmake --install .   # installs to $CMAKE_INSTALL_PREFIX (default: /usr/local)
```

## Running the Test Suite

From the `build` directory run:

```bash
ctest --output-on-failure
```

## Quick Start

```c
#include <stdio.h>
#include "parallel.h"

static int counter = 0;

void worker(va_list args) {
    const char *label = va_arg(args, const char *);
    int iterations = va_arg(args, int);

    // Critical section shared across threads spawned by run_parallel().
    sync_start();
    printf("[%d/%d] %s #%d\n",
           get_thread_id(), get_thread_count(), label, counter++);
    sync_end();

    // Perform the thread-specific work here.
    (void)iterations;
}

int main(void) {
    run_parallel(worker, 4, "job", 42);
    return 0;
}
```

Calling `run_parallel()` launches the supplied `worker` in the requested number of threads (four in the example). The function returns only after every thread has completed.

## API Overview

- `void run_parallel(thread_fun_t fun, int num_threads, ...)`  
  Starts `num_threads` worker threads (or one per CPU if `num_threads == 0`). The additional arguments are forwarded to `fun` as a `va_list`.

- `int get_thread_id(void)`  
  Returns a stable zero-based identifier scoped to the current `run_parallel()` invocation.

- `int get_thread_count(void)`  
  Returns the number of threads taking part in the current parallel run.

- `void sync_start(void)` / `void sync_end(void)`  
  Bracket a critical section guarded by a mutex shared across the threads launched in the same run. Always pair these calls to avoid deadlocks.

## License

Distributed under the BSD license. See `LICENSE.txt` for the full text.
