@echo off
REM Virtual Girlfriend Project Build Script
echo ========================================
echo Virtual Girlfriend - Building Project
echo ========================================

REM 设置Qt路径
set QT_DIR=D:\packages\QTpackage\6.10.2\mingw_64
set MINGW_DIR=D:\packages\QTpackage\Tools\mingw1310_64
set CMAKE_DIR=D:\packages\QTpackage\Tools\CMake_64\bin

REM 设置PATH
set PATH=%QT_DIR%\bin;%MINGW_DIR%\bin;%CMAKE_DIR%;%PATH%

REM 创建构建目录
if not exist build mkdir build
cd build

REM 运行CMake配置
echo.
echo [1/2] Configuring with CMake...
cmake .. -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH=%QT_DIR%

REM 编译项目
echo.
echo [2/2] Building project...
mingw32-make

echo.
echo ========================================
echo Build complete!
echo ========================================
echo.
echo Run the application:
echo   Release\VirtualGirlfriend.exe
echo.
pause
