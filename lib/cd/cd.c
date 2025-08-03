#include "cd.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

char* get_current_dir()
{
    size_t size = INITIAL_BUFFER_SIZE;
    char* buffer = malloc(size);
    if (buffer == NULL)
    {
        perror("malloc");
        return NULL;
    }

    while (getcwd(buffer, size) == NULL)
    {
        if (errno != ERANGE)
        {
            perror("getcwd");
            free(buffer);
            return NULL;
        }
        size *= 2;
        char* new_buffer = realloc(buffer, size);
        if (new_buffer == NULL)
        {
            perror("realloc");
            free(buffer);
            return NULL;
        }
        buffer = new_buffer;
    }

    return buffer;
}

void cd(char* directory)
{
    directory = strtok(NULL, "");

    if (directory == NULL || *directory == '\0')
    {
        directory = getenv("HOME");
        if (directory == NULL)
        {
            fprintf(stderr, "cd: HOME not set\n");
            return;
        }
    }
    else if (strcmp(directory, "-") == 0)
    {
        directory = getenv("OLDPWD");
        if (directory == NULL)
        {
            fprintf(stderr, "cd: OLDPWD not set\n");
            return;
        }
        printf("%s\n", directory);
    }

    if (chdir(directory) == -1)
    {
        perror("cd");
        return;
    }

    char* cwd = get_current_dir();
    if (cwd == NULL)
    {
        return;
    }

    setenv("OLDPWD", getenv("PWD"), 1);
    setenv("PWD", cwd, 1);
    free(cwd);
}
