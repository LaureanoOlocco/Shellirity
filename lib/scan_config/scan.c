#include "scan.h"

// Función para verificar si un archivo tiene extensión .config o .json
int is_config_file(const char *filename) {
    const char *ext = strrchr(filename, '.');
    if (ext != NULL) {
        if (strcmp(ext, ".config") == 0 || strcmp(ext, ".json") == 0) {
            return 1;  // Es un archivo de configuración
        }
    }
    return 0;  // No es un archivo de configuración
}

// Función para leer el contenido de un archivo
void read_config_file(const char *file_path) {
    FILE *file = fopen(file_path, "r");
    if (file == NULL) {
        perror("No se pudo abrir el archivo");
        return;
    }
    char line[BUFFER_SIZE];
    printf("\033[1;31mArchivo de configuracion encontrado: %s\ncontenido de %s:\033[38;5;87m\n", file_path, file_path);
    while (fgets(line, sizeof(line), file) != NULL) {
        printf("%s", line);
    }
    printf("\n");
    fclose(file);
}

// Función para obtener el directorio actual
char* get_cwd() {
    char *cwd = (char *)malloc(BUFFER_SIZE);
    if (cwd == NULL) {
        perror("No se pudo asignar memoria para el directorio actual");
        return NULL;
    }
    if (getcwd(cwd, BUFFER_SIZE) == NULL) {
        perror("No se pudo obtener el directorio actual");
        free(cwd);
        return NULL;
    }
    return cwd;
}

// Función recursiva para explorar el directorio actual
void explore_recursive_config() {
    char *cwd = get_cwd();  // Usar la función get_cwd
    if (cwd == NULL) {
        return;  // Salir si no se pudo obtener el directorio actual
    }
    struct dirent *entry;
    struct stat statbuf;
    DIR *dp = opendir(cwd);

    if (dp == NULL) {
        perror("No se pudo abrir el directorio");
        free(cwd);
        return;
    }

    // Recorrer los elementos del directorio
    while ((entry = readdir(dp)) != NULL) {
        char path[BUFFER_SIZE];
        snprintf(path, sizeof(path), "%s/%s", cwd, entry->d_name);

        // Obtener información sobre el archivo
        if (stat(path, &statbuf) == -1) {
            perror("No se pudo obtener información sobre el archivo");
            continue;
        }

        // Si es un directorio, hacer llamada recursiva
        if (S_ISDIR(statbuf.st_mode)) {
            // Ignorar los directorios "." y ".."
            if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
                chdir(path);  // Cambiar al nuevo directorio
                explore_recursive_config();  // Llamada recursiva
                chdir(cwd);  // Regresar al directorio original
            }
        } else if (S_ISREG(statbuf.st_mode) && is_config_file(entry->d_name)) {
            // Si es un archivo .config o .json, leerlo
            read_config_file(path);
        }
    }

    closedir(dp);
    free(cwd);  // Liberar la memoria asignada para cwd
}

// Función que actúa como comando de shell
void scan() {
    explore_recursive_config();
}

