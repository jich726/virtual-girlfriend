@echo off
setlocal enabledelayedexpansion

echo ========================================
echo Diagnosing Qt Installation...
echo ========================================

set QT_DIR=D:\packages\QTpackage\6.10.2\mingw_64
set MINGW_DIR=D:\packages\QTpackage\Tools\mingw1310_64
set CMAKE_DIR=D:\packages\QTpackage\Tools\CMake_64\bin

echo.
echo Checking Qt installation...
echo Qt directory: %QT_DIR%
echo.

if exist "%QT_DIR%\bin\qmake.exe" (
    echo [OK] qmake.exe found
    "%QT_DIR%\bin\qmake.exe" -v
) else (
    echo [ERROR] qmake.exe NOT found!
)

echo.
echo Checking MinGW...
echo MinGW directory: %MINGW_DIR%
echo.

if exist "%MINGW_DIR%\bin\g++.exe" (
    echo [OK] g++.exe found
    "%MINGW_DIR%\bin\g++.exe" --version | findstr "g++"
) else (
    echo [ERROR] g++.exe NOT found!
)

echo.
echo Checking Qt Core DLL...
if exist "%QT_DIR%\bin\Qt6Core.dll" (
    echo [OK] Qt6Core.dll found
) else (
    echo [ERROR] Qt6Core.dll NOT found!
)

echo.
echo Checking platform plugin...
if exist "%QT_DIR%\plugins\platforms\qwindows.dll" (
    echo [OK] qwindows.dll found
    echo   Path: %QT_DIR%\plugins\platforms\
) else (
    echo [ERROR] qwindows.dll NOT found!
)

echo.
echo Checking build directory...
cd /d D:\dev\virtual-girlfriend

if exist build\Desktop_Qt_6_10_2_MinGW_64_bit-Debug\VirtualGirlfriend.exe (
    echo [OK] VirtualGirlfriend.exe found

    echo.
    echo DLL files in build directory:
    dir /b build\Desktop_Qt_6_10_2_MinGW_64_bit-Debug\*.dll 2>nul
    if errorlevel 1 (
        echo No DLL files found in build directory!
    )
) else (
    echo [ERROR] VirtualGirlfriend.exe NOT found!
    echo.
    echo Build directory contents:
    dir /b build 2>nul
)

echo.
echo ========================================
echo Diagnosis complete!
echo ========================================
pause
