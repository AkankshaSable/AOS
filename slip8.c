Slip 8
Q1]

Write a C program that print the exit status of a terminated child process.
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid;
    int status;

    pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }
    if (pid == 0) {
        // Child process
        printf("Child (pid=%d) exiting with status 42\n", getpid());
        _exit(42);
    } else {
        // Parent process
        if (wait(&status) < 0) {
            perror("wait");
            return 1;
        }
        if (WIFEXITED(status)) {
            printf("Child exited normally with status %d\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Child terminated by signal %d\n", WTERMSIG(status));
        } else {
            printf("Child terminated abnormally\n");
        }
    }
    return 0;
}

Q2]

Write a C program which receives file names as command line arguments and display those filenames in ascending order according to their sizes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

typedef struct {
    char *name;
    off_t size;
} FileInfo;

int cmp(const void *a, const void *b) {
    const FileInfo *A = a, *B = b;
    if (A->size < B->size) return -1;
    if (A->size > B->size) return 1;
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s file1 [file2 ...]\n", argv[0]);
        return 1;
    }

    int n = argc - 1;
    FileInfo *arr = malloc(n * sizeof(FileInfo));

    for (int i = 0; i < n; ++i) {
        struct stat st;
        arr[i].name = argv[i+1];
        if (stat(argv[i+1], &st) == 0) {
            arr[i].size = st.st_size;
        } else {
            perror(argv[i+1]);
            arr[i].size = -1;
        }
    }

    qsort(arr, n, sizeof(FileInfo), cmp);

    printf("Files in ascending order of size:\n");
    for (int i = 0; i < n; ++i) {
        if (arr[i].size >= 0) 
            printf("%s (size: %ld bytes)\n", arr[i].name, (long)arr[i].size);
        else 
            printf("%s (size: unknown)\n", arr[i].name);
    }

    free(arr);
    return 0;
}


 run o/p->echo "aaa" > a.txt
echo "bbbbbb" > b.txt
echo "cc" > c.txt
gcc slip8q2.c -o slip8q2
./slip8q2 a.txt b.txt c.txt
