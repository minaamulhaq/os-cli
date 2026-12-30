#ifndef X_OS_THREAD_H
#define X_OS_THREAD_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Run a multi-threaded mutex synchronization demo and format results into buf. */
int xOsThreadDemo(char *buf, size_t cap, int num_threads, int iterations);

#ifdef __cplusplus
}
#endif

#endif /* X_OS_THREAD_H */
