@echo off
chcp 65001 >nul
echo GLAD Setup Helper
echo =================
echo.
echo This script will help you set up GLAD for OpenGL development.
echo.
echo Steps to set up GLAD:
echo 1. Go to https://glad.dav1d.de/
echo 2. Configure with these settings:
echo    - Language: C/C++
echo    - Specification: OpenGL
echo    - API version: 3.3 or higher
echo    - Profile: Core
echo    - Check "Generate a loader"
echo 3. Click "Generate" and download the zip file
echo 4. Extract the zip file
echo 5. Copy files to this project:
echo.
echo    From GLAD zip:           To this project:
echo    include/glad/            libs/glad/include/glad/
echo    include/KHR/             libs/glad/include/KHR/
echo    src/glad.c               libs/glad/src/glad.c
echo.

REM Create directory structure
echo Creating directory structure...
if not exist "libs" mkdir libs
if not exist "libs\glad" mkdir libs\glad
if not exist "libs\glad\include" mkdir libs\glad\include
if not exist "libs\glad\src" mkdir libs\glad\src

echo.
echo Directory structure created:
echo libs/
echo ├── glad/
echo │   ├── include/    ^(place GLAD headers here^)
echo │   └── src/        ^(place glad.c here^)
echo.

REM Check if GLAD files exist
if exist "libs\glad\src\glad.c" (
    echo ✓ GLAD source file found: libs\glad\src\glad.c
) else (
    echo ✗ GLAD source file NOT found: libs\glad\src\glad.c
)

if exist "libs\glad\include\glad\glad.h" (
    echo ✓ GLAD header file found: libs\glad\include\glad\glad.h
) else (
    echo ✗ GLAD header file NOT found: libs\glad\include\glad\glad.h
)

if exist "libs\glad\include\KHR\khrplatform.h" (
    echo ✓ KHR header file found: libs\glad\include\KHR\khrplatform.h
) else (
    echo ✗ KHR header file NOT found: libs\glad\include\KHR\khrplatform.h
)

echo.
if exist "libs\glad\src\glad.c" if exist "libs\glad\include\glad\glad.h" if exist "libs\glad\include\KHR\khrplatform.h" (
    echo ✓ All GLAD files are properly installed!
    echo You can now run build.bat to compile the project.
) else (
    echo ✗ Some GLAD files are missing. Please follow the setup instructions above.
)

echo.
pause
