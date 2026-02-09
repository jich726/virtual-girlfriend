# llama.cpp 预编译DLL下载脚本
# 请在PowerShell中运行此脚本

$prebuiltDir = "D:\dev\virtual-girlfriend\third_party\llama.cpp\prebuilt"
$downloadDir = "$env:TEMP\llama_release"

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "llama.cpp 预编译库下载脚本" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# 创建目录
New-Item -ItemType Directory -Force -Path $prebuiltDir | Out-Null
New-Item -ItemType Directory -Force -Path $downloadDir | Out-Null

Write-Host "[步骤 1/3] 访问 llama.cpp Releases 页面" -ForegroundColor Yellow
Write-Host ""
Write-Host "请在浏览器中打开以下链接：" -ForegroundColor White
Write-Host "https://github.com/ggml-org/llama.cpp/releases" -ForegroundColor Cyan
Write-Host ""
Write-Host "下载最新的 Windows x64 CPU 版本：" -ForegroundColor White
Write-Host "文件名类似: llama-bXXXX-win-bin-cpu-x64.zip" -ForegroundColor Gray
Write-Host ""

# 检查用户是否已经下载
$downloadedFile = Read-Host "下载完成后，请输入ZIP文件的完整路径（或直接按Enter跳过）"

if ($downloadedFile -ne "" -and (Test-Path $downloadedFile)) {
    Write-Host ""
    Write-Host "[步骤 2/3] 解压文件..." -ForegroundColor Yellow

    # 解压到临时目录
    Expand-Archive -Path $downloadedFile -DestinationPath $downloadDir -Force

    # 复制文件到项目目录
    Write-Host "[步骤 3/3] 复制文件到项目..." -ForegroundColor Yellow

    # 复制DLL和lib
    if (Test-Path "$downloadDir\bin") {
        Copy-Item "$downloadDir\bin\*.dll" -Destination "$prebuiltDir\" -Force
    }
    if (Test-Path "$downloadDir\lib") {
        Copy-Item "$downloadDir\lib\*.lib" -Destination "$prebuiltDir\" -Force
    }
    if (Test-Path "$downloadDir\include") {
        Copy-Item "$downloadDir\include\*" -Destination "$prebuiltDir\include\" -Recurse -Force
    }

    Write-Host ""
    Write-Host "========================================" -ForegroundColor Green
    Write-Host "安装完成！" -ForegroundColor Green
    Write-Host "========================================" -ForegroundColor Green
    Write-Host ""
    Write-Host "文件已复制到: $prebuiltDir" -ForegroundColor White
} else {
    Write-Host ""
    Write-Host "跳过下载。请手动下载并解压到: $prebuiltDir" -ForegroundColor Yellow
    Write-Host ""
    Write-Host "需要的文件：" -ForegroundColor White
    Write-Host "  - llama.dll" -ForegroundColor Gray
    Write-Host "  - llama.lib" -ForegroundColor Gray
    Write-Host "  - include/llama.h" -ForegroundColor Gray
}

Write-Host ""
Write-Host "按任意键退出..."
$null = $Host.UI.RawUI.ReadKey("NoEcho,IncludeKeyDown")
