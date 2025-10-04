Slip 11
Q1]

Display all the files from current directory which are created in particular month.
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <time.h>

int main() {
    int year, month;
    printf("Enter year (e.g., 2025): ");
    scanf("%d", &year);
    printf("Enter month (1-12): ");
    scanf("%d", &month);

    DIR *d = opendir(".");
    if (!d) {
        perror("opendir");
        return 1;
    }

    struct dirent *e;
    struct stat st;

    while ((e = readdir(d)) != NULL) {
        if (stat(e->d_name, &st) == 0 && S_ISREG(st.st_mode)) {
            struct tm *t = localtime(&st.st_ctime);
            if (t->tm_year + 1900 == year && t->tm_mon + 1 == month) {
                printf("%s\n", e->d_name);
            }
        }
    }

    closedir(d);
    return 0;
}
gcc slip11q1.c -o slip11q1
./slip11q1
Q2]
Write a C program which creates a child process which catches SIGHUP, SIGINT and SIGQUIT. The parent process sends a SIGHUP or SIGINT signal after every 3 seconds. At the end of 30 seconds parent sends SIGQUIT signal to child and child terminates by displaying message "My DADDY has Killed me!!!".

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

void handler(int sig) {
    if (sig == SIGHUP) {
        printf("Child received SIGHUP\n");
    } else if (sig == SIGINT) {
        printf("Child received SIGINT\n");
    } else if (sig == SIGQUIT) {
        printf("Child received SIGQUIT\nMy DADDY has Killed me!!!\n");
        exit(0);
    }
}

int main() {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }
    if (pid == 0) {
        // Child process
        signal(SIGHUP, handler);
        signal(SIGINT, handler);
        signal(SIGQUIT, handler);
        while (1) pause();
    } else {
        // Parent process
        sleep(3);
        for (int i = 0; i < 10; i++) {
            if (i % 2 == 0) kill(pid, SIGHUP);
            else kill(pid, SIGINT);
            sleep(3);
        }
        kill(pid, SIGQUIT);
        wait(NULL);
    }
    return 0;
}
gcc slip11q2.c -o slip11q2
./slip11q2
