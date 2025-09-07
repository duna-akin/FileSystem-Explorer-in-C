#include <stdio.h>

// when you call readdir(), it gives you back a pointer to a struct dirent. a struct is a bundle of fields
#include <dirent.h>
#include <sys/stat.h>
#include <time.h>
#include <string.h>

// program that lists files in the given directory, if invoked with -l it also shows info about file
int main(int argc, char *argv[])
{
    // open current directory
    DIR *dir = opendir(".");
    struct dirent *entry;

    while ((entry = readdir(dir)) != NULL)
    {
        printf("%s\n", entry->d_name);

        if ((argc == 2) && (strcmp(argv[1], "-l") == 0))
        {
            struct stat st;

            if (stat(entry->d_name, &st) == 0)
            {
                printf("File name: %s\n", entry->d_name);
                printf("File size: %ld bytes\n", st.st_size);
                printf("Last modified: %s", ctime(&st.st_mtime));
            }
            else
            {
                perror("stat");
            }
        }
    }

    closedir(dir);

    return 0;
}