// prog_02.c
// This program lists the files in a given directory.
// By default, it prints only the file names.
// If the -l flag is provided, it displays detailed information for each file,
// including owner, group, size, and last modification time.
//
// Usage: ./prog_02 [-l] [directory_path]
// Example (simple): ./prog_02
// Example (long): ./prog_02 -l .

#include <stdio.h>

#include <dirent.h>

// for stat call
#include <sys/stat.h>

// for ctime
#include <time.h>

// for comparing string
#include <string.h>

// for getting file owner
#include <pwd.h>

// for getting group name
#include <grp.h>

// main function: entry point of the program.
// Parses command-line arguments to determine the mode (long or simple) and the target directory.
// It then reads the directory and prints its contents.
// argc: The number of command-line arguments.
// argv: An array of command-line argument strings.
// returns 0 on success, 1 on error.
// program that lists files in the given directory, if invoked with -l it also shows info about file
int main(int argc, char *argv[])
{

    // simple logic tree for checking different input conditions
    int long_mode = 0;
    char *dir_path = ".";

    if (argc == 2)
    {
        if (strcmp(argv[1], "-l") == 0)
        {
            long_mode = 1;
        }
        else
        {
            dir_path = argv[1];
        }
    }
    else if (argc == 3)
    {
        long_mode = 1;
        dir_path = argv[2];
    }

    // open directory
    DIR *dir = opendir(dir_path);

    // check if dir is null
    if (dir == NULL)
    {
        perror("opendir");
        return 1;
    }

    // declare the pointer to files
    struct dirent *entry;

    // when you call readdir(), it gives you back a pointer to a struct dirent. also make sure it's not null
    while ((entry = readdir(dir)) != NULL)
    {

        // initialize our stat
        struct stat st;

        char fullpath[512];
        // use dir_path instead of "myfolder"
        snprintf(fullpath, sizeof(fullpath), "%s/%s", dir_path, entry->d_name);

        // now pass fullpath to stat
        if (stat(fullpath, &st) != 0)
        {
            perror("stat");
            continue;
        }

        // print file name regardless
        printf("File name: %s\n", entry->d_name);

        // FIX: use long_mode instead of checking argc/argv again
        if (long_mode)
        {
            char perms[11];
            perms[0] = S_ISDIR(st.st_mode) ? 'd' : '-';
            perms[1] = (st.st_mode & S_IRUSR) ? 'r' : '-';
            perms[2] = (st.st_mode & S_IWUSR) ? 'w' : '-';
            perms[3] = (st.st_mode & S_IXUSR) ? 'x' : '-';
            perms[4] = (st.st_mode & S_IRGRP) ? 'r' : '-';
            perms[5] = (st.st_mode & S_IWGRP) ? 'w' : '-';
            perms[6] = (st.st_mode & S_IXGRP) ? 'x' : '-';
            perms[7] = (st.st_mode & S_IROTH) ? 'r' : '-';
            perms[8] = (st.st_mode & S_IWOTH) ? 'w' : '-';
            perms[9] = (st.st_mode & S_IXOTH) ? 'x' : '-';
            perms[10] = '\0';
            printf("Permissions: %s\n", perms);
            printf("File owner: %s \n", getpwuid(st.st_uid)->pw_name);
            printf("File group: %s \n", getgrgid(st.st_gid)->gr_name);
            printf("File size: %ld bytes\n", st.st_size);
            printf("Last modified: %s", ctime(&st.st_mtime));
        }
    }

    // close directory
    closedir(dir);
    return 0;
}
