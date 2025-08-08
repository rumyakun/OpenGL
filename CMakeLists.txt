cmake_minimum_required(VERSION 3.16)
project(OpenGL_Practice)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# UTF-8 인코딩 설정
if(MSVC)
    add_compile_options(/utf-8)
endif()

# GLFW 찾기
find_package(glfw3 REQUIRED)

# OpenGL 찾기
find_package(OpenGL REQUIRED)

# include 디렉토리 설정
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/libs/glad/include)

# GLAD 소스 파일
set(GLAD_SOURCES libs/glad/src/glad.c)

# 공통 소스 파일
set(COMMON_SOURCES src/common.cpp)

# 모든 예제 프로그램들
add_executable(01_window src/01_basic_window.cpp ${GLAD_SOURCES} ${COMMON_SOURCES})
target_link_libraries(01_window glfw OpenGL::GL)

add_executable(02_triangle src/02_triangle.cpp ${GLAD_SOURCES} ${COMMON_SOURCES})
target_link_libraries(02_triangle glfw OpenGL::GL)

add_executable(03_shaders src/03_shaders.cpp ${GLAD_SOURCES} ${COMMON_SOURCES})
target_link_libraries(03_shaders glfw OpenGL::GL)

add_executable(04_textures src/04_textures.cpp ${GLAD_SOURCES} ${COMMON_SOURCES})
target_link_libraries(04_textures glfw OpenGL::GL)

# 컴파일러별 설정
if(MSVC)
    set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT 01_window)
endif()
