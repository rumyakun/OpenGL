@echo off
chcp 65001 >nul
echo CMake Installation Helper
echo ========================
echo.
echo This script will help you install CMake for OpenGL development.
echo.

REM Check if CMake is already installed
cmake --version >nul 2>&1
if %ERRORLEVEL% equ 0 (
    echo ✓ CMake is already installed!
    cmake --version
    echo.
    echo You can now run build.bat to compile the project.
    pause
    exit /b 0
)

echo ✗ CMake is not installed or not in PATH.
echo.
echo Installing CMake...
echo.

REM Check if Chocolatey is available
choco --version >nul 2>&1
if %ERRORLEVEL% equ 0 (
    echo Found Chocolatey package manager.
    echo Installing CMake via Chocolatey...
    choco install cmake -y
    if %ERRORLEVEL% equ 0 (
        echo ✓ CMake installed successfully via Chocolatey!
        echo Please restart your command prompt and try build.bat again.
        pause
        exit /b 0
    ) else (
        echo ✗ Chocolatey installation failed.
        echo.
    )
) else (
    echo Chocolatey not found.
    echo.
)

echo Manual installation required:
echo.
echo Option 1 - Download from official website (recommended):
echo   1. Go to: https://cmake.org/download/
echo   2. Download "Windows x64 Installer"
echo   3. Run the installer
echo   4. Make sure to check "Add CMake to the system PATH"
echo   5. Restart your command prompt
echo.
echo Option 2 - Install via winget:
echo   winget install Kitware.CMake
echo.
echo Option 3 - Install via Chocolatey:
echo   1. Install Chocolatey first: https://chocolatey.org/install
echo   2. Run: choco install cmake
echo.
echo After installation, restart your command prompt and try build.bat again.
echo.
pause
