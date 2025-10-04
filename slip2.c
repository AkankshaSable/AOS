Slip 2
Q1]

Write a C program to find file properties such as inode number, number of hard link, File permissions, File size, File access and modification time and so on of a given file using stat() system call.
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
        close(fd[0]);  
        char *m1 = "Hello World", *m2 = "Hello SPPU", *m3 = "Linux is Funny";
        write(fd[1], m1, strlen(m1) + 1);
        write(fd[1], m2, strlen(m2) + 1);
        write(fd[1], m3, strlen(m3) + 1);
        close(fd[1]);
    } else {
        close(fd[1]);  
        while (read(fd[0], buffer, sizeof(buffer)) > 0)
            printf("%s\n", buffer);
        close(fd[0]);
    }
    return 0;
}



















