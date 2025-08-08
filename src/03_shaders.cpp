#include "common.h"
#include <cmath>

const unsigned int SCREEN_WIDTH = 800;
const unsigned int SCREEN_HEIGHT = 600;

// 시간에 따라 색상이 변하는 vertex shader
const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

out vec3 vertexColor;

void main() {
    gl_Position = vec4(aPos, 1.0);
    vertexColor = aColor;
}
)";

// 시간에 따라 색상이 변하는 fragment shader
const char* fragmentShaderSource = R"(
#version 330 core
in vec3 vertexColor;
out vec4 FragColor;

uniform float uTime;

void main() {
    // 시간에 따라 색상 변조
    vec3 timeColor = vec3(
        sin(uTime) * 0.5 + 0.5,
        sin(uTime + 2.0) * 0.5 + 0.5,
        sin(uTime + 4.0) * 0.5 + 0.5
    );
    
    FragColor = vec4(vertexColor * timeColor, 1.0);
}
)";

int main() {
    // GLFW 초기화
    if (!glfwInit()) {
        std::cerr << "GLFW 초기화 실패" << std::endl;
        return -1;
    }

    glfwSetErrorCallback(OpenGLUtils::errorCallback);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "OpenGL Practice - Shaders and Colors", nullptr, nullptr);
    if (!window) {
        std::cerr << "윈도우 생성 실패" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "GLAD 초기화 실패" << std::endl;
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    glfwSetFramebufferSizeCallback(window, OpenGLUtils::framebufferSizeCallback);

    // 셰이더 프로그램 생성
    unsigned int shaderProgram = OpenGLUtils::createShaderProgram(vertexShaderSource, fragmentShaderSource);

    // 색상이 포함된 삼각형 정점 데이터 (위치 + 색상)
    float vertices[] = {
        // 위치              // 색상
        -0.5f, -0.5f, 0.0f,  1.0f, 0.0f, 0.0f,  // 왼쪽 아래 - 빨강
         0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,  // 오른쪽 아래 - 초록
         0.0f,  0.5f, 0.0f,  0.0f, 0.0f, 1.0f   // 위쪽 중앙 - 파랑
    };

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // 위치 속성 (location = 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // 색상 속성 (location = 1)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    std::cout << "색상 변화 삼각형 렌더링 준비 완료!" << std::endl;
    std::cout << "시간에 따라 색상이 변화하는 삼각형을 볼 수 있습니다." << std::endl;
    std::cout << "컨트롤:" << std::endl;
    std::cout << "ESC - 프로그램 종료" << std::endl;

    // 렌더링 루프
    while (!glfwWindowShouldClose(window)) {
        OpenGLUtils::processInput(window);

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // 셰이더 프로그램 사용
        glUseProgram(shaderProgram);

        // 시간 uniform 업데이트
        float timeValue = static_cast<float>(glfwGetTime());
        int timeLocation = glGetUniformLocation(shaderProgram, "uTime");
        glUniform1f(timeLocation, timeValue);

        // 삼각형 그리기
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // 리소스 정리
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);

    glfwDestroyWindow(window);
    glfwTerminate();

    std::cout << "프로그램이 정상적으로 종료되었습니다." << std::endl;
    return 0;
}
