# Virtual Girlfriend 🌸

一个基于Live2D的智能虚拟伴侣，具备表情识别、语音交互和情绪感知对话功能。

![Platform](https://img.shields.io/badge/platform-Windows-lightgrey)
![C++](https://img.shields.io/badge/C++-17-blue)
![Qt](https://img.shields.io/badge/Qt-6.0-green)
![License](https://img.shields.io/badge/license-MIT-orange)

## ✨ 特性

- 🎭 **Live2D虚拟形象** - 流畅的2D角色动画和交互
- 📷 **实时表情识别** - 通过摄像头捕捉你的情绪
- 🤖 **本地LLM对话** - 基于Qwen2.5-7B的情绪感知对话系统
- 🎤 **语音交互** - Whisper语音识别 + Edge-TTS语音合成
- 💝 **情绪响应** - 根据你的情绪自动调整对话风格和角色动作

## 🎬 演示

```
摄像头捕捉 → 表情识别 → 情绪分析 → 触发对话风格切换
     ↓
  Live2D响应 + 语音交互 + 智能回复
```

## 📋 系统要求

### 最低配置
- **操作系统**: Windows 10/11 (64-bit)
- **CPU**: 4核心 @ 2.5GHz+
- **RAM**: 8GB (推荐16GB)
- **存储**: 10GB可用空间
- **显卡**: 支持OpenGL 3.3+

### 依赖软件
- [Qt 6.x](https://www.qt.io/download)
- [OpenCV 4.x](https://opencv.org/)
- [vcpkg](https://github.com/microsoft/vcpkg) (包管理器)
- [CMake 3.16+](https://cmake.org/)
- [Visual Studio 2022](https://visualstudio.microsoft.com/) (编译器)

## 🚀 快速开始

### 1. 安装vcpkg

```bash
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
```

### 2. 安装依赖

```bash
cd scripts
.\setup_windows.bat
```

### 3. 下载AI模型

你需要下载以下模型文件：

#### LLM模型 (必需) ⭐
- **Qwen2.5-7B-Instruct-Q4_K_M** (~4.5GB)
- 推荐下载: [ModelScope（国内快）](https://www.modelscope.cn/models/Qwen/Qwen2.5-7B-Instruct-GGUF)
- 或从: [HuggingFace](https://huggingface.co/Qwen/Qwen2.5-7B-Instruct-GGUF)
- 保存到: `resources/models/qwen2.5-7b-instruct-q4_k_m.gguf`

详细下载指南: [MODEL_DOWNLOAD_GUIDE.md](MODEL_DOWNLOAD_GUIDE.md)

#### 语音识别模型
- **Whisper Base** (~150MB)
- 下载链接: [whisper.cpp](https://huggingface.co/ggerganov/whisper.cpp)
- 保存到: `resources/models/whisper-base.bin`

#### 语音合成（可选）
- **推荐**: Edge-TTS（云端，免费且音质极佳）
  ```bash
  pip install edge-tts
  ```
- **或使用**: VITS本地模型 (~200MB)
  - 下载链接: [VITS Japanese](https://huggingface.co/ESRESEARCH/vits-japanese-model)
  - 保存到: `resources/models/vits_model.pth`

#### Live2D模型
- **Haru** (免费官方模型)
- 下载链接: [Live2D Cubism SDK](https://www.live2d.com/download/cubism-sdk/sample/)
- 解压到: `resources/live2d/Haru/`

### 4. 构建项目

```bash
cd scripts
.\build_windows.bat
```

### 5. 运行

```bash
cd build\bin\Release
.\VirtualGirlfriend.exe
```

## 📁 项目结构

```
virtual-girlfriend/
├── src/                    # 源代码
│   ├── core/              # 核心模块
│   ├── live2d/            # Live2D渲染
│   ├── emotion/           # 表情识别
│   ├── voice/             # 语音处理
│   ├── dialogue/          # 对话管理
│   └── ui/                # 用户界面
├── include/               # 公共头文件
├── resources/             # 资源文件
│   ├── live2d/           # Live2D模型
│   ├── prompts/          # 提示词模板
│   └── models/           # AI模型
├── third_party/          # 第三方库
├── scripts/              # 构建脚本
└── config.json          # 配置文件
```

## ⚙️ 配置

编辑 `config.json` 来自定义设置：

```json
{
  "live2d": {
    "model_path": "resources/live2d/Haru/",
    "auto_blink": true,
    "auto_breathe": true,
    "eye_following": true
  },
  "emotion": {
    "enabled": true,
    "camera_id": 0,
    "detection_fps": 15
  },
  "llm": {
    "model_path": "resources/models/deepseek-r1-distill-qwen-7b.Q4_K_M.gguf",
    "temperature": 0.8
  },
  "voice": {
    "asr_enabled": true,
    "tts_enabled": true
  }
}
```

## 🎭 支持的情绪

- 😊 **开心** (Happy) - 活泼俏皮的回复
- 😢 **悲伤** (Sad) - 温柔安慰的回复
- 😠 **愤怒** (Angry) - 冷静理解的回复
- 😲 **惊讶** (Surprised) - 自然好奇的回复
- 😐 **平静** (Neutral) - 日常对话风格

## 🔧 核心技术

### 表情识别
- **MediaPipe Face Mesh** - 实时面部关键点检测
- **动作单元提取** - AU6, AU12, AU4等
- **平滑算法** - 滑动窗口 + 稳定性检测

### Live2D渲染
- **Cubism SDK for C++** - 官方Live2D渲染引擎
- **OpenGL** - 硬件加速渲染
- **眼动跟随** - 实时跟踪人脸位置

### 对话AI
- **DeepSeek-R1-Distill-Qwen-7B** - 推理能力强，适合对话
- **llama.cpp** - 高效GGUF模型推理
- **情绪感知提示词** - 动态切换对话风格

### 语音处理
- **Whisper (cpp)** - OpenAI的ASR模型
- **VITS** - 高质量语音合成
- **情绪参数注入** - 根据情绪调整音高/语速

## 🎨 自定义

### 更换Live2D模型

1. 下载新的Live2D模型
2. 解压到 `resources/live2d/[模型名]/`
3. 修改 `config.json` 中的 `model_path`

### 修改提示词模板

编辑 `resources/prompts/` 下的文件：
- `happy.txt` - 开心时的对话风格
- `sad.txt` - 悲伤时的对话风格
- `angry.txt` - 愤怒时的对话风格
- `default.txt` - 默认对话风格

### 更换LLM模型

支持任何GGUF格式的模型：
- Qwen2.5-7B-Instruct-GGUF
- ChatGLM3-6B-GGUF
- Gemma-2-9B-it-GGUF

修改 `config.json`:
```json
"llm": {
  "model_path": "resources/models/your-model.gguf"
}
```

## 🐛 故障排除

### 摄像头无法打开
- 检查 `config.json` 中的 `camera_id`
- 确保没有其他应用占用摄像头

### LLM推理很慢
- 降低 `context_length` (默认8192)
- 减少 `n_threads` 或使用GPU版本
- 尝试更小的模型 (Q3_K_M)

### 内存不足
- 使用更小的量化模型 (Q3_K_M)
- 关闭其他应用
- 增加系统内存到16GB+

### Live2D模型显示异常
- 检查模型文件是否完整
- 确认OpenGL版本 >= 3.3
- 更新显卡驱动

## 📚 技术文档

详细实现方案请参考：[实现计划.md](docs/implementation-plan.md)

### 架构设计
- [系统架构](docs/architecture.md)
- [模块说明](docs/modules.md)
- [API文档](docs/api.md)

## 🤝 贡献

欢迎贡献！你可以：

1. 提交Issue报告bug
2. 提出新的功能建议
3. 提交Pull Request
4. 分享你的Live2D模型配置

## 📜 许可证

MIT License - 详见 [LICENSE](LICENSE)

## 🙏 致谢

本项目使用了以下优秀的开源项目：

- [Live2D Cubism](https://www.live2d.com/) - 2D角色渲染
- [MediaPipe](https://google.github.io/mediapipe/) - 面部识别
- [llama.cpp](https://github.com/ggerganov/llama.cpp) - LLM推理
- [whisper.cpp](https://github.com/ggerganov/whisper.cpp) - 语音识别
- [VITS](https://github.com/jaywalnut310/vits) - 语音合成
- [Qt](https://www.qt.io/) - UI框架
- [OpenCV](https://opencv.org/) - 计算机视觉

## 📮 联系方式

- Issues: [GitHub Issues](https://github.com/yourname/virtual-girlfriend/issues)
- Discussions: [GitHub Discussions](https://github.com/yourname/virtual-girlfriend/discussions)

---

Made with ❤️ by the Virtual Girlfriend community
