#include "os_sysmon.h"
#include "os_mem.h"
#include "os_proc.h"

#include <stdio.h>

int xOsSysmonFormat(char *buf, size_t cap) {
  if (!buf || cap == 0) return -1;

  double uptime_sec = 0.0;
  FILE *fp = fopen("/proc/uptime", "r");
  if (fp) {
    if (fscanf(fp, "%lf", &uptime_sec) != 1) uptime_sec = 0.0;
    fclose(fp);
  }

  double load1 = 0.0, load5 = 0.0, load15 = 0.0;
  fp = fopen("/proc/loadavg", "r");
  if (fp) {
    if (fscanf(fp, "%lf %lf %lf", &load1, &load5, &load15) != 3) {
      load1 = load5 = load15 = 0.0;
    }
    fclose(fp);
  }

  xOsMemInfo m;
  int has_mem = (xOsMemRead(&m) == 0);
  size_t used_kb = (has_mem && m.total_kb > m.available_kb)
                       ? (m.total_kb - m.available_kb)
                       : 0;
  double mem_pct = (has_mem && m.total_kb)
                       ? (100.0 * (double)used_kb / (double)m.total_kb)
                       : 0.0;

  xOsProcInfo procs[128];
  int proc_count = xOsProcList(procs, 128);

  long up_min = (long)(uptime_sec / 60.0);
  return snprintf(
      buf, cap,
      "=== System Monitor ===\n"
      "Uptime        : %ld min (%.0f sec)\n"
      "Load Average  : %.2f, %.2f, %.2f\n"
      "Memory Used   : %zu / %zu MB (%.1f%%)\n"
      "Processes     : %d (sampled)\n",
      up_min, uptime_sec, load1, load5, load15,
      used_kb / 1024, has_mem ? m.total_kb / 1024 : 0, mem_pct,
      proc_count < 0 ? 0 : proc_count);
}
