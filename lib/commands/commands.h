#ifndef COMMANDS_H
#define COMMANDS_H

/**
 * @brief Tamaño máximo del comando
 */
#define MAX_COMMAND_LENGTH 1024

/**
 * @brief Número máximo de comandos en una tubería
 */
#define MAX_PIPE_COMMANDS 10

/**
 * @brief Desplazamiento para omitir "echo "
 */
#define ECHO_OFFSET 5

/**
 * @brief Obtiene un comando del usuario desde la entrada estándar
 *
 * Esta función:
 * - Muestra el prompt de la shell
 * - Reserva memoria para almacenar el comando
 * - Lee la entrada del usuario hasta encontrar un salto de línea
 * - Maneja errores de memoria y EOF
 *
 * @return Puntero al string que contiene el comando ingresado
 * @note El llamador es responsable de liberar la memoria del comando retornado
 */
char* getCommand(void);

/**
 * @brief Procesa y ejecuta comandos ingresados en la shell
 *
 * Esta función analiza el comando ingresado y:
 * - Detecta si debe ejecutarse en background (con &)
 * - Elimina caracteres de nueva línea y &
 * - Separa el comando en tokens
 * - Ejecuta comandos internos (quit, cd, clr, echo)
 * - Deriva a otros programas si no es comando interno
 *
 * @param command String con el comando a procesar
 */
void commands(char* command);

/**
 * @brief Limpia la memoria utilizada por la shell
 */
void cleanup(void);

#endif /*COMMANDS_H*/
