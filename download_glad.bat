@echo off
chcp 65001 >nul
echo GLAD Auto-Download Script
echo ========================
echo.
echo This script will download GLAD files automatically.
echo.

REM Create directory structure if not exists
if not exist "libs" mkdir libs
if not exist "libs\glad" mkdir libs\glad
if not exist "libs\glad\include" mkdir libs\glad\include
if not exist "libs\glad\src" mkdir libs\glad\src

REM Check if PowerShell is available
powershell -Command "Get-Command" >nul 2>&1
if %ERRORLEVEL% neq 0 (
    echo PowerShell is required for automatic download.
    echo Please install GLAD manually:
    echo 1. Go to https://glad.dav1d.de/
    echo 2. Configure: C/C++, OpenGL, API 4.6, Core Profile
    echo 3. Download and extract files to libs/glad/
    pause
    exit /b 1
)

echo Downloading GLAD files...
echo.

REM Download GLAD using PowerShell
powershell -Command "& { 
    $url = 'https://github.com/Dav1dde/glad/releases/download/v0.1.36/glad.zip'
    $output = 'glad_temp.zip'
    
    Write-Host 'Downloading GLAD v0.1.36...'
    try {
        Invoke-WebRequest -Uri $url -OutFile $output
        Write-Host 'Download completed!'
        
        Write-Host 'Extracting files...'
        Expand-Archive -Path $output -DestinationPath 'glad_temp' -Force
        
        Write-Host 'Copying files...'
        if (Test-Path 'glad_temp\include\glad') {
            Copy-Item -Path 'glad_temp\include\glad\*' -Destination 'libs\glad\include\glad\' -Recurse -Force
        }
        if (Test-Path 'glad_temp\include\KHR') {
            Copy-Item -Path 'glad_temp\include\KHR\*' -Destination 'libs\glad\include\KHR\' -Recurse -Force
        }
        if (Test-Path 'glad_temp\src\glad.c') {
            Copy-Item -Path 'glad_temp\src\glad.c' -Destination 'libs\glad\src\glad.c' -Force
        }
        
        Write-Host 'Cleaning up...'
        Remove-Item -Path $output -Force
        Remove-Item -Path 'glad_temp' -Recurse -Force
        
        Write-Host 'GLAD installation completed!'
    }
    catch {
        Write-Host 'Download failed. Please install manually.'
        Write-Host $_.Exception.Message
    }
}"

echo.
echo Checking installation...
if exist "libs\glad\src\glad.c" (
    echo ✓ GLAD source file found
) else (
    echo ✗ GLAD source file NOT found
)

if exist "libs\glad\include\glad\glad.h" (
    echo ✓ GLAD header file found
) else (
    echo ✗ GLAD header file NOT found
)

if exist "libs\glad\include\KHR\khrplatform.h" (
    echo ✓ KHR header file found
) else (
    echo ✗ KHR header file NOT found
)

echo.
if exist "libs\glad\src\glad.c" if exist "libs\glad\include\glad\glad.h" if exist "libs\glad\include\KHR\khrplatform.h" (
    echo ✓ All GLAD files are properly installed!
    echo You can now run build.bat to compile the project.
) else (
    echo ✗ Some GLAD files are missing.
    echo Please install GLAD manually:
    echo 1. Go to https://glad.dav1d.de/
    echo 2. Configure: C/C++, OpenGL, API 4.6, Core Profile
    echo 3. Download and extract files to libs/glad/
)

echo.
pause
