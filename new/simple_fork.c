#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }
    else if (pid == 0)
        printf("Child: PID = %d, PPID = %d\n", getpid(), getppid());
    else {
        wait(NULL);
        printf("Parent: PID = %d\n", getpid());
    }
    return 0;
}
