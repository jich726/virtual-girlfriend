@echo off
echo ========================================
echo Virtual Girlfriend - Quick Build
echo ========================================
echo.

REM 检查构建目录是否存在
if not exist build (
    echo [ERROR] Build directory not found!
    echo Please run setup_windows.bat first.
    pause
    exit /b 1
)

cd build

echo [1/2] Configuring...
cmake .. -DCMAKE_TOOLCHAIN_FILE=[VCPKG_ROOT]/scripts/buildsystems/vcpkg.cmake

echo.
echo [2/2] Building...
cmake --build . --config Release

echo.
echo Build complete! Run:
echo   bin\Release\VirtualGirlfriend.exe
echo.
pause
