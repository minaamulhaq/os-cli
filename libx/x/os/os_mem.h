#ifndef X_OS_MEM_H
#define X_OS_MEM_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
  size_t total_kb;
  size_t free_kb;
  size_t available_kb;
  size_t buffers_kb;
  size_t cached_kb;
  size_t swap_total_kb;
  size_t swap_free_kb;
} xOsMemInfo;

/* Read system memory stats from /proc/meminfo. Returns 0 on success or -1. */
int xOsMemRead(xOsMemInfo *out);

/* Format a human-readable memory report into buf. */
int xOsMemFormat(char *buf, size_t cap);

#ifdef __cplusplus
}
#endif

#endif /* X_OS_MEM_H */
