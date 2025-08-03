/**
 * @file cd.h
 * @brief Declaración de funciones para el comando cd (change directory)
 */

#ifndef CD_H
#define CD_H

#define INITIAL_BUFFER_SIZE 1024

/**
 * @brief Obtiene el directorio de trabajo actual.
 *
 * Esta función asigna memoria dinámicamente para almacenar la ruta del
 * directorio actual. La memoria debe ser liberada por el llamador cuando
 * ya no se necesite.
 *
 * @return Un puntero a una cadena que contiene la ruta del directorio actual,
 *         o NULL si ocurre un error. La memoria es asignada dinámicamente.
 */
char* get_current_dir();

/**
 * @brief Cambia el directorio de trabajo actual.
 *
 * Esta función implementa la funcionalidad del comando 'cd'. Puede cambiar
 * al directorio home, al directorio anterior, o a un directorio específico.
 *
 * @param directory Puntero a una cadena que contiene el directorio destino.
 *                  Si es NULL o una cadena vacía, cambia al directorio home.
 *                  Si es "-", cambia al directorio anterior (OLDPWD).
 *
 * @note La función actualiza las variables de entorno PWD y OLDPWD.
 * @note Si el cambio de directorio falla, se imprime un mensaje de error.
 */
void cd(char* directory);

#endif /* CD_H */
