@echo off
REM 清理并重新编译脚本

echo ========================================
echo Cleaning build directory...
echo ========================================

cd /d D:\dev\virtual-girlfriend

if exist build (
    echo Removing build directory...
    rmdir /s /q build
    echo Build directory removed.
)

echo.
echo ========================================
echo Cleanup complete! Please rebuild in Qt Creator.
echo ========================================
echo.
echo Next steps:
echo   1. Open Qt Creator
echo   2. File -^> Open File or Project
echo   3. Select CMakeLists.txt
echo   4. Configure Project
echo   5. Build (hammer icon)
echo.
pause
