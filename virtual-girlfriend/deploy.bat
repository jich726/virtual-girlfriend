@echo off
REM 部署 Qt 运行时脚本

echo ========================================
echo Deploying Qt Runtime...
echo ========================================

cd /d D:\dev\virtual-girlfriend

set QT_DIR=D:\packages\QTpackage\6.10.2\mingw_64
set BUILD_DIR=build\Desktop_Qt_6_10_2_MinGW_64_bit-Debug

if not exist %BUILD_DIR% (
    echo Error: Build directory not found!
    echo Please build the project first.
    pause
    exit /b 1
)

echo.
echo Copying Qt platform plugins...

REM 创建 plugins 目录
if not exist %BUILD_DIR%\platforms mkdir %BUILD_DIR%\platforms

REM 复制平台插件
xcopy /Y /I "%QT_DIR%\plugins\platforms\*.dll" %BUILD_DIR%\platforms\

echo.
echo Copying Qt DLLs...

REM 复制核心 Qt DLL
for %%f in (%QT_DIR%\bin\Qt6*.dll %QT_DIR%\bin\Qt*.dll) do (
    if exist "%%f" xcopy /Y "%%f" %BUILD_DIR%\
)

echo.
echo ========================================
echo Deployment complete!
echo ========================================
echo.
echo You can now run the application directly:
echo   %BUILD_DIR%\VirtualGirlfriend.exe
echo.
pause
