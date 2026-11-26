#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    for (int i = 1; i <= 2; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            return 1;
        }
        if (pid == 0) {
            printf("Child %d: PID = %d\n", i, getpid());
            return 0;   // Child must not fork again.
        }
    }
    wait(NULL);
    wait(NULL);
    printf("Parent: both children finished\n");
    return 0;
}
