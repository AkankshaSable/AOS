Slip 5
Q1]

Read the current directory and display the name of the files, no of files in current directory.
#include <stdio.h>
#include <dirent.h>

int main() {
    struct dirent *de;
    DIR *dr = opendir(".");
    int count = 0;

    if (!dr) {
        printf("Cannot open directory.\n");
        return 1;
    }

    while ((de = readdir(dr)) != NULL) {
        printf("%s\n", de->d_name);
        count++;
    }

    closedir(dr);
    printf("Total files: %d\n", count);
    return 0;
}
  gcc slip5.c -o slip5
  ./slip5
Q2]

Write a C program to create n child processes. When all n child processes terminate, display total cumulative time children spent in user and kernel mode.


#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/resource.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <n>\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    struct rusage usage;
    struct timeval total_utime = {0,0}, total_stime = {0,0};

    for (int i = 0; i < n; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            // Child: do some work
            for (volatile int j = 0; j < 1000000; j++);
            exit(0);
        }
    }

    for (int i = 0; i < n; i++) {
        wait3(NULL, 0, &usage);
        total_utime.tv_sec += usage.ru_utime.tv_sec;
        total_utime.tv_usec += usage.ru_utime.tv_usec;
        total_stime.tv_sec += usage.ru_stime.tv_sec;
        total_stime.tv_usec += usage.ru_stime.tv_usec;
    }

    printf("Total user time: %ld.%06ld sec\n",
           (long)total_utime.tv_sec, (long)total_utime.tv_usec);
    printf("Total system time: %ld.%06ld sec\n",
           (long)total_stime.tv_sec, (long)total_stime.tv_usec);

    return 0;
}


o/p->gcc slip5.c -o slip5 
     ./slip5 3 
