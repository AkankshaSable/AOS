Q.1] Write a C program that redirects standard output to a file output.txt. (use of dup and
open system call)
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    int fd = open("output.txt", O_WRONLY|O_CREAT|O_TRUNC, 0644);
    dup2(fd, STDOUT_FILENO);
    close(fd);
    printf("Output redirected using dup2\n");
    return 0;
}
 run o/p->gcc slip10q1.c -o slip10q1
./slip10q1
cat output.txt


Q.2] Write a C program to create an unnamed pipe. The child process will write following three messages to pipe and parent process display it. Message1 = “Hello World” Message2 = “Hello SPPU” Message3 = “Linux is Funny”.
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main() {
    int fd[2];
    char buffer[100];

    pipe(fd);
    pid_t pid = fork();

    if (pid == 0) {
        close(fd[0]);

        char *m1 = "Hello World";
        char *m2 = "Hello SPPU";
        char *m3 = "Linux is Funny";

        write(fd[1], m1, strlen(m1) + 1);
        write(fd[1], m2, strlen(m2) + 1);
        write(fd[1], m3, strlen(m3) + 1);

        close(fd[1]);
    } else {
        close(fd[1]);

        while (read(fd[0], buffer, sizeof(buffer)) > 0) {
            printf("Parent received: %s\n", buffer);
        }

        close(fd[0]);
        wait(NULL);
    }

    return 0;
}

