#include "clear.h"
#include <stdio.h>
#include <string.h>

void clr(char* command)
{
    if (command == NULL || strtok(command, "") == NULL)
    {
        fprintf(stdout, "\33[2J");
        fprintf(stdout, "\33[1;1H");
    }
    else
    {
        printf("Invalid usage of clr\n");
    }
}
