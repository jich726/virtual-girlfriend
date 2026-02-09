@echo off
REM 清理构建目录

echo ========================================
echo Cleaning build directory...
echo ========================================

cd /d D:\dev\virtual-girlfriend

if exist build (
    echo Removing build directory...
    rmdir /s /q build
    echo Build directory removed.
) else (
    echo Build directory does not exist.
)

echo.
echo ========================================
echo Clean complete!
echo ========================================
echo.
echo Now you can rebuild the project:
echo   1. Open Qt Creator
echo   2. File -^> Open File or Project
echo   3. Select CMakeLists.txt
echo   4. Configure Project
echo   5. Build (hammer icon)
echo.
pause
