#cmake_minimum_required(VERSION 3.8)

# Nombre de tu proyecto
project("Vulkanon" VERSION 1.0.0)

# ✅ PRIMERO crear el ejecutable
add_executable(Vulkanon Vulkanon.cpp Vulkanon.h)

# Estándar de C++
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Linkear con la librería Sumanoid
target_link_libraries(Vulkanon PRIVATE Sumanoid)

# Configurar rutas de GLFW
set(GLFW_ROOT "C:/dev/libs/glfw-3.4")
#set(GLFW_INCLUDE_DIR "${GLFW_ROOT}/include")
set(GLFW_LIBRARY "${GLFW_ROOT}/lib/Release/glfw3.lib")

# Verificar que GLFW existe
if(NOT EXISTS ${GLFW_ROOT})
    message(FATAL_ERROR "GLFW no encontrado en: ${GLFW_ROOT}")
endif()

if(NOT EXISTS ${GLFW_INCLUDE_DIR})
    message(FATAL_ERROR "GLFW include no encontrado en: ${GLFW_INCLUDE_DIR}")
endif()

if(NOT EXISTS ${GLFW_LIBRARY})
    message(FATAL_ERROR "GLFW library no encontrado en: ${GLFW_LIBRARY}")
endif()



# ✅ LUEGO configurar include directories
# target_include_directories(Vulkanon PRIVATE "${GLFW_INCLUDE_DIR}")
# También podrías usar esto para mayor robustez:
target_include_directories(Vulkanon PRIVATE 
    "${GLM_INCLUDE_DIR}"
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/Sumanoid>
    $<INSTALL_INTERFACE:include>
    "${GLFW_INCLUDE_DIR}"
)

# Configurar para enlace estático (sin .dll)
target_compile_definitions(Vulkanon PRIVATE GLFW_STATIC)
#target_link_libraries(Aplicacion PRIVATE MyLib)
# Linkear GLFW estático y librerías del sistema
target_link_libraries(Vulkanon PRIVATE 
    "${GLFW_LIBRARY}"
    opengl32.lib
    gdi32.lib
    user32.lib
    kernel32.lib
    shell32.lib
)

# Configuraciones del compilador para MSVC
if(MSVC)
    target_compile_options(Vulkanon PRIVATE 
        /W4        # Nivel de advertencias alto
        /WX        # Tratar advertencias como errores
        /EHsc      # Manejo de excepciones
        /MP        # Compilación paralela
    )
    
    # Optimizaciones de depuración
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
else()
    target_compile_options(Vulkanon PRIVATE 
        -Wall
        -Wextra
        -Werror
        -pedantic
    )
endif()

# Instalación (opcional)
install(TARGETS Vulkanon
    RUNTIME DESTINATION bin
    CONFIGURATIONS Release RelWithDebInfo
)

# Mensaje de confirmación
message(STATUS "✅ GLFW configurado desde: ${GLFW_ROOT}")
message(STATUS "✅ Includes en: ${GLFW_INCLUDE_DIR}")
message(STATUS "✅ Librería: ${GLFW_LIBRARY}")