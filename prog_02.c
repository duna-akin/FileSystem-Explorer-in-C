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

// program that lists files in the given directory, if invoked with -l it also shows info about file
int main(int argc, char *argv[])
{

    // open current directory
    DIR *dir = opendir(".");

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
        // print file name regardless
        printf("File name: %s\n", entry->d_name);

        if ((argc == 2) && (strcmp(argv[1], "-l") == 0))
        {
            // initialize our stat
            struct stat st;

            // make sure
            if (stat(entry->d_name, &st) == 0)
            {
                printf("File owner: %s \n", getpwuid(st.st_uid)->pw_name);
                printf("File group: %s \n", getgrgid(st.st_gid)->gr_name);
                printf("File size: %ld bytes\n", st.st_size);
                printf("Last modified: %s", ctime(&st.st_mtime));
            }
            else
            {
                perror("stat");
            }
        }
    }

    // close directory
    closedir(dir);
    return 0;
}