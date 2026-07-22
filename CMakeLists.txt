cmake_minimum_required(VERSION 3.25)

project(opengl
    VERSION 1.0
    LANGUAGES C CXX
)

# 1. Standard & Export Commands
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 2. Find/Download Dependencies
# OpenGL vem direto do Sistema Operacional
find_package(OpenGL REQUIRED)

include(FetchContent)

# Baixa o GLFW automaticamente, sem precisar ter ele instalado no PC
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.3.8
)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

# Baixa o GLM automaticamente
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.3
)
set(GLM_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLM_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLM_BUILD_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glm)

# 3. Automatic File Discovery (Pegar APENAS os arquivos da ENGINE)
file(GLOB_RECURSE ENGINE_SOURCES
    CONFIGURE_DEPENDS
    "src/ENGINE/*.cpp"
    "src/ENGINE/*.hpp"
    "src/ENGINE/*.h"
)

FetchContent_Declare(
  assimp
  GIT_REPOSITORY https://github.com/assimp/assimp.git
  GIT_TAG        master
)

set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ZLIB ON CACHE BOOL "Build zlib from source" FORCE)
set(ASSIMP_BUILD_MINIZIP ON CACHE BOOL "Build minizip from source" FORCE)

FetchContent_MakeAvailable(assimp)


# =======================================================
# 4. CRIAR A BIBLIOTECA ESTÁTICA
# =======================================================
add_library(opengl_engine STATIC
    ${ENGINE_SOURCES}
    lib/GLAD/glad.c
        src/APP/Color.cpp
        src/APP/Color.h
        src/APP/World.h
        src/APP/EventQueue.h
)

# PUBLIC: Torna os diretórios de include disponíveis para outros projetos
target_include_directories(opengl_engine PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/lib/GLAD>
)

target_compile_definitions(opengl_engine PUBLIC GLFW_INCLUDE_NONE)

# PUBLIC: Todos que usarem 'opengl_engine' também herdarão glfw, OpenGL e glm automaticamente!
target_link_libraries(opengl_engine PUBLIC
    glfw
    OpenGL::GL
    glm::glm
)
target_link_libraries(opengl_engine PUBLIC assimp)


if(NOT WIN32)
    find_package(Threads REQUIRED)
    target_link_libraries(opengl_engine PUBLIC Threads::Threads ${CMAKE_DL_LIBS})
endif()

# =======================================================
# 5. MANTER O EXECUTÁVEL DE TESTES (SANDBOX) FUNCIONANDO
# =======================================================
add_executable(${PROJECT_NAME}
    src/main.cpp
        src/APP/AppBuilder.cpp
        src/APP/AppBuilder.h
        src/APP/Commands.h
        src/APP/Color.cpp
        src/APP/Color.h
        src/APP/World.h
        src/APP/EventQueue.h
)

target_compile_definitions(opengl_engine PRIVATE
    RESOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/res/"
)

target_link_libraries(${PROJECT_NAME} PRIVATE opengl_engine)
