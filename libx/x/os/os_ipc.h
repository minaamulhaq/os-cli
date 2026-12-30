#ifndef X_OS_IPC_H
#define X_OS_IPC_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Run an IPC demo: mode = "pipe" | "shm" | "mq". */
int xOsIpcDemo(const char *mode, const char *message, char *buf, size_t cap);

#ifdef __cplusplus
}
#endif

#endif /* X_OS_IPC_H */
