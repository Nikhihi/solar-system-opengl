cmake_minimum_required(VERSION 3.16)
project(SolarSystem VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---- Dependencies ----

# GLFW3
find_package(glfw3 QUIET)
if(NOT glfw3_FOUND)
    include(FetchContent)
    FetchContent_Declare(glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4
    )
    FetchContent_MakeAvailable(glfw)
endif()

# GLM (header-only math library)
find_package(glm QUIET)
if(NOT glm_FOUND)
    include(FetchContent)
    FetchContent_Declare(glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG 1.0.1
    )
    FetchContent_MakeAvailable(glm)
endif()

# ---- Executable ----

add_executable(solar_system
    src/main.cpp
    src/Shader.cpp
    src/Camera.cpp
    src/Texture.cpp
    src/Mesh.cpp
    src/CelestialBody.cpp
    src/SolarSystem.cpp
    extern/glad/glad.c
)

target_include_directories(solar_system PRIVATE
    src/
    extern/glad/include/
    extern/stb/
)

if(glfw3_FOUND)
    target_link_libraries(solar_system PRIVATE glfw)
else()
    target_link_libraries(solar_system PRIVATE glfw)
endif()

if(glm_FOUND)
    target_link_libraries(solar_system PRIVATE glm::glm)
else()
    target_link_libraries(solar_system PRIVATE glm)
endif()

# Copy shaders to build directory
file(COPY shaders/ DESTINATION ${CMAKE_BINARY_DIR}/shaders/)

# Copy textures to build directory
file(COPY Starts/ DESTINATION ${CMAKE_BINARY_DIR}/Starts/)
