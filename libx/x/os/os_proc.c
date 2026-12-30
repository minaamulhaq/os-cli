#include "os_proc.h"

#include <ctype.h>
#include <dirent.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int is_numeric_name(const char *s) {
  if (!s || !*s) return 0;
  for (; *s; ++s) {
    if (!isdigit((unsigned char)*s)) return 0;
  }
  return 1;
}

static int read_proc_status(const char *pid_str, xOsProcInfo *info) {
  char path[128];
  snprintf(path, sizeof(path), "/proc/%s/status", pid_str);
  FILE *fp = fopen(path, "r");
  if (!fp) return -1;

  info->pid = (pid_t)atoi(pid_str);
  info->state = '?';
  info->name[0] = '\0';
  info->vm_rss_kb = 0;

  char line[256];
  while (fgets(line, sizeof(line), fp)) {
    if (strncmp(line, "Name:", 5) == 0) {
      char *p = line + 5;
      while (*p == ' ' || *p == '\t') ++p;
      size_t n = strcspn(p, "\r\n");
      if (n >= sizeof(info->name)) n = sizeof(info->name) - 1;
      memcpy(info->name, p, n);
      info->name[n] = '\0';
    } else if (strncmp(line, "State:", 6) == 0) {
      char *p = line + 6;
      while (*p == ' ' || *p == '\t') ++p;
      info->state = *p;
    } else if (strncmp(line, "VmRSS:", 6) == 0) {
      unsigned long kb = 0;
      if (sscanf(line + 6, "%lu", &kb) == 1) {
        info->vm_rss_kb = (size_t)kb;
      }
    }
  }
  fclose(fp);
  return 0;
}

int xOsProcList(xOsProcInfo *out, int max) {
  if (!out || max <= 0) return -1;
  DIR *dir = opendir("/proc");
  if (!dir) return -1;

  int count = 0;
  struct dirent *ent;
  while ((ent = readdir(dir)) != NULL && count < max) {
    if (!is_numeric_name(ent->d_name)) continue;
    if (read_proc_status(ent->d_name, &out[count]) == 0) {
      ++count;
    }
  }
  closedir(dir);
  return count;
}

int xOsProcFormat(char *buf, size_t cap, int max_rows) {
  if (!buf || cap == 0) return -1;
  if (max_rows <= 0) max_rows = 30;
  if (max_rows > 128) max_rows = 128;

  xOsProcInfo procs[128];
  int n = xOsProcList(procs, max_rows);
  if (n < 0) return snprintf(buf, cap, "error: failed to read /proc\n");

  size_t off = 0;
  off += (size_t)snprintf(buf + off, cap - off,
                          "%-8s %-6s %-10s %s\n"
                          "-------- ------ ---------- ------------------------\n",
                          "PID", "STATE", "RSS(KB)", "NAME");
  for (int i = 0; i < n && off < cap; ++i) {
    off += (size_t)snprintf(buf + off, cap - off, "%-8d %-6c %-10zu %s\n",
                            (int)procs[i].pid, procs[i].state,
                            procs[i].vm_rss_kb, procs[i].name);
  }
  if (off < cap) {
    off += (size_t)snprintf(buf + off, cap - off, "Total shown: %d\n", n);
  }
  return (int)off;
}

pid_t xOsProcSpawn(char *const argv[]) {
  if (!argv || !argv[0]) return -1;
  pid_t pid = fork();
  if (pid == 0) {
    execvp(argv[0], argv);
    _exit(127);
  }
  return pid;
}

int xOsProcKill(pid_t pid, int sig) {
  if (pid <= 0) return -1;
  return kill(pid, sig);
}
