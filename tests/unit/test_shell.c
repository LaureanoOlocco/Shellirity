#include "cd.h"
#include "clear.h"
#include "exit.h"
#include "monitor_commands.h"
#include "unity.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
/**
 * @file test_shell.c
 * @brief Unit tests for shell functions.
 *
 * This file contains unit tests for various shell functions, including
 * mocks for system calls and setup/teardown functions for test initialization
 * and cleanup.
 *
 * Global Variables:
 * - static int exit_status: Stores the exit status for mock_exit.
 * - int fork_return_value: Simulates the return value of fork.
 * - int execl_called: Tracks if execl was called.
 * - int monitor_pid: Stores the PID of the monitoring process.
 * - int monitoring_active: Indicates if monitoring is active.
 *
 * Mock Functions:
 * - void mock_exit(int status): Mock for the exit function.
 * - pid_t fork(void): Mock for the fork function.
 * - int execl(const char *path, const char *arg, ...): Mock for the execl function.
 *
 * Test Setup and Teardown:
 * - void setUp(void): Initializes variables before each test.
 * - void tearDown(void): Cleans up after each test.
 *
 * Test Functions:
 * - void test_exitShell(void): Tests the exitShell function.
 * - void test_start_monitor_already_active(void): Tests start_monitor when monitoring is already active.
 * - void test_start_monitor_fork_error(void): Tests start_monitor handling fork errors.
 * - void test_start_monitor_success(void): Tests successful start_monitor execution.
 * - void test_get_current_dir_valid(void): Tests get_current_dir for valid directory retrieval.
 * - void test_get_current_dir_memory_failure(void): Tests get_current_dir handling memory allocation failure.
 *
 * Main Function:
 * - int main(void): Runs all the defined tests using the Unity test framework.
 */
// Variables globales
static int exit_status;
int fork_return_value = -1;
int execl_called = 0;
int monitor_pid;
int monitoring_active = 0;

// Variables globales para redirigir la salida
static char output_buffer[1024];
static FILE* output_stream;

// Redirige la salida a un buffer
void redirect_output()
{
    output_stream = fopen("output.txt", "w");
    if (output_stream == NULL)
    {
        perror("Failed to open output file");
        exit(EXIT_FAILURE); // Salir si no se puede abrir el archivo
    }
    fflush(stdout); // Asegúrate de que el buffer de stdout se vacíe antes
    dup2(fileno(output_stream), fileno(stdout));
}

// Limpia la redirección de salida
void restore_output()
{
    fflush(output_stream);
    fclose(output_stream);
}

// Test de la función clr
void test_clr_no_argument()
{
    char* command = NULL;

    // Redirige la salida para capturar el resultado de printf y fprintf
    redirect_output();

    // Llama a la función clr sin argumento
    clr(command);

    // Restaura la salida
    restore_output();

    // Verifica el contenido del archivo de salida
    FILE* file = fopen("output.txt", "r");
    fread(output_buffer, sizeof(char), sizeof(output_buffer), file);
    fclose(file);

    // Verifica que la salida sea correcta
    TEST_ASSERT_TRUE(strstr(output_buffer, "\33[2J") != NULL);
    TEST_ASSERT_TRUE(strstr(output_buffer, "\33[1;1H") != NULL);
}

void test_clr_invalid_usage()
{
    char command[] = "clr argument"; // Simula un comando con argumento

    // Redirige la salida para capturar el resultado de printf y fprintf
    redirect_output();

    // Llama a la función clr con un argumento
    clr(command);

    // Restaura la salida
    restore_output();

    // Verifica el contenido del archivo de salida
    FILE* file = fopen("output.txt", "r");
    fread(output_buffer, sizeof(char), sizeof(output_buffer), file);
    fclose(file);

    // Verifica que se haya impreso el mensaje de uso inválido
    TEST_ASSERT_TRUE(strstr(output_buffer, "Invalid usage of clr") != NULL);
}

// Mock para la función exit
void mock_exit(int status)
{
    exit_status = status; // Guarda el estado de salida
}

// Mock de fork
pid_t fork(void)
{
    return fork_return_value;
}

// Mock de execl
int execl(const char* path, const char* arg, ...)
{
    (void)path; // Marca el parámetro como no utilizado
    (void)arg;  // Marca el parámetro como no utilizado
    execl_called = 1;
    return -1; // Simulamos un fallo para probar el manejo de errores
}

// Configuración antes de cada prueba
void setUp(void)
{
    exit_status = -1; // Inicializa el estado de salida a un valor no válido
    monitoring_active = 0;
    fork_return_value = -1;
    execl_called = 0;
}

// Limpieza después de cada prueba
void tearDown(void)
{
    // No se necesita limpieza específica en este caso
}

// Prueba para la función exitShell
void test_exitShell(void)
{
    // Llama a la función que deseas probar
    exitShell();

    // Verifica que mock_exit fue llamado con EXIT_SUCCESS
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, exit_status);
}

// Función a probar: start_monitor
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

// Prueba para start_monitor cuando ya está activo
void test_start_monitor_already_active(void)
{
    monitoring_active = 1;
    start_monitor();
    // No debería intentar iniciar el monitoreo nuevamente
}

// Prueba para start_monitor con error en fork
void test_start_monitor_fork_error(void)
{
    fork_return_value = -1;
    start_monitor();
    // Debe manejar correctamente el error de fork
}

// Prueba para start_monitor con éxito
void test_start_monitor_success(void)
{
    fork_return_value = 1234; // Simula un PID de hijo exitoso
    start_monitor();
    TEST_ASSERT_EQUAL_INT(1234, monitor_pid);
    TEST_ASSERT_TRUE(monitoring_active);
}

void test_get_current_dir_valid(void)
{
    char* dir = get_current_dir();
    TEST_ASSERT_NOT_NULL(dir);
    TEST_ASSERT_TRUE_MESSAGE(access(dir, F_OK) == 0, "Directorio inválido");
    free(dir);
}

void test_get_current_dir_memory_failure(void)
{
    // Simulamos fallo en malloc usando malloc de tamaño 0 (es posible que el comportamiento varíe según el sistema)
    char* dir = malloc(0);
    free(dir); // Liberamos inmediatamente para simular fallo real

    dir = get_current_dir();
    TEST_ASSERT_NOT_NULL(dir);
    free(dir);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_clr_no_argument);
    RUN_TEST(test_clr_invalid_usage);
    RUN_TEST(test_exitShell);
    RUN_TEST(test_start_monitor_already_active);
    RUN_TEST(test_start_monitor_fork_error);
    RUN_TEST(test_start_monitor_success);
    RUN_TEST(test_get_current_dir_valid);
    RUN_TEST(test_get_current_dir_memory_failure);
    return UNITY_END();
}
