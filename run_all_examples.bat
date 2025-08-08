@echo off
chcp 65001 >nul
echo OpenGL Examples - Run All
echo ==========================
echo This will run all 4 examples in sequence.
echo Close each window to proceed to the next example.
echo.

cd build\Release

if not exist "01_window.exe" (
    echo Example programs are not built yet.
    echo Please run build.bat first to build the project.
    pause
    exit /b 1
)

echo Press any key to start running all examples...
pause

echo.
echo Running Example 1: Basic Window
echo ================================
echo Close the window to continue to the next example.
01_window.exe

echo.
echo Running Example 2: First Triangle  
echo ==================================
echo Close the window to continue to the next example.
02_triangle.exe

echo.
echo Running Example 3: Shaders and Colors
echo ======================================
echo Close the window to continue to the next example.
03_shaders.exe

echo.
echo Running Example 4: Textures and Patterns
echo =========================================
echo Close the window to finish.
04_textures.exe

echo.
echo All examples completed!
echo Thanks for trying the OpenGL examples.
pause
