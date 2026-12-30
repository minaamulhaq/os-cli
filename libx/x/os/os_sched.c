#include "os_sched.h"

#include <stdio.h>
#include <string.h>

#define MAX_TASKS 16

static const xOsSchedTask kDefaultTasks[] = {
    {1, 0, 5, 2},
    {2, 1, 3, 1},
    {3, 2, 8, 4},
    {4, 3, 6, 3},
};

static int format_results(const char *title, const xOsSchedTask *t,
                          const int *wt, const int *tat, int n,
                          char *buf, size_t cap) {
  size_t off = (size_t)snprintf(
      buf, cap,
      "=== CPU Scheduling: %s ===\n"
      "PID   ARR  BURST PRIO WAIT  TURN\n"
      "----- ---- ----- ---- ----- -----\n",
      title);
  double sum_wt = 0, sum_tat = 0;
  for (int i = 0; i < n && off < cap; ++i) {
    off += (size_t)snprintf(buf + off, cap - off,
                            "P%-4d %-4d %-5d %-4d %-5d %-5d\n",
                            t[i].id, t[i].arrival, t[i].burst,
                            t[i].priority, wt[i], tat[i]);
    sum_wt += wt[i];
    sum_tat += tat[i];
  }
  if (off < cap) {
    off += (size_t)snprintf(buf + off, cap - off,
                            "Avg Waiting Time    : %.2f\n"
                            "Avg Turnaround Time : %.2f\n",
                            sum_wt / n, sum_tat / n);
  }
  return (int)off;
}

int xOsSchedRun(const char *algo, const xOsSchedTask *tasks, int n,
                int quantum, char *buf, size_t cap) {
  if (!buf || cap == 0) return -1;
  if (!algo || !*algo) algo = "fcfs";
  if (!tasks || n <= 0) {
    tasks = kDefaultTasks;
    n = (int)(sizeof(kDefaultTasks) / sizeof(kDefaultTasks[0]));
  }
  if (n > MAX_TASKS) n = MAX_TASKS;
  if (quantum <= 0) quantum = 2;

  int wt[MAX_TASKS] = {0};
  int tat[MAX_TASKS] = {0};
  int rem[MAX_TASKS] = {0};
  int done[MAX_TASKS] = {0};
  for (int i = 0; i < n; ++i) rem[i] = tasks[i].burst;

  if (strcmp(algo, "fcfs") == 0) {
    int time = 0;
    for (int i = 0; i < n; ++i) {
      if (time < tasks[i].arrival) time = tasks[i].arrival;
      wt[i] = time - tasks[i].arrival;
      time += tasks[i].burst;
      tat[i] = wt[i] + tasks[i].burst;
    }
    return format_results("FCFS (First-Come First-Served)", tasks, wt, tat, n, buf, cap);
  }

  if (strcmp(algo, "sjf") == 0) {
    int completed = 0, time = 0;
    while (completed < n) {
      int best = -1;
      for (int i = 0; i < n; ++i) {
        if (!done[i] && tasks[i].arrival <= time) {
          if (best == -1 || tasks[i].burst < tasks[best].burst) best = i;
        }
      }
      if (best == -1) { time++; continue; }
      wt[best] = time - tasks[best].arrival;
      time += tasks[best].burst;
      tat[best] = wt[best] + tasks[best].burst;
      done[best] = 1;
      completed++;
    }
    return format_results("SJF (Non-Preemptive Shortest Job First)", tasks, wt, tat, n, buf, cap);
  }

  if (strcmp(algo, "prio") == 0) {
    int completed = 0, time = 0;
    while (completed < n) {
      int best = -1;
      for (int i = 0; i < n; ++i) {
        if (!done[i] && tasks[i].arrival <= time) {
          if (best == -1 || tasks[i].priority < tasks[best].priority) best = i;
        }
      }
      if (best == -1) { time++; continue; }
      wt[best] = time - tasks[best].arrival;
      time += tasks[best].burst;
      tat[best] = wt[best] + tasks[best].burst;
      done[best] = 1;
      completed++;
    }
    return format_results("Priority (Lower number = higher priority)", tasks, wt, tat, n, buf, cap);
  }

  if (strcmp(algo, "rr") == 0) {
    int completed = 0, time = 0;
    while (completed < n) {
      int progressed = 0;
      for (int i = 0; i < n; ++i) {
        if (rem[i] > 0 && tasks[i].arrival <= time) {
          int slice = (rem[i] < quantum) ? rem[i] : quantum;
          time += slice;
          rem[i] -= slice;
          progressed = 1;
          if (rem[i] == 0) {
            tat[i] = time - tasks[i].arrival;
            wt[i] = tat[i] - tasks[i].burst;
            completed++;
          }
        }
      }
      if (!progressed) time++;
    }
    char title[64];
    snprintf(title, sizeof(title), "Round Robin (quantum=%d)", quantum);
    return format_results(title, tasks, wt, tat, n, buf, cap);
  }

  return snprintf(buf, cap, "usage: /sched fcfs | sjf | rr | prio\n");
}
