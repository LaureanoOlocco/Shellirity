#include "commandline.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Definición de las variables globales
char* userName = NULL;      /**< Nombre del usuario del sistema */
char* hostName = NULL;      /**< Nombre del host del sistema */
char* userDirectory = NULL; /**< Directorio actual del usuario */

static void getUserName(char** userName)
{
    *userName = getenv("USER");
    if (*userName == NULL)
    {
        *userName = "user";
    }
}

static void getHostName(char** hostName)
{
    if (gethostname(*hostName, MAX_HOSTNAME_LENGTH) != 0)
    {
        strncpy(*hostName, "host", MAX_HOSTNAME_LENGTH - 1);
        (*hostName)[MAX_HOSTNAME_LENGTH - 1] = '\0';
    }
}

static void welcomeMessage(void)
{
    printf("..................................\n");
    printf(".            Laures Shell        .\n");
    printf(". By: Laureano Olocco            .\n");
    printf("..................................\n");
}

void init(void)
{
    welcomeMessage();

    userName = (char*)malloc(sizeof(char) * MAX_USERNAME_LENGTH);
    if (userName == NULL)
    {
        perror("Failed to allocate memory for userName");
        exit(EXIT_FAILURE);
    }
    getUserName(&userName);

    hostName = (char*)malloc(sizeof(char) * MAX_HOSTNAME_LENGTH);
    if (hostName == NULL)
    {
        perror("Failed to allocate memory for hostName");
        free(userName);
        exit(EXIT_FAILURE);
    }
    getHostName(&hostName);

    size_t userDirLength = strlen(HOME_PREFIX) + strlen(userName) + 1;
    if (userDirLength > MAX_PATH_LENGTH)
    {
        fprintf(stderr, "Path length exceeds maximum allowed\n");
        free(userName);
        free(hostName);
        exit(EXIT_FAILURE);
    }

    userDirectory = (char*)malloc(sizeof(char) * MAX_PATH_LENGTH);
    if (userDirectory == NULL)
    {
        perror("Failed to allocate memory for userDirectory");
        free(userName);
        free(hostName);
        exit(EXIT_FAILURE);
    }

    snprintf(userDirectory, MAX_PATH_LENGTH, "%s%s", HOME_PREFIX, userName);
}

void prompt(void)
{
    char cwd[MAX_PATH_LENGTH];

    // Usamos hostName y userName ya inicializados en init()
    if (getcwd(cwd, sizeof(cwd)) == NULL)
    {
        perror("getcwd");
        strcpy(cwd, "unknown");
    }

    // Reemplazar el directorio home con "~"
    if (userDirectory != NULL)
    {
        char* home_in_path = strstr(cwd, userDirectory);
        if (home_in_path == cwd)
        {
            cwd[0] = '~';
            memmove(cwd + 1, cwd + strlen(userDirectory), strlen(cwd) - strlen(userDirectory) + 1);
        }
    }

    // Determinar si el usuario es root (simplificado)
    if (getuid() == 0)
    {
        printf(ANSI_COLOR_RED "┌──(" ANSI_COLOR_RED "%s@%s" ANSI_COLOR_BLUE ")-[" ANSI_COLOR_WHITE "%s" ANSI_COLOR_RED
                              "]\n└─# " ANSI_COLOR_RESET,
               userName, hostName, cwd);
    }
    else
    {
        printf(ANSI_COLOR_BLUE "┌──(" ANSI_COLOR_BLUE "%s@%s" ANSI_COLOR_BLUE ")-[" ANSI_COLOR_WHITE
                               "%s" ANSI_COLOR_BLUE "]\n└─$ " ANSI_COLOR_RESET,
               userName, hostName, cwd);
    }
}

void cleanup(void)
{
    free(userName);
    free(hostName);
    free(userDirectory);
}
