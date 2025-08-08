#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

// 공통 함수들
namespace OpenGLUtils {
    // 에러 콜백 함수
    void errorCallback(int error, const char* description);
    
    // 프레임버퍼 크기 변경 콜백
    void framebufferSizeCallback(GLFWwindow* window, int width, int height);
    
    // 키보드 입력 처리
    void processInput(GLFWwindow* window);
    
    // 셰이더 소스 파일 읽기
    std::string readShaderFile(const std::string& filePath);
    
    // 셰이더 컴파일
    unsigned int compileShader(unsigned int type, const std::string& source);
    
    // 셰이더 프로그램 생성
    unsigned int createShaderProgram(const std::string& vertexShaderSource, 
                                   const std::string& fragmentShaderSource);
}
