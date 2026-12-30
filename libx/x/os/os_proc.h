#ifndef X_OS_PROC_H
#define X_OS_PROC_H

#include <stddef.h>
#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
  pid_t  pid;
  char   state;
  char   name[64];
  size_t vm_rss_kb;
} xOsProcInfo;

/* Read running processes from /proc into out[0..max-1]. Returns count or -1. */
int xOsProcList(xOsProcInfo *out, int max);

/* Format a human-readable process table into buf. Returns bytes written or -1. */
int xOsProcFormat(char *buf, size_t cap, int max_rows);

/* Spawn a background child process using fork/execvp. Returns PID or -1. */
pid_t xOsProcSpawn(char *const argv[]);

/* Send a signal (e.g. SIGTERM, SIGKILL) to a PID. Returns 0 on success or -1. */
int xOsProcKill(pid_t pid, int sig);

#ifdef __cplusplus
}
#endif

#endif /* X_OS_PROC_H */
