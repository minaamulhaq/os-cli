/*
 * tool_os.h - OS Toolkit tool wrapper for the oscli AI agent core.
 *
 * Exposes the pure C modules in libx/x/os/ to the LLM as a single
 * synchronous "os_toolkit" tool supporting:
 *   ps, threads, mem, ls, stat, df, sched, ipc, sysmon.
 */

#ifndef XAGENT_TOOL_OS_H
#define XAGENT_TOOL_OS_H

#include <x/agent/tool.h>
#include <x/base/base.h>

/**
 * @brief Create the "os_toolkit" tool backed by libx/x/os/.
 *
 * @return A new xAgentTool handle, or NULL on failure.
 */
XCAPI(xAgentTool) xAgentToolOsCreate(void);

#endif /* XAGENT_TOOL_OS_H */
