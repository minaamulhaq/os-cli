#include "os_fs.h"

#include <dirent.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/statvfs.h>

int xOsFsList(const char *path, char *buf, size_t cap) {
  if (!buf || cap == 0) return -1;
  if (!path || !*path) path = ".";

  DIR *dir = opendir(path);
  if (!dir) return snprintf(buf, cap, "error: cannot open directory '%s'\n", path);

  size_t off = (size_t)snprintf(buf, cap, "=== Directory: %s ===\n", path);
  struct dirent *ent;
  int count = 0;
  while ((ent = readdir(dir)) != NULL && off < cap) {
    off += (size_t)snprintf(buf + off, cap - off, "%s\n", ent->d_name);
    ++count;
  }
  closedir(dir);
  if (off < cap) {
    off += (size_t)snprintf(buf + off, cap - off, "Total entries: %d\n", count);
  }
  return (int)off;
}

int xOsFsStat(const char *path, char *buf, size_t cap) {
  if (!buf || cap == 0) return -1;
  if (!path || !*path) return snprintf(buf, cap, "usage: /stat <path>\n");

  struct stat st;
  if (stat(path, &st) != 0) {
    return snprintf(buf, cap, "error: stat failed for '%s'\n", path);
  }

  const char *type = "other";
  if (S_ISREG(st.st_mode)) type = "regular file";
  else if (S_ISDIR(st.st_mode)) type = "directory";
  else if (S_ISLNK(st.st_mode)) type = "symlink";

  return snprintf(
      buf, cap,
      "=== File Stat: %s ===\n"
      "Type       : %s\n"
      "Inode      : %lu\n"
      "Size       : %lld bytes\n"
      "Links      : %lu\n"
      "Permissions: %04o\n",
      path, type, (unsigned long)st.st_ino, (long long)st.st_size,
      (unsigned long)st.st_nlink, (unsigned int)(st.st_mode & 07777));
}

int xOsFsDiskUsage(const char *path, char *buf, size_t cap) {
  if (!buf || cap == 0) return -1;
  if (!path || !*path) path = ".";

  struct statvfs v;
  if (statvfs(path, &v) != 0) {
    return snprintf(buf, cap, "error: statvfs failed for '%s'\n", path);
  }

  unsigned long long total = (unsigned long long)v.f_blocks * v.f_frsize;
  unsigned long long avail = (unsigned long long)v.f_bavail * v.f_frsize;
  unsigned long long used = (total > avail) ? (total - avail) : 0;
  double pct = total ? (100.0 * (double)used / (double)total) : 0.0;

  return snprintf(
      buf, cap,
      "=== Disk Usage (%s) ===\n"
      "Total : %.2f GB\n"
      "Used  : %.2f GB (%.1f%%)\n"
      "Avail : %.2f GB\n",
      path,
      (double)total / (1024.0 * 1024.0 * 1024.0),
      (double)used / (1024.0 * 1024.0 * 1024.0), pct,
      (double)avail / (1024.0 * 1024.0 * 1024.0));
}
