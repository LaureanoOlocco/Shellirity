#include "echo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void echo(char* command)
{
    command = strtok(NULL, " ");

    if (command == NULL)
    {
        printf("\n");
        return;
    }
    else if (command[0] == '$')
    {
        for (size_t i = 0; i < strlen(command); i++)
            command[i] = command[i + 1];
        char* env = getenv(command);
        if (env != NULL)
            printf("%s\n", env);
        else
            printf("\n");
        return;
    }
    else
    {
        while (command != NULL)
        {
            printf("%s ", command);
            command = strtok(NULL, " ");
        }
        printf("\n");
    }
}
