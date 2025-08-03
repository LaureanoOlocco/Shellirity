#include "commands.h"
#include "cd.h"
#include "clear.h"
#include "commandline.h"
#include "echo.h"
#include "exit.h"
#include "monitor_commands.h"
#include "program.h"
#include "scan.h"
#include <cjson/cJSON.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

char* getCommand(void)
{
    prompt();
    char* command = (char*)malloc(sizeof(char) * MAX_COMMAND_LENGTH);
    if (command == NULL)
    {
        perror("Failed to allocate memory for command");
        exit(EXIT_FAILURE);
    }
    if (fgets(command, MAX_COMMAND_LENGTH, stdin) == NULL)
    {
        free(command);
        exit(EXIT_SUCCESS);
    }
    return command;
}

void commands(char* command)
{
    int background = 0;      /**< Flag para ejecución en background */
    char* outputFile = NULL; /**< Archivo para redirección de salida */

    /* Elimina el carácter de nueva línea */
    command[strcspn(command, "\n")] = '\0';

    /* Detecta si hay & para ejecución en background */
    if (strrchr(command, '&'))
    {
        printf("Entrando a background\n");
        background = 1;
    }

    /* Manejo de redirección de salida */
    char* redirect = strchr(command, '>');
    if (redirect)
    {
        *redirect = '\0'; // Termina el comando antes del '>'
        redirect++;       // Avanza al siguiente carácter después de '>'
        while (*redirect == ' ')
            redirect++; // Salta espacios en blanco
        outputFile = redirect;
    }

    /* Elimina el & del comando */
    command[strcspn(command, "&")] = '\0';

    /* Manejo de pipes */
    char* pipeCommands[MAX_PIPE_COMMANDS]; // Suponiendo un máximo de 10 comandos en pipe
    int numPipes = 0;
    char* token = strtok(command, "|");
    while (token != NULL)
    {
        pipeCommands[numPipes++] = token;
        token = strtok(NULL, "|");
    }

    if (numPipes > 1)
    {
        // Llama a la función para manejar múltiples comandos con pipes
        executePipedCommands(pipeCommands, numPipes);
    }
    else
    {
        /* Hace una copia del comando completo antes de tokenizar */
        char* cmdCopy = strdup(command);
        if (cmdCopy == NULL)
        {
            perror("Error al duplicar comando");
            return;
        }

        /* Obtiene primer token (nombre del comando) para comparar */
        char* firstToken = strtok(command, " \t");

        if (firstToken != NULL)
        {
            /* Procesa comandos internos */
            if (!strcmp(firstToken, "quit"))
            {
                exitShell();
                cleanup();
            }
            else if (!strcmp(firstToken, "cd"))
                cd(cmdCopy);
            else if (!strcmp(firstToken, "clr"))
                clr(cmdCopy);
            else if (!strcmp(firstToken, "echo"))
            {
                // Redirige la salida si es necesario
                if (outputFile)
                {
                    FILE* file = fopen(outputFile, "w");
                    if (file)
                    {
                        fprintf(file, "%s\n", cmdCopy + ECHO_OFFSET);
                        fclose(file);
                    }
                    else
                    {
                        perror("Error al abrir el archivo");
                    }
                }
                else
                {
                    echo(cmdCopy);
                }
            }
            else if (!strcmp(firstToken, "start_monitor"))
                start_monitor();
            else if (!strcmp(firstToken, "stop_monitor"))
                stop_monitor();
            else if (!strcmp(firstToken, "status_monitor"))
                status_monitor();
            else if (!strcmp(firstToken, "set_config"))
            {
                // Extrae el segundo y tercer argumento (clave y valor)
                char* key = strtok(NULL, " \t");
                char* value = strtok(NULL, " \t");
                if (key && value)
                {
                    set_config(key, value);
                }
                else
                {
                    printf("Uso: set_config <clave> <valor>\n");
                }
            }
            else if (!strcmp(firstToken, "get_config"))
            {
                // Extrae el segundo argumento (clave)
                char* key = strtok(NULL, " \t");
                if (key)
                {
                    get_config(key);
                }
                else
                {
                    printf("Uso: get_config <clave>\n");
                }
            }
            else if (!strcmp(firstToken, "scan"))
            {
                scan();
            }
            /* Si no es comando interno, intenta ejecutar como programa */
            else
                programInvocation(cmdCopy, background);
        }

        free(cmdCopy);
    }
}
