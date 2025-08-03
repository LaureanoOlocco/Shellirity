/**
 * @file commandline.h
 * @brief Declaraciones para la interfaz de línea de comandos de Laures Shell
 */

#ifndef COMMANDLINE_H
#define COMMANDLINE_H

#define MAX_USERNAME_LENGTH 32 /**< Longitud máxima para el nombre de usuario */
#define MAX_HOSTNAME_LENGTH 64 /**< Longitud máxima para el nombre del host */
#define MAX_PATH_LENGTH 1024   /**< Longitud máxima para rutas de directorio */
#define HOME_PREFIX "/home/"   /**< Prefijo para el directorio home */

#define ANSI_COLOR_RED "\x1b[31m"   /**< Color rojo para texto */
#define ANSI_COLOR_GREEN "\x1b[32m" /**< Color verde para texto */
#define ANSI_COLOR_BLUE "\x1b[34m"  /**< Color azul para texto */
#define ANSI_COLOR_RESET "\x1b[0m"  /**< Resetea el color al predeterminado */
#define ANSI_COLOR_WHITE "\x1b[37m" /**< Color blanco para texto */

/**
 * @brief Inicializa la shell.
 *
 * Muestra un mensaje de bienvenida y configura las variables globales.
 */
void init(void);

/**
 * @brief Muestra el prompt de la shell.
 *
 * Muestra el prompt personalizado con el nombre de usuario, hostname y directorio actual.
 */
void prompt(void);

#endif /* COMMANDLINE_H */
