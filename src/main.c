#include "commandline.h"
#include "commands.h"
#include <cjson/cJSON.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

#define MIN_ARGS_FOR_FILE_MODE 2 /**< Mínimo de argumentos para modo archivo  */
#define MAX_LINE_LENGTH 1024     /**< Longitud máxima de línea en archivo     */
#define SUCCESS 0                /**< Código de salida exitosa            */
#define FILE_OPEN_ERROR 1        /**< Error al abrir archivo */

void sigint_handler(int signo)
{
    (void)signo; // Marca el parámetro como intencionalmente no utilizado
    printf("\nPara salir, utiliza 'quit' o Ctrl+D\n");
    printf("$ ");
    fflush(stdout);
}

int main(int argc, char const* argv[])
{
    // Crear un objeto JSON
    cJSON* root = cJSON_CreateObject();

    // Agregar algunos elementos
    cJSON_AddStringToObject(root, "nombre", "Juan");
    cJSON_AddNumberToObject(root, "edad", 25);
    cJSON_AddBoolToObject(root, "estudiante", 1);

    // Crear un array
    cJSON* hobbies = cJSON_CreateArray();
    cJSON_AddItemToArray(hobbies, cJSON_CreateString("programación"));
    cJSON_AddItemToArray(hobbies, cJSON_CreateString("lectura"));
    cJSON_AddItemToObject(root, "hobbies", hobbies);

    // Convertir a string e imprimir
    char* string = cJSON_Print(root);
    printf("JSON creado:\n%s\n", string);

    // Liberar memoria
    free(string);
    cJSON_Delete(root);

    signal(SIGINT, sigint_handler);
    signal(SIGTSTP, SIG_IGN);

    if (argc >= MIN_ARGS_FOR_FILE_MODE)
    {
        FILE* file = fopen(argv[1], "r");
        if (file != NULL)
        {
            char* line = (char*)malloc(sizeof(char) * MAX_LINE_LENGTH);

            while (fgets(line, MAX_LINE_LENGTH, file) != NULL)
            {
                commands(line);
            }
            fclose(file);
            free(line);
            exit(SUCCESS);
        }
        else
        {
            perror("");
            exit(FILE_OPEN_ERROR);
        }
    }

    init();

    while (1)
    {
        char* command;
        command = getCommand();
        commands(command);
    }

    return SUCCESS;
}
