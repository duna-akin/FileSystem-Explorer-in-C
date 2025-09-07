#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <time.h>

// make sure to recompile after changes
// e.g. gcc prog_01.c -o prog_01 && ./prog_01.c big_subfolder00/small_subfolder02/smallest_subfolder21/tiny_subfolder02/file00.txt

// argc is the number of arguments and argv holds the array of strings provided, argv[1] will be filepath
// e.g. ./prog_01.c big_subfolder00/small_subfolder02/smallest_subfolder21/tiny_subfolder02/file00.txt
int main(int argc, char *argv[])
{
    struct stat st;

    // program needs to have 2 args
    if (argc != 2)
    {
        perror("args");
        return 0;
    }

    // &st is the address of the struct stat variable st where the metadata will be stored
    if (stat(argv[1], &st) == 0)
    {
        // print file name as string
        printf("File name: %s\n", argv[1]);

        // print file size as long double
        printf("File size: %ld bytes\n", st.st_size);

        // print last time file was modified as string
        printf("Last modified: %s", ctime(&st.st_mtime));
    }
    else
    {
        perror("stat");
    }

    return 0;
}