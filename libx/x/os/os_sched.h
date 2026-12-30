#ifndef X_OS_SCHED_H
#define X_OS_SCHED_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
  int id;
  int arrival;
  int burst;
  int priority;
} xOsSchedTask;

/* Run CPU scheduling simulation: algo = "fcfs" | "sjf" | "rr" | "prio".
 * If tasks is NULL, uses a built-in sample workload. */
int xOsSchedRun(const char *algo, const xOsSchedTask *tasks, int n,
                int quantum, char *buf, size_t cap);

#ifdef __cplusplus
}
#endif

#endif /* X_OS_SCHED_H */
