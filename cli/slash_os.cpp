/*
 * slash_os.cpp - Built-in OS toolkit slash commands for oscli/moo.
 *
 * Exposes the pure C modules in libx/x/os/ directly inside the REPL:
 *   /ps [n]                 - Process table from /proc
 *   /threads [t] [iters]    - Thread & mutex race-condition demo
 *   /mem                    - Memory usage from /proc/meminfo
 *   /ls [path]              - Directory listing
 *   /stat <path>            - File metadata (inode, size, permissions)
 *   /df [path]              - Disk usage (statvfs)
 *   /sched <algo> [quantum] - CPU scheduling (fcfs | sjf | rr | prio)
 *   /ipc <mode> [msg]       - IPC demo (pipe | shm | mq)
 *   /sysmon                 - System monitor overview
 */

#include "slash_cmd.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

#include <x/os/os_fs.h>
#include <x/os/os_ipc.h>
#include <x/os/os_mem.h>
#include <x/os/os_proc.h>
#include <x/os/os_sched.h>
#include <x/os/os_sysmon.h>
#include <x/os/os_thread.h>

static void print_os_buf(const char *buf) {
  std::fputs(buf, stdout);
  std::fflush(stdout);
}

void slash_cmd_ps(ReplCtx *, const char *args) {
  char buf[8192];
  int max_rows = (args && *args) ? std::atoi(args) : 20;
  xOsProcFormat(buf, sizeof(buf), max_rows);
  print_os_buf(buf);
}

void slash_cmd_threads(ReplCtx *, const char *args) {
  int t = 4, iters = 100000;
  if (args && *args) std::sscanf(args, "%d %d", &t, &iters);
  char buf[2048];
  xOsThreadDemo(buf, sizeof(buf), t, iters);
  print_os_buf(buf);
}

void slash_cmd_mem(ReplCtx *, const char *) {
  char buf[2048];
  xOsMemFormat(buf, sizeof(buf));
  print_os_buf(buf);
}

void slash_cmd_ls(ReplCtx *, const char *args) {
  char buf[8192];
  xOsFsList((args && *args) ? args : ".", buf, sizeof(buf));
  print_os_buf(buf);
}

void slash_cmd_stat(ReplCtx *, const char *args) {
  char buf[2048];
  xOsFsStat(args, buf, sizeof(buf));
  print_os_buf(buf);
}

void slash_cmd_df(ReplCtx *, const char *args) {
  char buf[2048];
  xOsFsDiskUsage((args && *args) ? args : ".", buf, sizeof(buf));
  print_os_buf(buf);
}

void slash_cmd_sched(ReplCtx *, const char *args) {
  char algo[32] = "fcfs";
  int quantum = 2;
  if (args && *args) std::sscanf(args, "%31s %d", algo, &quantum);
  char buf[4096];
  xOsSchedRun(algo, nullptr, 0, quantum, buf, sizeof(buf));
  print_os_buf(buf);
}

void slash_cmd_ipc(ReplCtx *, const char *args) {
  char mode[32] = "pipe";
  const char *msg = nullptr;
  if (args && *args) {
    std::sscanf(args, "%31s", mode);
    const char *sp = std::strchr(args, ' ');
    if (sp) {
      while (*sp == ' ' || *sp == '\t') ++sp;
      if (*sp) msg = sp;
    }
  }
  char buf[2048];
  xOsIpcDemo(mode, msg, buf, sizeof(buf));
  print_os_buf(buf);
}

void slash_cmd_sysmon(ReplCtx *, const char *) {
  char buf[2048];
  xOsSysmonFormat(buf, sizeof(buf));
  print_os_buf(buf);
}
