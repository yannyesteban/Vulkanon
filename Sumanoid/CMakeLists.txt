#cmake_minimum_required(VERSION 3.20)

project("Sumanoid" VERSION 1.0.0 LANGUAGES CXX)

# Crear librería estática
add_library(Sumanoid STATIC sumanoid.cpp sumanoid.h)

# Hacer que los archivos .h aparezcan en el IDE
target_include_directories(Sumanoid PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Opción 1: A nivel de target (el valor es el mismo para todas las configuraciones)
set_target_properties(Sumanoid PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
)

# Configuraciones del compilador para MSVC
if(MSVC)
    target_compile_options(Sumanoid PRIVATE 
        /W4
        /WX
        /EHsc
        /MP
    )
else()
    target_compile_options(Sumanoid PRIVATE 
        -Wall
        -Wextra
        -Werror
    )
endif()

# Instalación (opcional)
install(TARGETS Sumanoid
    ARCHIVE DESTINATION lib
    CONFIGURATIONS Release RelWithDebInfo
)