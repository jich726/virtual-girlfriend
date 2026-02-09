@echo off
echo ========================================
echo Virtual Girlfriend - Windows Setup Script
echo ========================================
echo.

REM 检查是否安装了vcpkg
where vcpkg >nul 2>nul
if %errorlevel% neq 0 (
    echo [ERROR] vcpkg not found!
    echo Please install vcpkg first: https://github.com/microsoft/vcpkg
    pause
    exit /b 1
)

echo [1/6] Installing dependencies via vcpkg...
call vcpkg install qt6 opencv mediapipe --triplet x64-windows

echo.
echo [2/6] Creating build directory...
if not exist build mkdir build
cd build

echo.
echo [3/6] Configuring CMake...
cmake .. -DCMAKE_TOOLCHAIN_FILE=[VCPKG_ROOT]/scripts/buildsystems/vcpkg.cmake -G "Visual Studio 17 2022"

echo.
echo [4/6] Building project...
cmake --build . --config Release

echo.
echo [5/6] Copying resources...
if not exist bin\resources mkdir bin\resources
xcopy /E /I /Y ..\resources bin\resources

echo.
echo [6/6] Downloading AI models...
echo Please download the following models manually:
echo.
echo 1. DeepSeek-R1-Distill-Qwen-7B GGUF:
echo    https://huggingface.co/mradermacher/DeepSeek-R1-Distill-Qwen-7B-GGUF
echo    Save to: resources/models/deepseek-r1-distill-qwen-7b.Q4_K_M.gguf
echo.
echo 2. Whisper Base:
echo    https://huggingface.co/ggerganov/whisper.cpp
echo    Save to: resources/models/whisper-base.bin
echo.
echo 3. Live2D Haru Model:
echo    https://www.live2d.com/download/cubism-sdk/sample/
echo    Extract to: resources/live2d/Haru/
echo.

echo ========================================
echo Setup complete!
echo ========================================
echo.
echo To run the application:
echo   cd build
echo   bin\Release\VirtualGirlfriend.exe
echo.
pause
