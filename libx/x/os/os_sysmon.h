#ifndef X_OS_SYSMON_H
#define X_OS_SYSMON_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Format a system overview (uptime, loadavg, memory, active process count). */
int xOsSysmonFormat(char *buf, size_t cap);

#ifdef __cplusplus
}
#endif

#endif /* X_OS_SYSMON_H */
