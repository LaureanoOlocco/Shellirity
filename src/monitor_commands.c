#include "monitor_commands.h"
#include <cjson/cJSON.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

// /**
//  * @brief Variables globales para el control del proceso de monitoreo
//  */

// /** @var monitor_pid
//  * @brief Identificador del proceso (PID) del monitor
//  * Almacena el PID del proceso hijo que ejecuta el monitoreo.
//  * Un valor de -1 indica que no hay proceso de monitoreo en ejecución.
//  */
// pid_t monitor_pid = -1;

// /** @var monitoring_active
//  * @brief Bandera que indica el estado del monitoreo
//  * Valores posibles:
//  * - 0: El monitoreo está inactivo
//  * - 1: El monitoreo está activo y ejecutándose
//  */
// int monitoring_active = 0;

pid_t monitor_pid = MONITOR_PID;
int monitoring_active = MONITORING_INACTIVE;

void start_monitor()
{
    if (monitoring_active)
    {
        printf("El monitoreo ya está en ejecución.\n");
        return;
    }

    monitor_pid = fork();

    if (monitor_pid < 0)
    {
        perror("Error al crear el proceso de monitoreo");
    }
    else if (monitor_pid == 0)
    {
        execl("../lib/monitor/metrics", "metrics", NULL);
        perror("Error al ejecutar el programa de monitoreo");
        exit(1);
    }
    else
    {
        monitoring_active = 1;
        printf("Monitoreo iniciado en el proceso %d.\n", monitor_pid);
    }
}

void stop_monitor()
{
    if (!monitoring_active || monitor_pid == -1)
    {
        printf("No hay un proceso de monitoreo activo.\n");
        return;
    }

    if (kill(monitor_pid, SIGTERM) == -1)
    {
        perror("Error al intentar detener el proceso de monitoreo");
        return;
    }

    // Esperar a que el proceso hijo termine
    int status;
    waitpid(monitor_pid, &status, 0);

    monitoring_active = 0;
    monitor_pid = -1;
    printf("Proceso de monitoreo detenido.\n");
}

void status_monitor()
{
    if (!monitoring_active || monitor_pid == -1)
    {
        printf("Estado del monitor: INACTIVO\n");
        return;
    }

    // Verificar si el proceso realmente está corriendo
    if (kill(monitor_pid, 0) == 0)
    {
        printf("Estado del monitor: ACTIVO\n");
        printf("PID del proceso: %d\n", monitor_pid);

        // Opcional: Leer información adicional del proceso desde /proc
        char proc_path[PROC_PATH_SIZE];
        snprintf(proc_path, sizeof(proc_path), "/proc/%d/status", monitor_pid);
        FILE* proc_file = fopen(proc_path, "r");
        if (proc_file != NULL)
        {
            char line[LINE_BUFFER_SIZE];
            while (fgets(line, sizeof(line), proc_file))
            {
                if (strncmp(line, "VmRSS:", 6) == 0)
                {
                    printf("Memoria utilizada: %s", line);
                    break;
                }
            }
            fclose(proc_file);
        }
    }
    else
    {
        // El proceso no existe aunque pensábamos que sí
        monitoring_active = 0;
        monitor_pid = -1;
        printf("Estado del monitor: ERROR - Proceso no encontrado\n");
    }
}

cJSON* load_json_config(const char* filename)
{
    char filepath[LINE_BUFFER_SIZE];
    snprintf(filepath, sizeof(filepath), "../lib/monitor/%s", filename); // Usar ruta absoluta

    printf("Intentando abrir el archivo: %s\n", filepath); // Línea de depuración

    FILE* file = fopen(filepath, "r");
    if (!file)
    {
        perror("Error al abrir el archivo de configuración");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);

    if (length < 0)
    {
        perror("Error al determinar el tamaño del archivo");
        fclose(file);
        return NULL;
    }

    char* data = malloc((size_t)length + 1);
    if (!data)
    {
        perror("Error al asignar memoria");
        fclose(file);
        return NULL;
    }

    fread(data, 1, (size_t)length, file);
    data[length] = '\0';
    fclose(file);

    cJSON* json = cJSON_Parse(data);
    free(data);

    if (!json)
    {
        fprintf(stderr, "Error al parsear JSON: %s\n", cJSON_GetErrorPtr());
    }

    return json;
}

int save_json_config(const char* filename, cJSON* json)
{
    char filepath[PROC_PATH_SIZE];
    snprintf(filepath, sizeof(filepath), "../lib/monitor/%s", filename); // Usar ruta absoluta

    printf("Intentando abrir el archivo para escribir: %s\n", filepath); // Línea de depuración

    FILE* file = fopen(filepath, "w");
    if (!file)
    {
        perror("Error al abrir el archivo para escribir");
        return -1;
    }

    char* data = cJSON_Print(json);
    printf("Contenido JSON a escribir: %s\n", data); // Mensaje de depuración

    fprintf(file, "%s", data);
    free(data);

    if (fclose(file) != 0)
    {
        perror("Error al cerrar el archivo");
        return -1;
    }

    return 0;
}

void set_config(const char* key, const char* value)
{
    cJSON* config = load_json_config("config.json");
    if (!config)
        return;

    cJSON* item = cJSON_GetObjectItem(config, key);
    if (item)
    {
        if (cJSON_IsNumber(item))
        {
            cJSON_SetNumberValue(item, atoi(value));
        }
        else
        {
            cJSON_SetValuestring(item, value);
        }
    }
    else
    {
        cJSON_AddStringToObject(config, key, value);
    }

    if (save_json_config("config.json", config) == 0)
    {
        printf("Configuración actualizada: %s = %s\n", key, value);
    }
    else
    {
        fprintf(stderr, "Error al guardar la configuración.\n");
    }

    cJSON_Delete(config);
}

void get_config(const char* key)
{
    cJSON* config = load_json_config("config.json");
    if (!config)
    {
        fprintf(stderr, "Error al cargar la configuración\n");
        return;
    }

    cJSON* item = cJSON_GetObjectItem(config, key);
    if (!item)
    {
        fprintf(stderr, "Configuración '%s' no encontrada.\n", key);
    }
    else
    {
        if (cJSON_IsNumber(item))
        {
            printf("Valor de %s: %d\n", key, item->valueint);
        }
        else if (cJSON_IsBool(item))
        {
            printf("Valor de %s: %s\n", key, cJSON_IsTrue(item) ? "true" : "false");
        }
        else if (cJSON_IsString(item))
        {
            printf("Valor de %s: %s\n", key, item->valuestring);
        }
        else
        {
            printf("Tipo de dato no soportado para la clave '%s'.\n", key);
        }
    }

    cJSON_Delete(config);
}
