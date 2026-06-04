#include <glad/glad.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>

#include "Shader.h"
#include "Camera.h"
#include "SolarSystem.h"
#include "Mesh.h"
#include "Texture.h"

#include <iostream>
#include <memory>

// 窗口尺寸
static int g_windowWidth = 1280;
static int g_windowHeight = 720;

// 相机 (不依赖 OpenGL，可以全局静态初始化)
static Camera g_camera(glm::vec3(0.0f), 50.0f);

// 鼠标状态
static bool g_mousePressed = false;
static float g_lastMouseX = 0.0f;
static float g_lastMouseY = 0.0f;

// 太阳系 — 必须在 OpenGL 初始化后创建，使用指针延迟初始化
static std::unique_ptr<SolarSystem> g_solarSystem;

// 是否暂停
static bool g_paused = false;

// 天空盒
static std::unique_ptr<Mesh> g_skyboxMesh;
static std::unique_ptr<Texture> g_skyboxTexture;

// ---- GLFW 回调 ----

void framebuffer_size_callback(GLFWwindow*, int width, int height) {
    g_windowWidth = width;
    g_windowHeight = height;
    glViewport(0, 0, width, height);
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) {
            g_mousePressed = true;
            double xpos, ypos;
            glfwGetCursorPos(window, &xpos, &ypos);
            g_lastMouseX = static_cast<float>(xpos);
            g_lastMouseY = static_cast<float>(ypos);
        } else if (action == GLFW_RELEASE) {
            g_mousePressed = false;
        }
    }
}

void cursor_position_callback(GLFWwindow*, double xpos, double ypos) {
    if (!g_mousePressed) return;

    float dx = static_cast<float>(xpos) - g_lastMouseX;
    float dy = static_cast<float>(ypos) - g_lastMouseY;
    g_lastMouseX = static_cast<float>(xpos);
    g_lastMouseY = static_cast<float>(ypos);

    g_camera.processMouseMovement(dx, dy);
}

void scroll_callback(GLFWwindow*, double, double yoffset) {
    g_camera.processScroll(static_cast<float>(yoffset));
}

void key_callback(GLFWwindow* window, int key, int, int action, int) {
    if (!g_solarSystem) return;

    if (action == GLFW_PRESS || action == GLFW_REPEAT) {
        float currentScale = g_solarSystem->getTimeScale();
        switch (key) {
        case GLFW_KEY_EQUAL:
        case GLFW_KEY_KP_ADD:
            g_solarSystem->setTimeScale(currentScale * 2.0f);
            std::cout << "时间倍速: " << g_solarSystem->getTimeScale() << "x" << std::endl;
            break;
        case GLFW_KEY_MINUS:
        case GLFW_KEY_KP_SUBTRACT:
            g_solarSystem->setTimeScale(currentScale * 0.5f);
            std::cout << "时间倍速: " << g_solarSystem->getTimeScale() << "x" << std::endl;
            break;
        case GLFW_KEY_0:
            g_solarSystem->setTimeScale(1.0f);
            std::cout << "时间倍速: 1x" << std::endl;
            break;
        case GLFW_KEY_R:
            g_solarSystem.reset(new SolarSystem());
            std::cout << "太阳系已重置" << std::endl;
            break;
        case GLFW_KEY_O:
            g_solarSystem->showOrbits = !g_solarSystem->showOrbits;
            std::cout << (g_solarSystem->showOrbits ? "轨道: 显示" : "轨道: 隐藏") << std::endl;
            break;
        case GLFW_KEY_ESCAPE:
            glfwSetWindowShouldClose(window, true);
            break;
        default:
            break;
        }
    }
    if (action == GLFW_PRESS && key == GLFW_KEY_SPACE) {
        g_paused = !g_paused;
        std::cout << (g_paused ? "暂停" : "继续") << std::endl;
    }
}

// ---- 主函数 ----

int main() {
    // 1. 初始化 GLFW
    if (!glfwInit()) {
        std::cerr << "ERROR: GLFW 初始化失败" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(g_windowWidth, g_windowHeight,
                                          "太阳系行星运转模型", nullptr, nullptr);
    if (!window) {
        std::cerr << "ERROR: 窗口创建失败" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // 设置回调
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetCursorPosCallback(window, cursor_position_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetKeyCallback(window, key_callback);

    // 2. 加载 OpenGL
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "ERROR: GLAD 加载失败" << std::endl;
        return -1;
    }

    std::cout << "OpenGL 版本: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "渲染器: " << glGetString(GL_RENDERER) << std::endl;

    // 3. OpenGL 状态
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glClearColor(0.02f, 0.02f, 0.05f, 1.0f);

    // 4. 创建着色器
    Shader planetShader("shaders/planet.vert", "shaders/planet.frag");
    Shader ringShader("shaders/planet.vert", "shaders/ring.frag");
    Shader skyboxShader("shaders/skybox.vert", "shaders/skybox.frag");
    Shader orbitShader("shaders/orbit.vert", "shaders/orbit.frag");

    // 5. 初始化天空盒
    g_skyboxMesh = Mesh::createCube();
    g_skyboxTexture = std::make_unique<Texture>("Starts/textures/2k_stars_milky_way.jpg");

    // 6. 初始化太阳系（必须在 OpenGL 上下文就绪之后）
    g_solarSystem = std::make_unique<SolarSystem>();

    // 6. 主循环
    float lastFrameTime = static_cast<float>(glfwGetTime());

    while (!glfwWindowShouldClose(window)) {
        float currentTime = static_cast<float>(glfwGetTime());
        float deltaTime = currentTime - lastFrameTime;
        lastFrameTime = currentTime;

        glfwPollEvents();

        if (!g_paused && g_solarSystem) {
            g_solarSystem->update(deltaTime);
        }

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        float aspect = static_cast<float>(g_windowWidth) / static_cast<float>(g_windowHeight);
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 1000.0f);
        glm::mat4 view = g_camera.getViewMatrix();
        glm::vec3 viewPos = g_camera.getPosition();

        // ---- 渲染天空盒 ----
        glDepthFunc(GL_LEQUAL);
        skyboxShader.use();
        skyboxShader.setMat4("view", &view[0][0]);
        skyboxShader.setMat4("projection", &projection[0][0]);
        if (g_skyboxTexture) {
            g_skyboxTexture->bind(0);
            skyboxShader.setInt("skyboxTex", 0);
        }
        if (g_skyboxMesh) {
            g_skyboxMesh->draw();
        }
        glDepthFunc(GL_LESS);

        // ---- 渲染太阳系 ----
        if (g_solarSystem) {
            g_solarSystem->render(planetShader, ringShader, view, projection, viewPos);
            g_solarSystem->renderOrbits(orbitShader, view, projection);
        }

        glfwSwapBuffers(window);
    }

    // 7. 清理
    g_solarSystem.reset();
    g_skyboxMesh.reset();
    g_skyboxTexture.reset();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
