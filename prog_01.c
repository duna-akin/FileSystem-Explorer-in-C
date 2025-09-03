#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <time.h>

// to get the arguments from the command line you would need to put in arguments within
// argc is the number of arguments and argv holds the array of strings provided, argv[1] will be filepath
// e.g. ./prog_01.c big_subfolder00/small_subfolder02/smallest_subfolder21/tiny_subfolder02/file00.txt
int main(int argc, char *argv[])
{
    struct stat st;

    if (stat(argv[0], &st) == 0)
    {
        printf("File size: %ld bytes\n", st.st_size);
        printf("Last modified: %s", ctime(&st.st_mtime));
    }
    else
    {
        perror("stat");
    }

    return 0;
}