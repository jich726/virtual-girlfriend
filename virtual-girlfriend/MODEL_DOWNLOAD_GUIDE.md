# 模型下载指南 - Qwen2.5-7B 优化配置

## 📋 需要下载的模型清单

### 1. LLM模型（必需）⭐

#### Qwen2.5-7B-Instruct-Q4_K_M.gguf
- **大小**: ~4.5 GB
- **用途**: 对话和回复生成
- **下载链接**:

##### 方式A: HuggingFace（国外）
```bash
# 使用wget
wget -P "D:/dev/virtual-girlfriend/resources/models/" https://huggingface.co/Qwen/Qwen2.5-7B-Instruct-GGUF/resolve/main/qwen2.5-7b-instruct-q4_k_m.gguf

# 使用curl
curl -L -o "D:/dev/virtual-girlfriend/resources/models/qwen2.5-7b-instruct-q4_k_m.gguf" https://huggingface.co/Qwen/Qwen2.5-7B-Instruct-GGUF/resolve/main/qwen2.5-7b-instruct-q4_k_m.gguf
```

##### 方式B: ModelScope（国内，推荐）⭐
```bash
# 使用wget
wget -P "D:/dev/virtual-girlfriend/resources/models/" https://www.modelscope.cn/models/Qwen/Qwen2.5-7B-Instruct-GGUF/blob/master/qwen2.5-7b-instruct-q4_k_m.gguf

# 或使用Git LFS
git lfs install
git clone https://www.modelscope.cn/Qwen/Qwen2.5-7B-Instruct-GGUF.git
cp Qwen2.5-7B-Instruct-GGUF/qwen2.5-7b-instruct-q4_k_m.gguf "D:/dev/virtual-girlfriend/resources/models/"
```

##### 方式C: 直接下载（浏览器）
1. 访问: https://www.modelscope.cn/models/Qwen/Qwen2.5-7B-Instruct-GGUF/files
2. 找到 `qwen2.5-7b-instruct-q4_k_m.gguf`
3. 点击下载
4. 保存到 `D:/dev/virtual-girlfriend/resources/models/`

---

### 2. 语音识别模型（推荐）🎤

#### whisper-base.bin
- **大小**: ~150 MB
- **用途**: 语音转文字
- **下载链接**:

```bash
# HuggingFace
wget -P "D:/dev/virtual-girlfriend/resources/models/" https://huggingface.co/ggerganov/whisper.cpp/resolve/main/ggml-base.bin

# 或使用curl
curl -L -o "D:/dev/virtual-girlfriend/resources/models/whisper-base.bin" https://huggingface.co/ggerganov/whisper.cpp/resolve/main/ggml-base.bin
```

**替代方案（更小更快）**:
```bash
# whisper-tiny.bin (~75 MB)
wget -P "D:/dev/virtual-girlfriend/resources/models/" https://huggingface.co/ggerganov/whisper.cpp/resolve/main/ggml-tiny.bin
```

---

### 3. Live2D模型（必需）🎭

#### Haru官方模型
- **大小**: ~100 MB
- **用途**: Live2D虚拟形象
- **下载方式**:

1. 访问 Live2D官网: https://www.live2d.com/download/cubism-sdk/sample/
2. 下载 "Haru" 模型
3. 解压后的目录结构应该是:
```
resources/live2d/Haru/
├── Haru.model3.json
├── Haru.physics.json
├── textures/
│   ├── texture_00.png
│   └── ...
└── motions/
    ├── idle_01.motion3.json
    └── ...
```

---

### 4. 语音合成（可选）🔊

#### 方案A: Edge-TTS（推荐，无需下载）
Edge-TTS是微软的云端服务，完全免费，音质极佳！

**安装**:
```bash
pip install edge-tts
```

**测试**:
```bash
edge-tts --text "你好，我是小Q" --write-media test.mp3
```

程序会自动调用Edge-TTS，无需额外配置。

#### 方案B: VITS本地模型（可选）
如果你想使用本地TTS，可以下载VITS模型:

```bash
# 日语女声模型
wget -P "D:/dev/virtual-girlfriend/resources/models/" https://huggingface.co/ESRESEARCH/vits-japanese-model/resolve/main/japanese.pth
```

---

## 🚀 快速下载脚本

### Windows PowerShell脚本

创建文件 `D:/dev/virtual-girlfinder/scripts/download_models.ps1`:

```powershell
# 创建目录
New-Item -ItemType Directory -Force -Path "D:/dev/virtual-girlfriend/resources/models"

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Virtual Girlfriend - 模型下载脚本" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# 1. 下载Qwen2.5模型
Write-Host "[1/3] 下载Qwen2.5-7B-Instruct (4.5GB)..." -ForegroundColor Yellow
Write-Host "从ModelScope下载（国内速度快）" -ForegroundColor Gray

# 使用Invoke-WebRequest
$ProgressPreference = 'SilentlyContinue'
Invoke-WebRequest -Uri "https://www.modelscope.cn/api/v1/models/Qwen/Qwen2.5-7B-Instruct-GGUF/repo?path=qwen2.5-7b-instruct-q4_k_m.gguf" `
    -OutFile "D:/dev/virtual-girlfriend/resources/models/qwen2.5-7b-instruct-q4_k_m.gguf"

Write-Host "✓ Qwen2.5下载完成" -ForegroundColor Green

# 2. 下载Whisper模型
Write-Host "[2/3] 下载Whisper-Base (150MB)..." -ForegroundColor Yellow
Invoke-WebRequest -Uri "https://huggingface.co/ggerganov/whisper.cpp/resolve/main/ggml-base.bin" `
    -OutFile "D:/dev/virtual-girlfriend/resources/models/whisper-base.bin"

Write-Host "✓ Whisper下载完成" -ForegroundColor Green

# 3. Live2D模型需要手动下载
Write-Host "[3/3] Live2D Haru模型" -ForegroundColor Yellow
Write-Host "请手动下载: https://www.live2d.com/download/cubism-sdk/sample/" -ForegroundColor Gray
Write-Host "解压到: D:/dev/virtual-girlfriend/resources/live2d/Haru/" -ForegroundColor Gray

Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "下载完成！" -ForegroundColor Green
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "模型文件位置:" -ForegroundColor White
Write-Host "  - LLM: D:/dev/virtual-girlfriend/resources/models/qwen2.5-7b-instruct-q4_k_m.gguf" -ForegroundColor Gray
Write-Host "  - ASR: D:/dev/virtual-girlfriend/resources/models/whisper-base.bin" -ForegroundColor Gray
Write-Host "  - TTS: Edge-TTS (云端，无需下载)" -ForegroundColor Gray
Write-Host ""
```

**运行脚本**:
```powershell
# 右键以管理员身份运行PowerShell，然后:
cd D:/dev/virtual-girlfriend/scripts
.\download_models.ps1
```

---

## 📊 下载完成后检查

运行以下命令检查文件是否下载成功:

```bash
# 检查LLM模型
ls -lh "D:/dev/virtual-girlfriend/resources/models/qwen2.5-7b-instruct-q4_k_m.gguf"
# 应该显示约 4.5 GB

# 检查Whisper模型
ls -lh "D:/dev/virtual-girlfriend/resources/models/whisper-base.bin"
# 应该显示约 150 MB

# 检查Live2D模型
ls "D:/dev/virtual-girlfriend/resources/live2d/Haru/Haru.model3.json"
# 应该显示文件存在
```

---

## 💡 下载建议

### 推荐顺序（按优先级）

1. **Qwen2.5-7B** (必需) - 优先从ModelScope下载
2. **Whisper-Base** (必需) - 文件小，快速下载
3. **Live2D Haru** (必需) - 需要手动下载
4. **Edge-TTS** (可选) - 只需pip安装，不下载模型

### 网络优化

**如果下载速度慢**:
- ✅ 使用ModelScope（国内镜像）
- ✅ 使用迅雷/IDM等下载工具
- ✅ 找朋友离线传输（U盘）
- ✅ 网吧或公司网络下载

**如果下载失败**:
- 检查网络连接
- 尝试备用链接
- 使用VPN（国外网站）

---

## 🎯 预期效果

下载完成后，你的配置性能应该是:

```
✅ 对话响应: 2-3秒首字延迟
✅ 推理速度: 8-15 tokens/秒
✅ 语音识别: <1秒
✅ 总内存占用: ~8GB
✅ CPU占用: 30-50%（推理时）
```

---

## ❓ 常见问题

### Q: 下载需要多久？
A:
- Qwen2.5: 30分钟-2小时（取决于网速）
- Whisper: 5-10分钟
- 总计: 约1-2小时

### Q: 可以下载其他模型吗？
A: 可以，但需要修改config.json中的路径。推荐使用Qwen2.5系列。

### Q: 模型文件太大怎么办？
A: 可以使用更小的Qwen2.5-3B模型（~2GB），速度更快但能力稍弱。

### Q: Edge-TTS免费吗？
A: 完全免费！微软官方服务，无限制使用。

---

## 📞 需要帮助？

如果下载遇到问题，可以:
1. 查看 [llama.cpp文档](https://github.com/ggerganov/llama.cpp)
2. 查看 [Qwen官方文档](https://github.com/QwenLM/Qwen)
3. 提交Issue获取帮助

---

**祝你下载顺利！🎉**
