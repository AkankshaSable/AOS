Slip 9
Q1]

Display all the files from current directory whose size is greater than n Bytes (where n is accepted from user).
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <size_in_bytes>\n", argv[0]);
        return 1;
    }

    long limit = atol(argv[1]);
    DIR *d = opendir(".");
    if (!d) {
        perror("opendir");
        return 1;
    }

    struct dirent *e;
    struct stat st;

    while ((e = readdir(d)) != NULL) {
        if (stat(e->d_name, &st) == 0) {
            if (S_ISREG(st.st_mode) && st.st_size > limit) {
                printf("%s (size: %ld bytes)\n", e->d_name, (long)st.st_size);
            }
        }
    }

    closedir(d);
    return 0;
} run o/p->echo "hi" > small.txt
echo "This is a larger file" > big.txt
gcc slip9q1.c -o slip9q1
./slip9q1 5


Q2]

Write a C program to find file properties such as inode number, number of hard links, file permissions, file size, file access and modification time and so on of a given file using stat() system call.
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>

void print_perms(mode_t m) {
    putchar(S_ISDIR(m) ? 'd' : '-');
    putchar(m & S_IRUSR ? 'r' : '-');
    putchar(m & S_IWUSR ? 'w' : '-');
    putchar(m & S_IXUSR ? 'x' : '-');
    putchar(m & S_IRGRP ? 'r' : '-');
    putchar(m & S_IWGRP ? 'w' : '-');
    putchar(m & S_IXGRP ? 'x' : '-');
    putchar(m & S_IROTH ? 'r' : '-');
    putchar(m & S_IWOTH ? 'w' : '-');
    putchar(m & S_IXOTH ? 'x' : '-');
    putchar('\n');
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    struct stat st;
    if (stat(argv[1], &st) == -1) {
        perror("stat");
        return 1;
    }

    printf("File: %s\n", argv[1]);
    printf("Inode: %ld\n", (long)st.st_ino);
    printf("Hard links: %ld\n", (long)st.st_nlink);
    printf("Permissions: ");
    print_perms(st.st_mode);
    printf("Size: %ld bytes\n", (long)st.st_size);
    printf("Last access: %s", ctime(&st.st_atime));
    printf("Last modification: %s", ctime(&st.st_mtime));
    printf("Last status change: %s", ctime(&st.st_ctime));

    return 0;
}
o/p->echo "Hello World" > test.txt
gcc slip9q2.c -o slip9q2
./slip9q2 test.txt
