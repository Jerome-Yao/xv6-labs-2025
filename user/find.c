#include "kernel/types.h"
#include "user/user.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "kernel/fs.h"

void find(char *dir, char *name) {
  int fd;
  struct stat st;
  struct dirent de;
  char buf[512];
  char *p;
  if ((fd = open(dir, O_RDONLY)) < 0) {
    printf("ls: cannot open %s\n", dir);
    exit(1);
  }
  if (fstat(fd, &st) < 0) {
    printf("ls: cannot stat  %s\n", dir);
    close(fd);
    exit(1);
  }
  // find every entry in current directory
  while (read(fd, &de, sizeof(de)) == sizeof(de)) {
    // p is the cursor of the buf
    strcpy(buf, dir);
    p = buf + strlen(buf);
    *p++ = '/';
    if (de.inum == 0)
      continue;
    memmove(p, de.name, DIRSIZ);
    p[DIRSIZ] = 0;

    if ((stat(buf, &st)) < 0) {
      printf("ls: cannot stat  %s\n", name);
      exit(1);
    }

    if (st.type == T_DIR && (strcmp(de.name, ".") != 0) &&
        (strcmp(de.name, "..") != 0)) {
      find(buf, name);
    } else if (st.type == T_FILE && strcmp(name, de.name) == 0) {
      printf("%s\n", buf);
    }
  }
}
void find_exec(char *dir, char *name, char **args) {
  int fd;
  struct stat st;
  struct dirent de;
  char buf[512];
  char *p;
  if ((fd = open(dir, O_RDONLY)) < 0) {
    printf("ls: cannot open %s\n", dir);
    exit(1);
  }
  if (fstat(fd, &st) < 0) {
    printf("ls: cannot stat  %s\n", dir);
    close(fd);
    exit(1);
  }
  // find every entry in current directory
  while (read(fd, &de, sizeof(de)) == sizeof(de)) {
    // p is the cursor of the buf
    strcpy(buf, dir);
    p = buf + strlen(buf);
    *p++ = '/';
    if (de.inum == 0)
      continue;
    memmove(p, de.name, DIRSIZ);
    p[DIRSIZ] = 0;

    if ((stat(buf, &st)) < 0) {
      printf("ls: cannot stat  %s\n", name);
      exit(1);
    }

    if (st.type == T_DIR && (strcmp(de.name, ".") != 0) &&
        (strcmp(de.name, "..") != 0)) {
      find_exec(buf, name, args);
    } else if (st.type == T_FILE && strcmp(name, de.name) == 0) {
      int pid;
      pid = fork();
      if (pid == 0) {
        char *next_ptr = *(args + 1);
        char *my_arg[4];
        my_arg[0] = args[0];
        my_arg[1] = next_ptr;
        my_arg[2] = buf;
        my_arg[3] = 0;
        exec(args[0], my_arg);
      } else {
        wait(&pid);
      }
    }
  }
}
int main(int argc, char *argv[]) {
  if (argc == 3) {
    find(argv[1], argv[2]);
  } else if (strcmp(argv[3], "-exec") == 0) {
    find_exec(argv[1], argv[2], &argv[4]);
  } else {
    printf("Usage: find <directory> <name>\n");
    exit(1);
  }
  exit(0);
}
