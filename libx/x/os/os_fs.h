#ifndef X_OS_FS_H
#define X_OS_FS_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* List directory entries at path (defaults to ".") into buf. */
int xOsFsList(const char *path, char *buf, size_t cap);

/* Show file/directory metadata (mode, size, inode, links) via stat(). */
int xOsFsStat(const char *path, char *buf, size_t cap);

/* Show filesystem disk usage via statvfs(). */
int xOsFsDiskUsage(const char *path, char *buf, size_t cap);

#ifdef __cplusplus
}
#endif

#endif /* X_OS_FS_H */
