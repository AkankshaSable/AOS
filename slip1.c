Slip 1
Q1]

Write a C program Take multiple files as Command Line Arguments and print their inode numbers and file types.

#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    struct stat fileStat;
    if (argc < 2) {
        printf("Usage: %s file1 [file2 ...]\n", argv[0]);
        return 1;
    }
    for (int i = 1; i < argc; i++) {
        if (stat(argv[i], &fileStat) == -1) {
            perror("stat");
            continue;
        }
        printf("File: %s\n", argv[i]);
        printf("Inode: %ld\n", (long)fileStat.st_ino);
        if (S_ISREG(fileStat.st_mode)) printf("Type: Regular File\n");
        else if (S_ISDIR(fileStat.st_mode)) printf("Type: Directory\n");
        else if (S_ISCHR(fileStat.st_mode)) printf("Type: Character Device\n");
        else if (S_ISBLK(fileStat.st_mode)) printf("Type: Block Device\n");
        else if (S_ISFIFO(fileStat.st_mode)) printf("Type: FIFO\n");
        else if (S_ISLNK(fileStat.st_mode)) printf("Type: Symbolic Link\n");
        else if (S_ISSOCK(fileStat.st_mode)) printf("Type: Socket\n");
        else printf("Type: Unknown\n");
    }
    return 0;
}


Q2]

Write a C program to find file properties such as inode number, number of hard link, file permissions, 
file size, file access and modification time and so on of a given file using stat() system call.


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
  o/p ->gcc statdemo.c -o statdemo
       ./statdemo file1.txt
