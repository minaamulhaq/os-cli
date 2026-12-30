#include "os_mem.h"

#include <stdio.h>
#include <string.h>

int xOsMemRead(xOsMemInfo *out) {
  if (!out) return -1;
  memset(out, 0, sizeof(*out));

  FILE *fp = fopen("/proc/meminfo", "r");
  if (!fp) return -1;

  char line[256];
  while (fgets(line, sizeof(line), fp)) {
    unsigned long val = 0;
    if (sscanf(line, "MemTotal: %lu kB", &val) == 1) out->total_kb = val;
    else if (sscanf(line, "MemFree: %lu kB", &val) == 1) out->free_kb = val;
    else if (sscanf(line, "MemAvailable: %lu kB", &val) == 1) out->available_kb = val;
    else if (sscanf(line, "Buffers: %lu kB", &val) == 1) out->buffers_kb = val;
    else if (sscanf(line, "Cached: %lu kB", &val) == 1) out->cached_kb = val;
    else if (sscanf(line, "SwapTotal: %lu kB", &val) == 1) out->swap_total_kb = val;
    else if (sscanf(line, "SwapFree: %lu kB", &val) == 1) out->swap_free_kb = val;
  }
  fclose(fp);
  return 0;
}

int xOsMemFormat(char *buf, size_t cap) {
  if (!buf || cap == 0) return -1;
  xOsMemInfo m;
  if (xOsMemRead(&m) != 0) {
    return snprintf(buf, cap, "error: failed to read /proc/meminfo\n");
  }

  size_t used_kb = (m.total_kb > m.available_kb) ? (m.total_kb - m.available_kb) : 0;
  double pct = m.total_kb ? (100.0 * (double)used_kb / (double)m.total_kb) : 0.0;

  return snprintf(
      buf, cap,
      "=== Memory Monitoring (/proc/meminfo) ===\n"
      "Total     : %zu MB (%zu KB)\n"
      "Used      : %zu MB (%.1f%%)\n"
      "Available : %zu MB\n"
      "Free      : %zu MB\n"
      "Buffers   : %zu MB\n"
      "Cached    : %zu MB\n"
      "Swap Total: %zu MB\n"
      "Swap Free : %zu MB\n",
      m.total_kb / 1024, m.total_kb,
      used_kb / 1024, pct,
      m.available_kb / 1024,
      m.free_kb / 1024,
      m.buffers_kb / 1024,
      m.cached_kb / 1024,
      m.swap_total_kb / 1024,
      m.swap_free_kb / 1024);
}
