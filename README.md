# oscli

**oscli** is a C-based **Operating Systems Toolkit & AI Agent CLI** built on a
compact, non-blocking C runtime. It combines real Linux/POSIX OS modules
(processes, threads, memory, filesystem, CPU scheduling, IPC, system monitoring)
with a streaming terminal REPL and OpenAI-compatible AI agent core.

## Highlights

- **Pure C OS Toolkit (`libx/x/os/`)**
  - **Process Management (`os_proc.{h,c}`):** Lists running processes from `/proc`, spawns child processes with `fork`/`execvp`, sends signals via `kill`.
  - **Thread Management (`os_thread.{h,c}`):** Multi-threaded `pthread` counter demo comparing race condition vs `pthread_mutex_t` synchronization.
  - **Memory Monitoring (`os_mem.{h,c}`):** Reads live RAM and swap stats from `/proc/meminfo`.
  - **Filesystem Management (`os_fs.{h,c}`):** Directory listing (`opendir`/`readdir`), file metadata (`stat`), and disk usage (`statvfs`).
  - **CPU Scheduling (`os_sched.{h,c}`):** Simulator for **FCFS**, **SJF**, **Round Robin**, and **Priority** scheduling with waiting and turnaround times.
  - **IPC (`os_ipc.{h,c}`):** Working demos for **Anonymous Pipes**, **POSIX Shared Memory** (`shm_open` + `mmap`), and **SysV Message Queues** (`msgget`/`msgsnd`/`msgrcv`).
  - **System Monitoring (`os_sysmon.{h,c}`):** Uptime, load average, RAM usage, and sampled process count.
- **Agent core in C (`libx/x/agent/`):** `xAgent`, `xAgentSession`, `xAgentQuery`, and `xAgentBudget` in a single-loop runtime with streaming SSE decoding and tool calls.
- **CLI / REPL (`cli/`):** Interactive terminal interface with Tab completion, history search (`Ctrl-R`), markdown/raw rendering, and built-in OS slash commands.
- **Foundation C libraries (`libx/x/`):** Reusable `xbase`, `xbuf`, `xnet`, `xhttp`, `xline`, `xlog`, `xjs`, `xcrypto`, `xp2p`, `xfer`, and `xtui`.

> **Platform:** Linux (Ubuntu / WSL2) and macOS. The POSIX OS modules in `libx/x/os/` target Linux `/proc` and POSIX IPC APIs.

## Quick Start

### Option 1: Standalone `oscli` OS Toolkit (Zero extra dependencies)

```bash
sudo apt update && sudo apt install -y git build-essential cmake
cd libx/x/os
gcc -Wall -Wextra -O2 os_*.c -o oscli -lpthread -lrt
./oscli
```

Available commands at the `oscli>` prompt:

| Command | Description |
| ------- | ----------- |
| `ps [n]` | List running processes from `/proc` |
| `threads [t] [iters]` | Run multi-threaded mutex race-condition demo |
| `mem` | Show memory and swap usage (`/proc/meminfo`) |
| `ls [path]` | List directory entries |
| `stat <path>` | Show file metadata (type, inode, size, links, permissions) |
| `df [path]` | Show filesystem disk usage |
| `sched <fcfs\|sjf\|rr\|prio> [q]` | Run CPU scheduling algorithm simulation |
| `ipc <pipe\|shm\|mq> [msg]` | Run IPC demo (pipe, shared memory, message queue) |
| `sysmon` | Show system overview (uptime, load avg, RAM, processes) |
| `help` / `exit` | Show help or quit |

### Option 2: Full CLI Build (with AI Agent REPL)

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
      -DMOO_BUILD_APPS=ON -DX_BUILD_TESTS=OFF -DX_BUILD_BENCHMARKS=OFF
cmake --build build --parallel
./build/cli/moo --data-dir ~/.oscli
```

Inside the REPL, all OS toolkit commands are also available as slash commands:

| Command | What it does |
| ------- | ------------ |
| `/ps [n]` | List running processes |
| `/threads [t] [iters]` | Thread & mutex demo |
| `/mem` | Show memory usage |
| `/ls [path]` | List directory entries |
| `/stat <path>` | Show file metadata |
| `/df [path]` | Show disk usage |
| `/sched <fcfs\|sjf\|rr\|prio> [q]` | CPU scheduling simulator |
| `/ipc <pipe\|shm\|mq> [msg]` | IPC demo |
| `/sysmon` | System monitor overview |
| `/help` | Show all commands |
| `/model` / `/model <id>` | Show or switch the active model |
| `/tokens` | Cumulative token usage for the session |
| `/cancel` | Interrupt the active AI run |
| `/history` | Dump input history |
| `/clear` | Clear the terminal |
| `/bypass on --yes \| off` | Skip tool-call confirmation for the session |
| `/renderer md \| raw` | Switch between markdown-ANSI and raw output |
| `/verbose on \| off` | Toggle full vs truncated tool-output display |
| `/version` | Build version |
| `/exit` | Quit |

## Project Structure

```plain
os-cli/
├── cli/          # Terminal REPL and slash commands (including slash_os.cpp)
├── libx/x/
│   ├── os/       # Pure C OS modules (proc, thread, mem, fs, sched, ipc, sysmon, os_demo)
│   ├── agent/    # Core AI agent runtime (session, query, model, provider, tool, budget)
│   ├── base/     # Event loop, timers, tasks, async sockets, lock-free structures
│   ├── buf/      # Linear, ring, and block-chain buffers
│   ├── net/      # URL parser, async DNS, TCP, TLS
│   ├── http/     # HTTP client/server, SSE, WebSocket
│   ├── line/     # Line editor with history and completion
│   ├── log/      # Async MPSC logger
│   ├── tui/      # Streaming markdown -> ANSI renderer
│   └── ...       # crypto, js, p2p, fer
├── libx++/       # Optional C++14 RAII wrappers over libx
├── cmake/        # CMake helper modules
└── docs/         # Design notes
```

## Roadmap

- Wrap `libx/x/os/` functions as AI agent tools (`tool_os.{h,c}`) for natural-language OS control.
- Expand multi-step task execution and error analysis.
- Add MCP integration.
- Future: desktop automation (screen understanding, input control, app automation with user authorization).

## License

See [LICENSE](LICENSE).
