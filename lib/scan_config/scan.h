#ifndef SCAN_H
#define SCAN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

/**
 * @brief Verifica si un archivo es un archivo de configuración.
 *
 * Esta función toma el nombre de un archivo y determina si es un archivo
 * de configuración basado en ciertos criterios (por ejemplo, extensión del archivo).
 *
 * @param filename El nombre del archivo a verificar.
 * @return int Retorna 1 si el archivo es un archivo de configuración, 0 en caso contrario.
 */
int is_config_file(const char *filename);

/**
 * @brief Lee el contenido de un archivo de configuración.
 *
 * Esta función abre un archivo de configuración especificado por su ruta
 * y procesa su contenido. La forma en que se procesa el contenido depende
 * de la implementación específica.
 *
 * @param file_path La ruta completa al archivo de configuración.
 */
void read_config_file(const char *file_path);

/**
 * @brief Obtiene el directorio de trabajo actual.
 *
 * Esta función devuelve una cadena que representa el directorio de trabajo
 * actual del proceso. La cadena devuelta debe ser liberada por el llamador
 * para evitar fugas de memoria.
 *
 * @return char* Una cadena que contiene el directorio de trabajo actual.
 */
char* get_cwd();

/**
 * @brief Escanea el sistema de archivos en busca de archivos de configuración.
 *
 * Esta función realiza un escaneo del sistema de archivos, buscando archivos
 * que cumplan con ciertos criterios para ser considerados archivos de configuración.
 * La implementación específica determinará cómo se realiza el escaneo y qué
 * acciones se toman sobre los archivos encontrados.
 */
void scan();

#endif
