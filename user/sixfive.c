#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("arguments error!\n");
    exit(0);
  }

  char *file = argv[1];
  int fd;
  // 0: read only
  if ((fd = open(file, 0)) > 0) {
    uint byte = 1;
    // char target_char1 = '-';
    // char target_char2 = '\r';
    // char target_char3 = '\t';
    char buf[10];
    int cursor = 0;
    while (byte > 0) {
      char tmp[1];
      byte = read(fd, tmp, 1);
      // read the end of the file, print the last line
      if (byte == 0) {
        // printf("%s\n", buf);
        break;
      }
      // read the end of the line, print and clean buf
      if (tmp[0] == '\n') {
        // printf("%s\n", buf);
        int res = atoi(buf);
        memset(buf, 0, 10);
        cursor = 0;
        if (res % 5 == 0 || res % 6 == 0) {
          printf("%d\n", res);
        }
        continue;
      } else if (tmp[0] == '\r' || tmp[0] == 't' || tmp[0] == '-') {
        continue;
      } else {
        buf[cursor] = tmp[0];
        cursor += 1;
      }
    }

    exit(0);
  }
}
