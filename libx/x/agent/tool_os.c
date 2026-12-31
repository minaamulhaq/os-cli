/*
 * tool_os.c - Synchronous OS Toolkit tool for the oscli AI agent core.
 */

#include <x/agent/tool_os.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <cJSON.h>

#include <x/os/os_fs.h>
#include <x/os/os_ipc.h>
#include <x/os/os_mem.h>
#include <x/os/os_proc.h>
#include <x/os/os_sched.h>
#include <x/os/os_sysmon.h>
#include <x/os/os_thread.h>

static const char *kOsToolSchema =
    "{"
    "\"type\":\"object\","
    "\"properties\":{"
    "\"command\":{\"type\":\"string\","
    "\"enum\":[\"ps\",\"threads\",\"mem\",\"ls\",\"stat\",\"df\",\"sched\",\"ipc\",\"sysmon\"],"
    "\"description\":\"OS toolkit operation to execute\"},"
    "\"arg\":{\"type\":\"string\","
    "\"description\":\"Optional argument (e.g. path, fcfs/sjf/rr/prio, pipe/shm/mq, count)\"}"
    "},"
    "\"required\":[\"command\"]"
    "}";

static xErrno os_tool_handler(xAgentQuery q, const xAgentContent *in, xAgentContent *out,
                              void *ud) {
  (void)q;
  (void)ud;

  if (!in || !out || in->type != xAgentContentType_ToolUse) {
    return xErrno_InvalidArg;
  }

  const char *json = in->u.tool_use.input_json ? in->u.tool_use.input_json : "{}";
  cJSON *root = cJSON_Parse(json);
  if (!root) {
    return xErrno_InvalidArg;
  }

  const cJSON *cmd_item = cJSON_GetObjectItemCaseSensitive(root, "command");
  const cJSON *arg_item = cJSON_GetObjectItemCaseSensitive(root, "arg");
  const char *cmd = (cmd_item && cJSON_IsString(cmd_item)) ? cmd_item->valuestring : "";
  const char *arg = (arg_item && cJSON_IsString(arg_item)) ? arg_item->valuestring : NULL;

  static char result_buf[8192];
  result_buf[0] = '\0';

  if (strcmp(cmd, "ps") == 0) {
    xOsProcFormat(result_buf, sizeof(result_buf), arg ? atoi(arg) : 20);
  } else if (strcmp(cmd, "threads") == 0) {
    xOsThreadDemo(result_buf, sizeof(result_buf), 4, 100000);
  } else if (strcmp(cmd, "mem") == 0) {
    xOsMemFormat(result_buf, sizeof(result_buf));
  } else if (strcmp(cmd, "ls") == 0) {
    xOsFsList(arg ? arg : ".", result_buf, sizeof(result_buf));
  } else if (strcmp(cmd, "stat") == 0) {
    xOsFsStat(arg, result_buf, sizeof(result_buf));
  } else if (strcmp(cmd, "df") == 0) {
    xOsFsDiskUsage(arg ? arg : ".", result_buf, sizeof(result_buf));
  } else if (strcmp(cmd, "sched") == 0) {
    xOsSchedRun(arg ? arg : "fcfs", NULL, 0, 2, result_buf, sizeof(result_buf));
  } else if (strcmp(cmd, "ipc") == 0) {
    xOsIpcDemo(arg ? arg : "pipe", NULL, result_buf, sizeof(result_buf));
  } else if (strcmp(cmd, "sysmon") == 0) {
    xOsSysmonFormat(result_buf, sizeof(result_buf));
  } else {
    snprintf(result_buf, sizeof(result_buf), "unknown os_toolkit command: %s\n", cmd);
  }

  cJSON_Delete(root);

  out->type = xAgentContentType_ToolResult;
  out->u.tool_result.tool_use_id = in->u.tool_use.id;
  out->u.tool_result.content = result_buf;
  out->u.tool_result.is_error = 0;
  return xErrno_Ok;
}

xAgentTool xAgentToolOsCreate(void) {
  xAgentToolConf conf;
  memset(&conf, 0, sizeof(conf));
  conf.name = "os_toolkit";
  conf.description =
      "Run built-in pure C OS toolkit commands: ps, threads, mem, ls, stat, df, sched "
      "(fcfs|sjf|rr|prio), ipc (pipe|shm|mq), sysmon.";
  conf.json_schema = kOsToolSchema;
  conf.handler = os_tool_handler;
  conf.concurrent_safe = 0;
  conf.needs_confirm = 0;
  return xAgentToolCreate(&conf);
}
