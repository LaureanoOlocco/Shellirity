#ifndef PROGRAM_H
#define PROGRAM_H

#include <signal.h>

#define BACKGROUNDTASK 4 /**<  Número máximo de tareas en segundo plano permitidas. */
#define INITIAL_PARAM_SIZE 2 /**<  Tamaño inicial del arreglo de parámetros. */
#define STDIN_FD 0 /**<  Descriptor de archivo para entrada estándar. */
#define STDOUT_FD 1 /**<  Descriptor de archivo para salida estándar. */
#define WAIT_ANY_CHILD -1 /**<  Espera por cualquier hijo. */
#define WAIT_NO_OPTIONS 0 /**<  Opciones de espera. */

/**
 * @brief Decodifica un comando en una lista de argumentos.
 *
 * Esta función recibe un comando en formato de cadena y lo separa en una lista de argumentos
 * que puede ser utilizada por funciones como `execvp`.
 *
 * @param program Cadena con el comando y los argumentos separados por espacios.
 * @return Lista de argumentos terminada en NULL para su uso con `execvp`.
 */
char** decod(char* program);

/**
 * @brief Manejador de la señal SIGCHLD.
 *
 * Esta función es invocada cuando un proceso hijo termina su ejecución.
 * Revisa los procesos en segundo plano y actualiza las banderas correspondientes.
 *
 * @param sig Señal recibida (no utilizada en la función).
 */
void chldHandler(int sig);

/**
 * @brief Invoca un programa externo, con opción de ejecutarlo en segundo plano.
 *
 * Esta función crea un nuevo proceso para ejecutar el programa especificado.
 * Si se especifica que se ejecute en segundo plano, no espera a que el programa termine.
 *
 * @param program Comando del programa a ejecutar.
 * @param back 0 para ejecutar en primer plano, 1 para ejecutar en segundo plano.
 */
void programInvocation(char* program, int back);

/**
 * @brief Executes a series of piped commands.
 *
 * This function takes an array of command strings and the number of commands,
 * and executes them in a sequence where the output of each command is piped
 * as input to the next command.
 *
 * @param commands An array of strings, each representing a command to be executed.
 * @param numCommands The number of commands in the commands array.
 */
void executePipedCommands(char* commands[], int numCommands);
#endif // PROGRAM_H
