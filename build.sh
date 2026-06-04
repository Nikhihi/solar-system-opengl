#!/bin/bash
# 太阳系模拟 - 构建脚本

set -e

CXX="g++"
CXXFLAGS="-std=c++17 -Wall"
INCLUDES="-Isrc -Iextern/glad/include -Iextern/stb"
INCLUDES="$INCLUDES -Ibuild/_deps/glfw-src/include -Ibuild/_deps/glm-src"
DEFS="-D_GLFW_WIN32"
LDFLAGS="-lopengl32 -lgdi32 -luser32 -lkernel32 -lwinmm"

OUTPUT="solar_system.exe"

# 清理旧的 .o 文件
rm -f build-obj/*.o

echo "=== 编译 GLFW C 源文件 ==="
GLFW_DIR="build/_deps/glfw-src/src"
for src in context init input monitor platform vulkan window \
           egl_context osmesa_context \
           null_init null_monitor null_window null_joystick \
           win32_init win32_joystick win32_module win32_monitor win32_thread win32_time win32_window \
           wgl_context; do
    f="$GLFW_DIR/$src.c"
    if [ -f "$f" ]; then
        gcc -std=c11 -c $DEFS $INCLUDES "$f" -o "build-obj/glfw_$src.o"
    fi
done

echo "=== 编译 GLAD ==="
gcc -std=c11 -c $INCLUDES extern/glad/glad.c -o build-obj/glad.o

echo "=== 编译项目源文件 ==="
for src in Shader Camera Texture Mesh CelestialBody SolarSystem; do
    $CXX $CXXFLAGS $INCLUDES -c "src/$src.cpp" -o "build-obj/$src.o"
done

echo "=== 编译 main.cpp ==="
$CXX $CXXFLAGS $INCLUDES -c src/main.cpp -o build-obj/main.o

echo "=== 链接 ==="
$CXX build-obj/*.o -o $OUTPUT $LDFLAGS

echo "=== 构建完成: $OUTPUT ==="
