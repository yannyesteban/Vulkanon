# CMakeList.txt: archivo del proyecto de CMake de nivel superior, establezca la configuración global
# e incluya los subproyectos aquí.
#
cmake_minimum_required (VERSION 3.20)

# Habilite Recarga activa para los compiladores de MSVC si se admiten.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project("Vulkanon" VERSION 1.0.0 DESCRIPTION "Mi proyecto Vulkanon" LANGUAGES CXX)

# Establecer estándar de C++ (recomendado)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Configurar ruta de GLM (asumiendo que está en la raíz del proyecto)

set(GLM_ROOT "C:/dev/libs/glm")
set(GLM_INCLUDE_DIR "${GLM_ROOT}")
# Verificar que GLM existe
if(NOT EXISTS ${GLM_ROOT})
    message(WARNING "GLM no encontrado en: ${GLM_ROOT}")
else()
    message(STATUS "✅ GLM encontrado en: ${GLM_ROOT}")
endif()


# Incluya los subproyectos.
add_subdirectory("Sumanoid")
add_subdirectory ("Vulkanon")
