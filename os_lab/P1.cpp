#include <stdio.h>
#include <dirent.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
void my_ls()
{
    char dirname[256];
    DIR *p;
    struct dirent *d;
    printf("Enter directory name (enter complete path)\n");
    scanf("%255s", dirname);
    p = opendir(dirname);
    if (p == NULL)
    {
        perror("Cannot find directory");
        exit(-1);
    }
    while ((d = readdir(p)))
        printf("%s\n", d->d_name);
    closedir(p);
}
void my_cp(const char *src, const char *dst)
{
    int f1, f2;
    char buff[50];
    long int n;
    if (((f1 = open(src, O_RDONLY)) == -1) ||
        ((f2 = open(dst, O_CREAT | O_WRONLY | O_TRUNC, 0700)) == -1))
    {
        perror("problem in file");
        exit(1);
    }
    while ((n = read(f1, buff, 50)) > 0)
        if (write(f2, buff, n) != n)
        {
            perror("problem in writing");
            exit(3);
        }
    if (n == -1)
    {
        perror("problem in reading");
        exit(2);
    }
    close(f1);
    close(f2);
}
int main(int argc, char *argv[])
{
    if (argc >= 2 && argv[1][0] == 'l')
        my_ls();
    else if (argc == 4 && argv[1][0] == 'c')
        my_cp(argv[2], argv[3]);
    else
        printf("Usage:\n  %s ls\n  %s cp <source> <destination>\n", argv[0], argv[0]);
    return 0;
}
