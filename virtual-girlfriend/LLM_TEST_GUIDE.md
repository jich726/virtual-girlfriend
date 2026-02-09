# LLM对话引擎 - 测试指南

## ✅ 已完成的工作

### 核心实现
- ✅ **LLMEngine类** - 完整的llama.cpp集成
  - 模型加载和初始化
  - 文本生成（支持停止词）
  - 采样参数控制（temperature, top-p, top-k）
  - 线程安全设计

- ✅ **ChatManager类** - 对话管理
  - 加载情绪感知提示词
  - 构建完整对话提示
  - 管理对话历史
  - 连接LLM引擎

- ✅ **UI集成** - 完整连接
  - 聊天窗口输入
  - LLM生成回复
  - 显示在聊天界面

---

## 🚀 下一步：测试对话功能

### 步骤1：下载llama.cpp

由于网络原因，你需要手动下载llama.cpp：

#### 方式A：使用Git克隆
```bash
cd D:\dev\virtual-girlfriend\third_party

# 使用GitHub（如果可以访问）
git clone https://github.com/ggerganov/llama.cpp.git

# 或使用Gitee镜像（国内快）
git clone https://gitee.com/mirrors/llama-cpp.git llama.cpp
```

#### 方式B：浏览器下载
1. 访问：https://github.com/ggerganov/llama.cpp
2. 点击"Code" -> "Download ZIP"
3. 解压到：`D:\dev\virtual-girlfriend\third_party\llama.cpp`

---

### 步骤2：编译项目

#### 使用Qt Creator（推荐）

1. **打开Qt Creator**
2. **打开项目**
   - File -> Open File or Project
   - 选择 `D:\dev\virtual-girlfriend\CMakeLists.txt`

3. **配置项目**
   - 选择编译套件（MinGW或MSVC）
   - 点击"Configure Project"

4. **构建**
   - 点击锤子图标或按`Ctrl+B`

#### 使用命令行
```bash
cd D:\dev\virtual-girlfriend
mkdir build
cd build

cmake .. -G "MinGW Makefiles"
cmake --build . --config Release

# 运行
Release\VirtualGirlfriend.exe
```

---

### 步骤3：预期效果

#### 首次运行
```
初始化Virtual Girlfriend...
Initializing LLM engine...
Model path: resources/models/qwen2.5-7b-instruct-1m-q4_k_m.gguf
Loading model...
[加载进度显示...]
Model loaded successfully!
LLM engine initialized successfully!
```

#### 窗口显示
```
┌────────────────────────────────────────┐
│  Virtual Girlfriend - 小Q               │
├──────────────────┬─────────────────────┤
│                  │                     聊天 │
│   Live2D占位区   │  ┌─────────────────┐ │
│   (灰色背景)     │  │ 用户：你好      │ │
│                  │  │ 小Q：你好呀~   │ │
│                  │  └─────────────────┘ │
│                  │  [输入框] [发送]   │
│                  ├─────────────────────┤
│                  │    [控制面板]       │
└──────────────────┴─────────────────────┘
```

#### 对话测试
1. 在输入框输入："你好"
2. 点击"发送"按钮
3. 预期回复（2-3秒后）：
   ```
   小Q：你好呀，主人！今天过得怎么样？有没有想我呀~
   ```

---

## 🐛 常见问题

### 问题1：找不到llama.cpp
```
CMake Error: llama.cpp not found
```

**解决方法**：
- 确认llama.cpp已下载到`third_party/llama.cpp`
- 检查目录结构是否正确

### 问题2：找不到模型文件
```
Model file not found: resources/models/qwen2.5-7b-instruct-1m-q4_k_m.gguf
```

**解决方法**：
- 确认模型文件在正确位置
- 检查config.json中的路径是否正确

### 问题3：模型加载失败
```
Failed to load model!
```

**可能原因**：
- 模型文件损坏（重新下载）
- 内存不足（需要至少8GB可用内存）
- 模型文件格式不正确

### 问题4：编译错误
```
undefined reference to llama_*
```

**解决方法**：
- 确认llama.cpp已正确集成
- 检查CMakeLists.txt配置
- 确认llama.cpp已编译（应该是自动的）

---

## 📊 性能预期

| 指标 | 预期值 |
|------|--------|
| 模型加载时间 | 10-30秒 |
| 首字生成延迟 | 2-3秒 |
| 生成速度 | 8-15 tokens/秒 |
| 内存占用 | ~8GB（含模型） |
| CPU占用 | 30-50%（推理时） |

---

## 🎯 测试对话示例

### 示例1：打招呼
```
用户：你好
小Q：你好呀，主人！今天过得怎么样？有没有想我呀~
```

### 示例2：询问
```
用户：你喜欢什么
小Q：我喜欢和主人聊天，还喜欢听你讲有趣的事情呢~你有什么特别的爱好吗？
```

### 示例3：表达情感
```
用户：我今天很开心
小Q：真的吗？太棒啦！看到你这么开心我也好开心呢~发生什么好事了吗？
```

---

## 🔧 调试技巧

### 查看详细日志

在Qt Creator中：
- 底部"Application Output"窗口会显示qInfo()输出
- 查看加载进度和错误信息

### 查看模型参数

```cpp
// 在LLMEngine::initialize()中会输出：
qInfo() << "Model path:" << modelPath;
qInfo() << "Context length:" << contextLength;
qInfo() << "Vocab size:" << llama_n_vocab(m_model);
```

### 查看生成过程

```cpp
// 在LLMEngine::doInference()中会输出：
qInfo() << "Prompt tokens:" << tokens.size();
qInfo() << "Generated X characters";
```

---

## 📈 下一步优化

### 短期优化（可选）
1. **流式显示** - 逐token显示生成过程
2. **进度指示** - 显示"正在思考..."
3. **错误处理** - 更友好的错误提示
4. **性能优化** - 减少首字延迟

### 长期功能
- **多轮对话** - 保持对话上下文
- **情绪切换** - 根据用户情绪调整回复
- **语音输出** - 集成Edge-TTS
- **Live2D渲染** - 显示小Q的形象

---

## 🎉 成功标志

当你看到以下内容时，说明LLM引擎已成功集成：

✅ 控制台输出：
```
Initializing LLM engine...
Model path: resources/models/qwen2.5-7b-instruct-1m-q4_k_m.gguf
Loading model...
Model loaded successfully!
Vocab size: 152064
LLM engine initialized successfully!
```

✅ 窗口显示：
- 聊天窗口可以输入文字
- 点击发送后显示用户消息
- 2-3秒后显示小Q的回复
- 回复内容符合提示词风格

✅ 对话测试：
```
用户：你好
小Q：你好呀，主人！今天过得怎么样？有没有想我呀~
```

---

**现在开始测试吧！让小Q活起来！** 🚀

---

**文档最后更新**: 2025年1月29日
**维护者**: 纪诚
