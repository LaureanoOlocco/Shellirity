#include "program.h"
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

int flags[BACKGROUNDTASK] = {0};     /**<  Inicializa el arreglo de flags en 0 */
int jobId = 0;                       /**<  Inicializa el jobId en 0 */
int jobIdBg[BACKGROUNDTASK] = {0};   /**< Inicializa el arreglo de jobIdBg en 0 */
pid_t pidInBg[BACKGROUNDTASK] = {0}; /**< Inicializa el arreglo de pidInBg en 0 */

char** decod(char* program)
{

    char* programCopy = strdup(program);
    if (programCopy == NULL)
    {
        perror("Error al duplicar el programa");
        exit(EXIT_FAILURE);
    }

    // Inicializar con espacio para el primer argumento y el NULL final
    char** parameters = (char**)malloc(sizeof(char*) * INITIAL_PARAM_SIZE);
    if (parameters == NULL)
    {
        perror("Error al asignar memoria");
        free(programCopy);
        exit(EXIT_FAILURE);
    }

    size_t i = 0;
    char* token = strtok(programCopy, " \t\n"); // Agregar \t y \n como delimitadores
    while (token != NULL)
    {
        // Debug: Imprimir cada token encontrado

        parameters[i] = strdup(token);
        if (parameters[i] == NULL)
        {
            perror("Error al duplicar token");
            // Liberar memoria previamente asignada
            for (size_t j = 0; j < i; j++)
            {
                free(parameters[j]);
            }
            free(parameters);
            free(programCopy);
            exit(EXIT_FAILURE);
        }

        i++;
        // Reallocar para el siguiente token
        char** temp = (char**)realloc(parameters, sizeof(char*) * (i + INITIAL_PARAM_SIZE));
        if (temp == NULL)
        {
            perror("Error al reasignar memoria");
            // Liberar memoria previamente asignada
            for (size_t j = 0; j < i; j++)
            {
                free(parameters[j]);
            }
            free(parameters);
            free(programCopy);
            exit(EXIT_FAILURE);
        }
        parameters = temp;

        token = strtok(NULL, " \t\n");
    }

    // Asegurar que el último elemento sea NULL
    parameters[i] = NULL;

    free(programCopy);
    return parameters;
}

void chldHandler(int sig __attribute__((unused)))
{ // Mark sig as unused to avoid warning
    pid_t pid;
    int status;

    for (int i = 0; i < BACKGROUNDTASK; i++)
    {
        pid = waitpid(WAIT_ANY_CHILD, &status, WNOHANG);
        if (pid == pidInBg[i] && pidInBg[i] != 0)
        {
            flags[i] = 1;
            break;
        }
    }
}

void programInvocation(char* program, int back)
{
    char** parameters = decod(program);
    if (!parameters)
    {
        return;
    }


    int forkSuccess = fork();
    switch (forkSuccess)
    {
    case -1: // Error en fork
        perror("Error al crear el proceso hijo");
        free(parameters);
        return;

    case 0: { // Proceso hijo
        // Configurar el manejador de señales por defecto
        signal(SIGINT, SIG_DFL);
        signal(SIGQUIT, SIG_DFL);
        signal(SIGTSTP, SIG_DFL);
        signal(SIGTTIN, SIG_DFL);
        signal(SIGTTOU, SIG_DFL);

        if (execvp(parameters[0], parameters) == -1)
        {
            switch (errno)
            {
            case ENOENT:
                fprintf(stderr, "Error: El programa '%s' no existe\n", parameters[0]);
                break;
            case EACCES:
                fprintf(stderr, "Error: No hay permiso para ejecutar '%s'\n", parameters[0]);
                break;
            default:
                perror("Error al ejecutar el programa");
                break;
            }
            _exit(EXIT_FAILURE); // Usar _exit en lugar de exit
        }
        break;
    }

    default: { // Proceso padre
        int status;
        if (!back)
        {
            // Espera si es un proceso en foreground
            waitpid(forkSuccess, &status, WAIT_NO_OPTIONS);

            // Solo mostrar mensaje de error si el proceso terminó anormalmente
            if (WIFSIGNALED(status))
            {
                fprintf(stderr, "El programa fue terminado por la señal: %d\n", WTERMSIG(status));
            }
        }
        else
        {
            // Proceso en background
            printf("[%d] %d\n", jobId++, forkSuccess); // Imprime el jobId y el process id
        }
        break;
    }
    }

    // Liberar memoria
    for (int i = 0; parameters[i] != NULL; i++)
    {
        free(parameters[i]);
    }
    free(parameters);
}

void executePipedCommands(char* commands[], int numCommands)
{
    int pipefds[2 * (numCommands - 1)];
    pid_t pid;
    int status;
    int i;

    // Crear los pipes necesarios
    for (i = 0; i < numCommands - 1; i++)
    {
        if (pipe(pipefds + i * 2) < 0)
        {
            perror("Error al crear pipe");
            exit(EXIT_FAILURE);
        }
    }

    for (i = 0; i < numCommands; i++)
    {
        pid = fork();
        if (pid == 0)
        {
            // Proceso hijo

            // Redirigir la entrada del pipe anterior si no es el primer comando
            if (i != 0)
            {
                if (dup2(pipefds[(i - 1) * 2], STDIN_FD) < 0)
                {
                    perror("Error en dup2 (entrada)");
                    exit(EXIT_FAILURE);
                }
            }

            // Redirigir la salida al siguiente pipe si no es el último comando
            if (i != numCommands - 1)
            {
                if (dup2(pipefds[i * 2 + 1], STDOUT_FD) < 0)
                {
                    perror("Error en dup2 (salida)");
                    exit(EXIT_FAILURE);
                }
            }

            // Cerrar todos los pipes en el proceso hijo
            for (int j = 0; j < 2 * (numCommands - 1); j++)
            {
                close(pipefds[j]);
            }

            // Decodificar el comando actual en argumentos
            char** parameters = decod(commands[i]);

            if (execvp(parameters[0], parameters) < 0)
            {
                perror("Error al ejecutar el comando");
                free(parameters);
                exit(EXIT_FAILURE);
            }
            free(parameters);
        }
        else if (pid < 0)
        {
            perror("Error en fork");
            exit(EXIT_FAILURE);
        }
    }

    // Cerrar todos los pipes en el proceso padre
    for (i = 0; i < 2 * (numCommands - 1); i++)
    {
        close(pipefds[i]);
    }

    // Esperar a que todos los procesos hijos terminen
    for (i = 0; i < numCommands; i++)
    {
        wait(&status);
    }
}

