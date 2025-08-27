#include <GLFW/glfw3.h>
#include <iostream>
#include <sumanoid.h>


#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


void testGLM() {
    std::cout << "=== TEST GLM ===" << std::endl;

    // Test de vectores
    glm::vec3 vector1(1.0f, 2.0f, 3.0f);
    glm::vec3 vector2(4.0f, 5.0f, 6.0f);

    glm::vec3 suma = vector1 + vector2;
    std::cout << "Vector suma: (" << suma.x << ", " << suma.y << ", " << suma.z << ")" << std::endl;

    // Test de matrices
    glm::mat4 matrizIdentidad = glm::mat4(1.0f);
    glm::mat4 matrizTransformada = glm::translate(matrizIdentidad, glm::vec3(1.0f, 2.0f, 3.0f));

    std::cout << "Matriz transformada:" << std::endl;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            std::cout << matrizTransformada[i][j] << " ";
        }
        std::cout << std::endl;
    }

    // Test de transformaciones
    glm::vec4 punto(1.0f, 0.0f, 0.0f, 1.0f);
    glm::vec4 puntoTransformado = matrizTransformada * punto;
    std::cout << "Punto transformado: (" << puntoTransformado.x << ", "
        << puntoTransformado.y << ", " << puntoTransformado.z << ")" << std::endl;
}

const char* vertexShaderSource = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"void main()\n"
"{\n"
"   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
"}\0";

const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"void main()\n"
"{\n"
"   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
"}\0";

int main() {
    // Inicializar GLFW
    if (!glfwInit()) {
        std::cerr << "Error al inicializar GLFW" << std::endl;
        return -1;
    }

    // Configurar para OpenGL 3.3 Core
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Crear ventana
    GLFWwindow* window = glfwCreateWindow(800, 600, "Vulkanon - OpenGL Moderno", NULL, NULL);
    if (!window) {
        std::cerr << "Error al crear la ventana" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    std::cout << "GLFW estático funcionando correctamente!" << std::endl;

    // Cargar funciones de OpenGL (necesitarías glad o similar)
    // Para este ejemplo simple, usaremos el modo legacy

    glClearColor(0.6f, 0.1f, 0.3f, 1.0f);

    // Loop principal
    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);

        // Para Core Profile necesitarías shaders, VAOs, VBOs...
        // Por ahora mostramos mensaje de que funciona
        // pero no renderizamos nada

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    int resultado = Sumanoid::sumar(5, 3);
    std::cout << "La suma es: " << resultado << std::endl;
    // Test de GLM
    testGLM();
    std::cout << "Ventana cerrada correctamente" << std::endl;
    return 0;
}