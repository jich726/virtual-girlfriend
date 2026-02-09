@echo off
setlocal enabledelayedexpansion

echo ========================================
echo Fixing Qt Runtime...
echo ========================================

cd /d D:\dev\virtual-girlfriend

set QT_DIR=D:\packages\QTpackage\6.10.2\mingw_64
set BUILD_DIR=build\Desktop_Qt_6_10_2_MinGW_64_bit-Debug

if not exist %BUILD_DIR% (
    echo Error: Build directory not found!
    echo Current directory contents:
    dir /b build
    pause
    exit /b 1
)

echo.
echo Build directory: %BUILD_DIR%
echo.

REM 复制核心 Qt DLL
echo Copying core Qt DLLs...
for %%f in (
    Qt6Core.dll
    Qt6Gui.dll
    Qt6Widgets.dll
) do (
    if exist "%QT_DIR%\bin\%%f" (
        copy /Y "%QT_DIR%\bin\%%f" "%BUILD_DIR%\" >nul
        echo   Copied %%f
    ) else (
        echo   WARNING: %%f not found!
    )
)

REM 复制 MinGW 运行时 DLL
echo.
echo Copying MinGW runtime DLLs...
set MINGW_BIN=D:\packages\QTpackage\Tools\mingw1310_64\bin

for %%f in (
    libgcc_s_seh-1.dll
    libstdc++-6.dll
    libwinpthread-1.dll
) do (
    if exist "%MINGW_BIN%\%%f" (
        copy /Y "%MINGW_BIN%\%%f" "%BUILD_DIR%\" >nul
        echo   Copied %%f
    ) else (
        echo   WARNING: %%f not found!
    )
)

REM 创建 platforms 目录并复制插件
echo.
echo Copying platform plugins...
if not exist "%BUILD_DIR%\platforms" mkdir "%BUILD_DIR%\platforms"

if exist "%QT_DIR%\plugins\platforms\qwindows.dll" (
    copy /Y "%QT_DIR%\plugins\platforms\qwindows.dll" "%BUILD_DIR%\platforms\" >nul
    echo   Copied qwindows.dll
) else (
    echo   ERROR: qwindows.dll not found!
    echo   Expected location: %QT_DIR%\plugins\platforms\
)

echo.
echo ========================================
echo Fix complete!
echo ========================================
echo.
echo Try running the application again from Qt Creator.
echo.
pause
