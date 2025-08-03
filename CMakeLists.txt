# Versión mínima de CMake
cmake_minimum_required(VERSION 3.10)
cmake_policy(SET CMP0048 NEW)
project(LauresShell 
    VERSION 1.0
    DESCRIPTION "A super shell"
    LANGUAGES C
)

include(CTest)

# Estándar de C
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_FLAGS_DEBUG "-g3 -Wconversion -Werror -Wextra")
set(CMAKE_C_STANDARD_REQUIRED True)

# Flags de compilación
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Werror -pedantic -Wextra -Wconversion")

# Definir directorios de fuentes
set(SRC_DIR ${CMAKE_SOURCE_DIR}/src)
set(LIB_DIR ${CMAKE_SOURCE_DIR}/lib)

# Encontrar paquetes
find_package(cJSON REQUIRED)
find_package(unity REQUIRED)



# Ejecutar el Makefile del submódulo
execute_process(
    COMMAND make
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/lib/monitor
)


# Incluir los directorios donde se encuentran los headers

include_directories(${LIB_DIR}/commandline)
include_directories(${LIB_DIR}/commands)
include_directories(${LIB_DIR}/cd)
include_directories(${LIB_DIR}/clear)
include_directories(${LIB_DIR}/echo)
include_directories(${LIB_DIR}/exit)
include_directories(${LIB_DIR}/scan_config)
#include_directories(${LIB_DIR}/monitor_commands)
include_directories(${LIB_DIR}/monitor/src)
include_directories(${LIB_DIR}/program)
include_directories(include)
#include_directories(${LIB_DIR}/pipe)
include_directories(${cJSON_INCLUDE_DIRS})
include_directories(${UNITY_INCLUDE_DIRS})


# Agregar archivos de fuentes en subdirectorios dentro de lib
set(SOURCES
    ${SRC_DIR}/main.c
    ${LIB_DIR}/commandline/commandline.c
    ${LIB_DIR}/commands/commands.c
    ${LIB_DIR}/cd/cd.c
    ${LIB_DIR}/clear/clear.c
    ${LIB_DIR}/echo/echo.c
    ${LIB_DIR}/exit/exit.c
    ${LIB_DIR}/scan_config/scan.c
    ${LIB_DIR}/program/program.c
    #${LIB_DIR}/monitor_commands/monitor_commands.c
    ${SRC_DIR}/monitor_commands.c 
    #${LIB_DIR}/pipe/pipe.c
)



# Generar el ejecutable
add_executable(${PROJECT_NAME} ${SOURCES})

# Vincular las bibliotecas al ejecutable después de su creación
target_link_libraries(${PROJECT_NAME} PRIVATE cjson::cjson unity::unity)

# Definir una regla de limpieza
set_directory_properties(PROPERTIES ADDITIONAL_MAKE_CLEAN_FILES "_myshell_")

if(RUN_TESTS EQUAL 1 OR RUN_COVERAGE EQUAL 1)
       add_subdirectory(tests)
endif()
