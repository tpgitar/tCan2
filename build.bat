@echo off
REM Build script for tCan2 project with vcpkg integration

echo Building tCan2 project...

REM Navigate to project root
cd /d "%~dp0"

REM Create build directory if it doesn't exist
if not exist "build" mkdir build
cd build

REM Configure with vcpkg toolchain
cmake .. -G "Visual Studio 17 2022" -DCMAKE_TOOLCHAIN_FILE="C:/vcpkg/scripts/buildsystems/vcpkg.cmake" -DCMAKE_BUILD_TYPE=Release

REM Build the project
if %ERRORLEVEL% EQU 0 (
    echo.
    echo Configuring completed successfully!
    echo.
    echo Building project...
    cmake --build . --config Release
    
    if %ERRORLEVEL% EQU 0 (
        echo.
        echo Build completed successfully!
        echo Executable: %cd%\Release\tCan2.exe
    ) else (
        echo Build failed with error code %ERRORLEVEL%
    )
) else (
    echo Configuration failed with error code %ERRORLEVEL%
    echo Make sure wxWidgets is installed and vcpkg toolchain path is correct
)

pause
