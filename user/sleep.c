#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
    int i = argc;
    if (i != 2)
    {
        printf("arguments error!\n");
        exit(0);
    }

    int time = atoi(argv[1]);
    if (time == 0)
    {
        printf("parse time error!\n");
    }
    pause(time);
    printf("sleep successfully\n");
    exit(0);
}
