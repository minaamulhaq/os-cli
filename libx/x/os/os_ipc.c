#include "os_ipc.h"

#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/mman.h>
#include <sys/msg.h>
#include <sys/wait.h>
#include <unistd.h>

static int demo_pipe(const char *msg, char *buf, size_t cap) {
  int fd[2];
  if (pipe(fd) != 0) return snprintf(buf, cap, "error: pipe() failed\n");

  pid_t pid = fork();
  if (pid < 0) {
    close(fd[0]);
    close(fd[1]);
    return snprintf(buf, cap, "error: fork() failed\n");
  }
  if (pid == 0) {
    close(fd[0]);
    if (write(fd[1], msg, strlen(msg)) < 0) {
      close(fd[1]);
      _exit(1);
    }
    close(fd[1]);
    _exit(0);
  }

  close(fd[1]);
  char recv[256] = {0};
  ssize_t n = read(fd[0], recv, sizeof(recv) - 1);
  close(fd[0]);
  waitpid(pid, NULL, 0);
  if (n < 0) n = 0;
  recv[n] = '\0';

  return snprintf(
      buf, cap,
      "=== IPC Demo: Anonymous Pipe ===\n"
      "Child PID : %d\n"
      "Sent      : \"%s\"\n"
      "Received  : \"%s\"\n"
      "Status    : OK\n",
      (int)pid, msg, recv);
}

static int demo_shm(const char *msg, char *buf, size_t cap) {
  const char *shm_name = "/moo_os_shm_demo";
  int fd = shm_open(shm_name, O_CREAT | O_RDWR, 0600);
  if (fd < 0) return snprintf(buf, cap, "error: shm_open() failed\n");

  size_t len = 256;
  if (ftruncate(fd, (off_t)len) != 0) {
    close(fd);
    shm_unlink(shm_name);
    return snprintf(buf, cap, "error: ftruncate() failed\n");
  }

  char *ptr = (char *)mmap(NULL, len, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
  if (ptr == MAP_FAILED) {
    close(fd);
    shm_unlink(shm_name);
    return snprintf(buf, cap, "error: mmap() failed\n");
  }

  pid_t pid = fork();
  if (pid == 0) {
    snprintf(ptr, len, "%s", msg);
    _exit(0);
  }
  waitpid(pid, NULL, 0);

  char recv[256];
  snprintf(recv, sizeof(recv), "%s", ptr);
  munmap(ptr, len);
  close(fd);
  shm_unlink(shm_name);

  return snprintf(
      buf, cap,
      "=== IPC Demo: POSIX Shared Memory ===\n"
      "SHM Name  : %s\n"
      "Child PID : %d\n"
      "Read Back : \"%s\"\n"
      "Status    : OK\n",
      shm_name, (int)pid, recv);
}

typedef struct {
  long mtype;
  char mtext[256];
} SysVMsg;

static int demo_mq(const char *msg, char *buf, size_t cap) {
  int qid = msgget(IPC_PRIVATE, IPC_CREAT | 0600);
  if (qid < 0) return snprintf(buf, cap, "error: msgget() failed\n");

  pid_t pid = fork();
  if (pid == 0) {
    SysVMsg m;
    m.mtype = 1;
    snprintf(m.mtext, sizeof(m.mtext), "%s", msg);
    msgsnd(qid, &m, strlen(m.mtext) + 1, 0);
    _exit(0);
  }
  waitpid(pid, NULL, 0);

  SysVMsg recv;
  memset(&recv, 0, sizeof(recv));
  msgrcv(qid, &recv, sizeof(recv.mtext), 1, 0);
  msgctl(qid, IPC_RMID, NULL);

  return snprintf(
      buf, cap,
      "=== IPC Demo: SysV Message Queue ===\n"
      "Queue ID  : %d\n"
      "Child PID : %d\n"
      "Received  : \"%s\"\n"
      "Status    : OK\n",
      qid, (int)pid, recv.mtext);
}

int xOsIpcDemo(const char *mode, const char *message, char *buf, size_t cap) {
  if (!buf || cap == 0) return -1;
  if (!mode || !*mode) mode = "pipe";
  if (!message || !*message) message = "Hello from child process!";

  if (strcmp(mode, "pipe") == 0) return demo_pipe(message, buf, cap);
  if (strcmp(mode, "shm") == 0)  return demo_shm(message, buf, cap);
  if (strcmp(mode, "mq") == 0)   return demo_mq(message, buf, cap);

  return snprintf(buf, cap, "usage: /ipc pipe | shm | mq\n");
}
