Slip 7
Q1]

Generate parent process to write unnamed pipe and will read from it.
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int fd[2];
    char buffer[100];
    pipe(fd);

    if (fork() == 0) {
        // Child process: read
        close(fd[1]);  
        read(fd[0], buffer, sizeof(buffer));
        printf("Child read: %s\n", buffer);
        close(fd[0]);
    } else {
        // Parent process: write
        close(fd[0]);  
        write(fd[1], "Hello from parent!", 20);
        close(fd[1]);
        wait(NULL);
    }
    return 0;
}

Q2]

Write a C program to create an unnamed pipe. The child process will write following three messages to pipe and parent process display it.

Message1 = "Hello World"

Message2 = "Hello SPPU"

Message3 = "Linux is Funny"

#include <stdio.h>
#include <unistd.h>
#include <string.h>

int main() {
    int fd[2];
    char buffer[100];
    pipe(fd);

    if (fork() == 0) {
        // Child process: write
        close(fd[0]);  
        char *m1 = "Hello World", *m2 = "Hello SPPU", *m3 = "Linux is Funny";
        write(fd[1], m1, strlen(m1) + 1);
        write(fd[1], m2, strlen(m2) + 1);
        write(fd[1], m3, strlen(m3) + 1);
        close(fd[1]);
    } else {
        // Parent process: read
        close(fd[1]);  
        while (read(fd[0], buffer, sizeof(buffer)) > 0)
            printf("%s\n", buffer);
        close(fd[0]);
    }
    return 0;
}
