@echo off
REM Virtual Girlfriend 完整部署脚本
REM 将所有必要的文件复制到运行目录

echo ========================================
echo   Virtual Girlfriend - 部署脚本
echo ========================================
echo.

set BUILD_DIR=D:\dev\virtual-girlfriend\build\Desktop_Qt_6_10_2_MinGW_64_bit-Debug
set QT_DIR=D:\packages\QTpackage\6.10.2\mingw_64
set PROJECT_DIR=D:\dev\virtual-girlfriend

echo [1/6] 复制平台插件...
if not exist "%BUILD_DIR%\platforms" mkdir "%BUILD_DIR%\platforms"
copy /Y "%QT_DIR%\plugins\platforms\*.dll" "%BUILD_DIR%\platforms\" >nul

echo [2/6] 复制样式插件...
if not exist "%BUILD_DIR%\styles" mkdir "%BUILD_DIR%\styles"
copy /Y "%QT_DIR%\plugins\styles\*.dll" "%BUILD_DIR%\styles\" >nul 2>&1

echo [3/6] 复制图片格式插件...
if not exist "%BUILD_DIR%\imageformats" mkdir "%BUILD_DIR%\imageformats"
copy /Y "%QT_DIR%\plugins\imageformats\*.dll" "%BUILD_DIR%\imageformats\" >nul 2>&1

echo [4/6] 复制配置文件...
copy /Y "%PROJECT_DIR%\config.json" "%BUILD_DIR%\" >nul

echo [5/6] 复制提示词资源...
if not exist "%BUILD_DIR%\resources\prompts" mkdir "%BUILD_DIR%\resources\prompts"
copy /Y "%PROJECT_DIR%\resources\prompts\*.txt" "%BUILD_DIR%\resources\prompts\" >nul

echo [6/6] 创建运行脚本...
copy /Y "%PROJECT_DIR%\run.bat" "%BUILD_DIR%\" >nul 2>&1

echo.
echo ========================================
echo   部署完成！
echo ========================================
echo.
echo 运行程序: %BUILD_DIR%\VirtualGirlfriend.exe
echo 或使用: %BUILD_DIR%\run.bat
echo.
pause
