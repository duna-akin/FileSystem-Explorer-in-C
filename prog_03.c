#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>   // opendir, readdir, closedir
#include <sys/stat.h> // lstat, struct stat, S_ISDIR
#include <unistd.h>   // getcwd
#include <limits.h>   // PATH_MAX
#include <errno.h>    // errno

#include <limits.h> // PATH_MAX

#ifndef PATH_MAX
#define PATH_MAX 4096 // fallback; typical linux max
#endif

// print indentation
static void indent(int depth)
{
    for (int i = 0; i < depth; i++)
    {
        putchar(' ');
        putchar(' ');
    }
}

// join parent + "/" + name into out
// returns 0 on success, -1 on truncation
static int join_path(char out[PATH_MAX], const char *parent, const char *name)
{
    int n = snprintf(out, PATH_MAX, "%s/%s", parent, name);
    if (n < 0 || n >= (int)PATH_MAX)
        return -1;
    return 0;
}

// recursive walk
static void walk(const char *path, int depth)
{
    struct stat st;

    // use lstat so we don't follow symlinks automatically
    if (lstat(path, &st) != 0)
    {
        indent(depth);
        printf("%s [error: %s]\n", path, strerror(errno));
        return;
    }

    // if it's a directory, print its name and recurse into entries
    if (S_ISDIR(st.st_mode))
    {
        // print the directory itself
        indent(depth);
        printf("%s/\n", path);

        DIR *dir = opendir(path);
        if (!dir)
        {
            indent(depth + 1);
            printf("[opendir failed: %s]\n", strerror(errno));
            return;
        }

        struct dirent *entry;
        while ((entry = readdir(dir)) != NULL)
        {
            // skip . and ..
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
                continue;

            char child[PATH_MAX];
            if (join_path(child, path, entry->d_name) != 0)
            {
                indent(depth + 1);
                printf("%s/%s [path too long]\n", path, entry->d_name);
                continue;
            }

            // recurse into children
            walk(child, depth + 1);
        }

        closedir(dir);
    }
    else
    {
        // regular file (or symlink, socket, etc.) → just print the path
        indent(depth);
        printf("%s\n", path);
    }
}

int main(int argc, char *argv[])
{
    // decide start path
    char start[PATH_MAX];

    if (argc == 1)
    {
        // no args → use cwd
        if (!getcwd(start, sizeof(start)))
        {
            perror("getcwd");
            return 1;
        }
    }
    else if (argc == 2)
    {
        // one arg → use it as start
        if (strlen(argv[1]) >= sizeof(start))
        {
            fprintf(stderr, "start path too long\n");
            return 1;
        }
        strcpy(start, argv[1]);
    }
    else
    {
        // usage hint
        fprintf(stderr, "usage: %s [start-directory]\n", argv[0]);
        return 1;
    }

    // walk the tree
    walk(start, 0);
    return 0;
}
