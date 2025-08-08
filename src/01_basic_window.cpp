#include "common.h"

const unsigned int SCREEN_WIDTH = 800;
const unsigned int SCREEN_HEIGHT = 600;

int main() {
    // GLFW 초기화
    if (!glfwInit()) {
        std::cerr << "GLFW 초기화 실패" << std::endl;
        return -1;
    }

    // GLFW 설정
    glfwSetErrorCallback(OpenGLUtils::errorCallback);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // 윈도우 생성
    GLFWwindow* window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "OpenGL Practice - Basic Window", nullptr, nullptr);
    if (!window) {
        std::cerr << "윈도우 생성 실패" << std::endl;
        glfwTerminate();
        return -1;
    }

    // OpenGL 컨텍스트를 현재 스레드에 바인딩
    glfwMakeContextCurrent(window);

    // GLAD 초기화 (OpenGL 함수 포인터 로드)
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "GLAD 초기화 실패" << std::endl;
        glfwTerminate();
        return -1;
    }

    // 뷰포트 설정
    glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    
    // 프레임버퍼 크기 변경 콜백 설정
    glfwSetFramebufferSizeCallback(window, OpenGLUtils::framebufferSizeCallback);

    // OpenGL 정보 출력
    std::cout << "OpenGL 버전: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "렌더러: " << glGetString(GL_RENDERER) << std::endl;
    std::cout << "벤더: " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "\n컨트롤:" << std::endl;
    std::cout << "ESC - 프로그램 종료" << std::endl;

    // 렌더링 루프
    while (!glfwWindowShouldClose(window)) {
        // 입력 처리
        OpenGLUtils::processInput(window);

        // 화면 클리어 (연한 파란색 배경)
        glClearColor(0.2f, 0.3f, 0.8f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // 버퍼 스왑 및 이벤트 폴링
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // 정리
    glfwDestroyWindow(window);
    glfwTerminate();
    
    std::cout << "프로그램이 정상적으로 종료되었습니다." << std::endl;
    return 0;
}
