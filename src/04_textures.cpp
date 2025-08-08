#include "common.h"

const unsigned int SCREEN_WIDTH = 800;
const unsigned int SCREEN_HEIGHT = 600;

// 텍스처를 사용하는 vertex shader
const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;

out vec2 TexCoord;

void main() {
    gl_Position = vec4(aPos, 1.0);
    TexCoord = aTexCoord;
}
)";

// 체크보드 패턴을 생성하는 fragment shader
const char* fragmentShaderSource = R"(
#version 330 core
in vec2 TexCoord;
out vec4 FragColor;

uniform float uTime;

void main() {
    // 체크보드 패턴 생성
    vec2 coord = TexCoord * 8.0; // 8x8 체크보드
    vec2 grid = floor(coord);
    float checker = mod(grid.x + grid.y, 2.0);
    
    // 시간에 따른 색상 변화
    vec3 color1 = vec3(sin(uTime) * 0.5 + 0.5, cos(uTime) * 0.5 + 0.5, 0.8);
    vec3 color2 = vec3(0.2, 0.2, 0.2);
    
    vec3 finalColor = mix(color2, color1, checker);
    FragColor = vec4(finalColor, 1.0);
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

    GLFWwindow* window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "OpenGL Practice - Textures and Patterns", nullptr, nullptr);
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

    // 사각형 정점 데이터 (위치 + 텍스처 좌표)
    float vertices[] = {
        // 위치              // 텍스처 좌표
         0.5f,  0.5f, 0.0f,  1.0f, 1.0f,   // 오른쪽 위
         0.5f, -0.5f, 0.0f,  1.0f, 0.0f,   // 오른쪽 아래
        -0.5f, -0.5f, 0.0f,  0.0f, 0.0f,   // 왼쪽 아래
        -0.5f,  0.5f, 0.0f,  0.0f, 1.0f    // 왼쪽 위
    };

    unsigned int indices[] = {
        0, 1, 3,   // 첫 번째 삼각형
        1, 2, 3    // 두 번째 삼각형
    };

    unsigned int VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // 위치 속성 (location = 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // 텍스처 좌표 속성 (location = 1)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    std::cout << "체크보드 패턴 렌더링 준비 완료!" << std::endl;
    std::cout << "시간에 따라 색상이 변화하는 체크보드 패턴을 볼 수 있습니다." << std::endl;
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

        // 사각형 그리기
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // 리소스 정리
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(shaderProgram);

    glfwDestroyWindow(window);
    glfwTerminate();

    std::cout << "프로그램이 정상적으로 종료되었습니다." << std::endl;
    return 0;
}
