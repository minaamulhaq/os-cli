#include "os_fs.h"
#include "os_ipc.h"
#include "os_mem.h"
#include "os_proc.h"
#include "os_sched.h"
#include "os_sysmon.h"
#include "os_thread.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_help(void) {
  printf(
      "=== oscli OS Toolkit (Pure C) ===\n"
      "Commands:\n"
      "  ps [n]                - Process Management (list processes)\n"
      "  threads [t] [iters]   - Thread Management & Mutex demo\n"
      "  mem                   - Memory Monitoring (/proc/meminfo)\n"
      "  ls [path]             - Filesystem: list directory\n"
      "  stat <path>           - Filesystem: file metadata\n"
      "  df [path]             - Filesystem: disk usage\n"
      "  sched <fcfs|sjf|rr|prio> [q] - CPU Scheduling simulator\n"
      "  ipc <pipe|shm|mq> [msg]      - IPC demo (pipe/shm/mq)\n"
      "  sysmon                - System Monitor overview\n"
      "  help                  - Show this help\n"
      "  exit                  - Quit\n");
}

static void dispatch(char *line) {
  char *cmd = strtok(line, " \t\r\n");
  if (!cmd) return;
  char *arg1 = strtok(NULL, " \t\r\n");
  char *arg2 = strtok(NULL, " \t\r\n");

  char buf[8192];
  if (strcmp(cmd, "ps") == 0) {
    xOsProcFormat(buf, sizeof(buf), arg1 ? atoi(arg1) : 20);
    fputs(buf, stdout);
  } else if (strcmp(cmd, "threads") == 0) {
    xOsThreadDemo(buf, sizeof(buf), arg1 ? atoi(arg1) : 4, arg2 ? atoi(arg2) : 100000);
    fputs(buf, stdout);
  } else if (strcmp(cmd, "mem") == 0) {
    xOsMemFormat(buf, sizeof(buf));
    fputs(buf, stdout);
  } else if (strcmp(cmd, "ls") == 0) {
    xOsFsList(arg1, buf, sizeof(buf));
    fputs(buf, stdout);
  } else if (strcmp(cmd, "stat") == 0) {
    xOsFsStat(arg1, buf, sizeof(buf));
    fputs(buf, stdout);
  } else if (strcmp(cmd, "df") == 0) {
    xOsFsDiskUsage(arg1, buf, sizeof(buf));
    fputs(buf, stdout);
  } else if (strcmp(cmd, "sched") == 0) {
    xOsSchedRun(arg1 ? arg1 : "fcfs", NULL, 0, arg2 ? atoi(arg2) : 2, buf, sizeof(buf));
    fputs(buf, stdout);
  } else if (strcmp(cmd, "ipc") == 0) {
    xOsIpcDemo(arg1 ? arg1 : "pipe", arg2, buf, sizeof(buf));
    fputs(buf, stdout);
  } else if (strcmp(cmd, "sysmon") == 0) {
    xOsSysmonFormat(buf, sizeof(buf));
    fputs(buf, stdout);
  } else if (strcmp(cmd, "help") == 0) {
    print_help();
  } else {
    printf("Unknown command: %s (type 'help')\n", cmd);
  }
}

int main(void) {
  print_help();
  char line[512];
  for (;;) {
    printf("\noscli> ");
    fflush(stdout);
    if (!fgets(line, sizeof(line), stdin)) break;
    if (strncmp(line, "exit", 4) == 0) break;
    dispatch(line);
  }
  return 0;
}
