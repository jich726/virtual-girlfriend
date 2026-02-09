@echo off
cd /d D:\dev\virtual-girlfriend\build\Desktop_Qt_6_10_2_MinGW_64_bit-Debug
set QT_PLUGIN_PATH=%CD%
set QT_LOGGING_RULES=*.debug=true;qt.qpa.plugin=true
set QTEST_DISABLE_CORE_DUMP=1

echo Starting Virtual Girlfriend...
echo Debug output will be saved to debug_output.txt
VirtualGirlfriend.exe > debug_output.txt 2>&1

echo.
echo Application closed. Debug output:
echo ========================================
type debug_output.txt
echo ========================================
pause
