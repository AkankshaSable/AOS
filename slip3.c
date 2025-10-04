
Slip 3
Q1]

Print the type of file and inode number where file name accepted through Command Line.
#include <stdio.h>
#include <sys/stat.h>

void print_type(mode_t m) {
    if (S_ISREG(m)) printf("File Type: Regular File\n");
    else if (S_ISDIR(m)) printf("File Type: Directory\n");
    else if (S_ISLNK(m)) printf("File Type: Symbolic Link\n");
    else if (S_ISCHR(m)) printf("File Type: Character Device\n");
    else if (S_ISBLK(m)) printf("File Type: Block Device\n");
    else if (S_ISFIFO(m)) printf("File Type: FIFO/Named Pipe\n");
    else if (S_ISSOCK(m)) printf("File Type: Socket\n");
    else printf("File Type: Unknown\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) { 
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]); 
        return 1; 
    }
    struct stat st;
    if (stat(argv[1], &st) == -1) { 
        perror("stat"); 
        return 1; 
    }
    print_type(st.st_mode);
    printf("Inode Number: %ld\n", (long)st.st_ino);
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
        if (stat(argv[i+1], &st) == 0) 
            arr[i].size = st.st_size;
        else { 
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
