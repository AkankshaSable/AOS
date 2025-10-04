Slip 6
Q1]

Write a C program that redirects standard output to a file output.txt.
#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *f = freopen("output.txt", "w", stdout);
    if (!f) {
        perror("freopen");
        exit(1);
    }
    printf("Redirected output example\n");
    fclose(f);
    return 0;
}
gcc slip6q1.c -o slip6q1
./slip6q1
cat output.txt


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
gcc slip6q2.c -o slip6q2
echo "Hello World" > demo.txt
./slip6q2 demo.txt
