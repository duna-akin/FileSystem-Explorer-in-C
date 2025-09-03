#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <time.h>

int main()
{
    // store file information
    struct stat st;

    if (stat("big_subfolder01/small_subfolder12/smallest_subfolder121/file00.txt", &st) == 0)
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