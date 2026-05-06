#include "types.h"
#include "stat.h"
#include "user.h"
#include "fcntl.h"

int main(void)
{
    int fd;
    char buf[16];
    int pid;

    // do some syscalls BEFORE fork
    fd = open("README", O_RDONLY);
    read(fd, buf, 10);
    read(fd, buf, 10);
    read(fd, buf, 10);
    close(fd);

    pid = fork();

    if(pid < 0){
        printf(1, "fork failed\n");
        exit();
    }

    if(pid == 0){
        // CHILD: exit immediately, do nothing
        exit();
    }

    // PARENT ONLY reaches here
    wait();  // wait for child to fully finish

    printf(1, "=== Syscall Counter Test ===\n\n");
    printf(1, "Syscall counts:\n");
    printf(1, "fork()  [flag=1]  : %d\n", getreadcount(1));
    printf(1, "read()  [flag=5]  : %d\n", getreadcount(5));
    printf(1, "kill()  [flag=6]  : %d\n", getreadcount(6));
    printf(1, "open()  [flag=15] : %d\n", getreadcount(15));
    printf(1, "write() [flag=16] : %d\n", getreadcount(16));
    printf(1, "close() [flag=21] : %d\n", getreadcount(21));

    exit();
}
