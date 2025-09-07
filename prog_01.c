// prog_01.c
// This program is a custom implementation of the 'stat' command-line utility.
// It takes a single command-line argument, which is a path to a file or directory,
// and prints out detailed metadata about that file system object.
//
// Usage: ./prog_01 <file_or_directory_path>
// Example: ./prog_01 prog_01.c

#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <time.h>

// make sure to recompile after changes
// e.g. gcc prog_01.c -o prog_01 && ./prog_01.c big_subfolder00/small_subfolder02/smallest_subfolder21/tiny_subfolder02/file00.txt

// main function: entry point of the program.
// argc: The number of command-line arguments.
// argv: An array of command-line argument strings.
// returns 0 on success, 1 on error.
// argc is the number of arguments and argv holds the array of strings provided, argv[1] will be filepath
// e.g. ./prog_01.c big_subfolder00/small_subfolder02/smallest_subfolder21/tiny_subfolder02/file00.txt
int main(int argc, char *argv[])
{
    // declare a struct stat named st, a struct is just a bundle of fields
    struct stat st;

    // program needs to have 2 args
    if (argc != 2)
    {
        perror("args");
        return 1;
    }

    // &st is the address of the struct stat variable st where the metadata will be stored
    if (stat(argv[1], &st) == 0)
    {
        // print file name as string
        printf("File name: %s\n", argv[1]);

        // print file size as long double
        printf("File size: %ld bytes\n", st.st_size);

        // print number of blocks allocated
        printf("Blocks allocated: %ld\n", st.st_blocks);

        // print reference (link) count
        printf("Link count: %ld\n", st.st_nlink);

        // print owner user ID
        printf("Owner UID: %d\n", st.st_uid);

        // print group ID
        printf("Group GID: %d\n", st.st_gid);

        // print file mode (permissions + type)
        printf("Mode: %o\n", st.st_mode);

        // print last access, modification, and status change times
        printf("Last access: %s", ctime(&st.st_atime));
        printf("Last modified: %s", ctime(&st.st_mtime));
        printf("Last status change: %s", ctime(&st.st_ctime));
    }
    else
    {
        perror("stat");
    }

    return 0;
}
