#ifndef MONITOR_COMMANDS_H
#define MONITOR_COMMANDS_H

#include <cjson/cJSON.h>

/**
 * @brief Identificador del proceso (PID) del monitor
 *
 * MONITOR_PID se utiliza para indicar que no hay un proceso de monitoreo
 * en ejecución cuando su valor es -1.
 */
#define MONITOR_PID -1

/**
 * @brief Estado inactivo del monitoreo
 *
 * MONITORING_INACTIVE se utiliza para indicar que el monitoreo está
 * actualmente inactivo.
 */
#define MONITORING_INACTIVE 0

/**
 * @brief Estado activo del monitoreo
 *
 * MONITORING_ACTIVE se utiliza para indicar que el monitoreo está
 * actualmente activo y ejecutándose.
 */
#define MONITORING_ACTIVE 1

/**
 * @brief Tamaño del buffer para la ruta del proceso
 */
#define PROC_PATH_SIZE 50

/**
 * @brief Tamaño del buffer para la línea de lectura
 */
#define LINE_BUFFER_SIZE 256

/**
 * Inicia el monitor del sistema
 *
 * @brief   Inicializa y configura el monitor del sistema para comenzar
 *          a recibir comandos del usuario.
 *
 * @note    Esta función debe ser llamada una sola vez al inicio del programa
 *
 * @return  void
 */
void start_monitor(void);

/**
 * Detiene el monitor del sistema
 *
 * @brief   Finaliza la ejecución del monitor del sistema y libera
 *          los recursos utilizados.
 *
 * @note    Esta función debe ser llamada cuando se desee terminar
 *          la ejecución del monitor
 *
 * @return  void
 */
void stop_monitor(void);

/**
 * Muestra el estado del monitor
 *
 * @brief   Presenta información sobre el estado actual del monitor,
 *          incluyendo estadísticas y configuración actual.
 *
 * @note    Puede ser llamada en cualquier momento durante la
 *          ejecución del monitor
 *
 * @return  void
 */
void status_monitor(void);

/**
 * @file monitor_commands.h
 * @brief Header file for JSON configuration management functions.
 *
 * This file contains the declarations of functions used to load, save,
 * set, and get configuration settings in JSON format.
 */

/**
 * @brief Loads a JSON configuration from a file.
 *
 * @param filename The path to the JSON configuration file.
 * @return A cJSON object representing the loaded configuration.
 */
cJSON* load_json_config(const char* filename);

/**
 * @brief Saves a JSON configuration to a file.
 *
 * @param filename The path to the JSON configuration file.
 * @param json The cJSON object representing the configuration to be saved.
 * @return An integer indicating success (0) or failure (non-zero).
 */
int save_json_config(const char* filename, cJSON* json);

/**
 * @brief Sets a configuration value for a given key.
 *
 * @param key The configuration key.
 * @param value The configuration value to be set.
 */
void set_config(const char* key, const char* value);

/**
 * @brief Retrieves a configuration value for a given key.
 *
 * @param key The configuration key.
 */
void get_config(const char* key);

#endif /* MONITOR_COMMANDS_H */
