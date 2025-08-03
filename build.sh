#!/bin/bash

# Salir inmediatamente si ocurre un error
set -e

# Ejecutar conan para instalar dependencias y generar los archivos necesarios en el directorio build
conan install . --output-folder=build --build=missing --settings=build_type=Debug

# Cambiar al directorio build y verificar que fue exitoso
cd build || { echo "Error: No se pudo cambiar al directorio 'build'."; exit 1; }

# Ejecutar cmake con la opción de cobertura activada y usando el archivo de toolchain de Conan
cmake .. -DCMAKE_TOOLCHAIN_FILE=./build/Debug/generators/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Debug

# Compilar el proyecto
make
