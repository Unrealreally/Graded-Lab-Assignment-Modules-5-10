#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <time.h>

void handle_sigchld(int sig)
{
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

int main()
{
    signal(SIGCHLD, handle_sigchld);

    pid_t pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        exit(1);
    }
    else if (pid == 0)
    {
        printf("Child process started. PID = %d\n", getpid());
        sleep(5);
        exit(0);
    }
    else
    {
        printf("Parent process created child %d\n", pid);

        int status;
        time_t start = time(NULL);

        while (1)
        {
            pid_t result = waitpid(pid, &status, WNOHANG);

            if (result != 0)
                break;

            if (time(NULL) - start > 2)
            {
                printf("Child is taking too long. Sending SIGTERM...\n");
                kill(pid, SIGTERM);
                waitpid(pid, &status, 0);
                printf("Zombie process prevented. Child terminated.\n");
                break;
            }

            sleep(1);
        }
    }

    return 0;
}