@echo off
echo Rebuilding Virtual Girlfriend...
cd /d D:\dev\virtual-girlfriend
clean.bat
echo.
echo Starting Qt Creator build...
echo.
echo Please open Qt Creator and build the project manually.
echo Or run: cmake --build build
pause
