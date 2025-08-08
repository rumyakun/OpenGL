@echo off
chcp 65001 >nul
echo OpenGL Examples Runner
echo =====================

cd build\Release

if not exist "01_window.exe" (
    echo Example programs are not built yet.
    echo Please run build.bat first to build the project.
    pause
    exit /b 1
)

:menu
echo.
echo Select an example to run:
echo 1. Basic Window ^(01_window.exe^)
echo 2. First Triangle ^(02_triangle.exe^)  
echo 3. Shaders and Colors ^(03_shaders.exe^)
echo 4. Textures and Patterns ^(04_textures.exe^)
echo 5. Exit
echo.
set /p choice="Choose (1-5): "

if "%choice%"=="1" (
    echo Running basic window example...
    01_window.exe
    goto menu
)
if "%choice%"=="2" (
    echo Running triangle example...
    02_triangle.exe
    goto menu
)
if "%choice%"=="3" (
    echo Running shader example...
    03_shaders.exe
    goto menu
)
if "%choice%"=="4" (
    echo Running texture example...
    04_textures.exe
    goto menu
)
if "%choice%"=="5" (
    echo Exiting program.
    exit /b 0
)

echo Invalid choice. Please try again.
goto menu
