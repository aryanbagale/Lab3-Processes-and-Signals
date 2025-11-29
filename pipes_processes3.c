#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <stdlib.h>

/**
 * Executes the command "cat scores | grep <arg> | sort". 
 * This program creates three processes and chains them using two pipes.
 */

int main(int argc, char **argv)
{
    int pipefd1[2];
    int pipefd2[2];
    int pid1, pid2, pid3;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <search_term>\n", argv[0]);
        return 1;
    }

    char *cat_args[] = {"cat", "scores", NULL};
    char *grep_args[] = {"grep", argv[1], NULL};
    char *sort_args[] = {"sort", NULL};

    if (pipe(pipefd1) == -1) {
        perror("pipe1");
        exit(1);
    }
    if (pipe(pipefd2) == -1) {
        perror("pipe2");
        exit(1);
    }

    pid1 = fork();
    if (pid1 == -1) {
        perror("fork1");
        exit(1);
    }

    if (pid1 == 0)
    {
        if (dup2(pipefd1[1], 1) == -1) {
            perror("dup2");
            exit(1);
        }

        close(pipefd1[0]);
        close(pipefd1[1]);
        close(pipefd2[0]);
        close(pipefd2[1]);

        execvp("cat", cat_args);
        perror("execvp cat");
        exit(1);
    }

    pid2 = fork();
    if (pid2 == -1) {
        perror("fork2");
        exit(1);
    }

    if (pid2 == 0)
    {
        if (dup2(pipefd1[0], 0) == -1) {
            perror("dup2");
            exit(1);
        }

        if (dup2(pipefd2[1], 1) == -1) {
            perror("dup2");
            exit(1);
        }

        close(pipefd1[0]);
        close(pipefd1[1]);
        close(pipefd2[0]);
        close(pipefd2[1]);

        execvp("grep", grep_args);
        perror("execvp grep");
        exit(1);
    }

    pid3 = fork();
    if (pid3 == -1) {
        perror("fork3");
        exit(1);
    }

    if (pid3 == 0)
    {
        if (dup2(pipefd2[0], 0) == -1) {
            perror("dup2");
            exit(1);
        }

        close(pipefd1[0]);
        close(pipefd1[1]);
        close(pipefd2[0]);
        close(pipefd2[1]);

        execvp("sort", sort_args);
        perror("execvp sort");
        exit(1);
    }

    close(pipefd1[0]);
    close(pipefd1[1]);
    close(pipefd2[0]);
    close(pipefd2[1]);

    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
    waitpid(pid3, NULL, 0);

    return 0;
}
