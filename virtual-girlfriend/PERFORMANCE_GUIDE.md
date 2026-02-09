# 性能优化指南 - i5-13420H + 16GB RAM

## 💻 你的硬件配置

```
CPU: Intel Core i5-13420H (8核12线程)
     - 4个性能核 (P-Core) @ 2.5-4.6 GHz
     - 4个能效核 (E-Core) @ 1.8-3.4 GHz
RAM: 16GB
GPU: 集成显卡 (Intel UHD Graphics)
```

**评估**: 这套配置完全可以流畅运行Qwen2.5-7B！⭐⭐⭐⭐⭐

---

## ⚙️ 当前优化配置

### config.json设置

```json
{
  "llm": {
    "model_path": "resources/models/qwen2.5-7b-instruct-q4_k_m.gguf",
    "context_length": 4096,        // 平衡内存和性能
    "temperature": 0.8,
    "top_p": 0.9,
    "n_threads": 12,                // 使用所有逻辑核心 ✅
    "n_batch": 512,                 // 批处理大小优化 ✅
    "use_mmap": true,               // 内存映射加载 ✅
    "f16_kv": true,                 // 半精度KV缓存 ✅
    "numa": -1                      // NUMA自动策略
  },
  "emotion": {
    "detection_fps": 15             // 降低表情识别帧率 ✅
  }
}
```

---

## 📊 预期性能指标

### 对话性能
```
首字延迟: 2-3秒
生成速度: 8-15 tokens/秒
平均回复时间: 5-8秒（50字回复）
```

### 资源占用
```
内存占用: ~8GB (含LLM)
CPU占用: 30-50% (推理时)
CPU占用: 5-10% (空闲时)
```

### 各模块性能
```
LLM推理: 2-3秒启动，8-15 t/s
表情识别: 15 FPS流畅运行
语音识别: <1秒
语音合成: <0.5秒 (Edge-TTS云端)
```

---

## 🚀 进一步优化建议

### 1. 如果觉得LLM太慢

#### 方案A: 减少上下文长度
```json
"context_length": 2048  // 从4096降到2048
```
**效果**: 首字延迟减少20-30%

#### 方案B: 使用更小的模型
```json
"model_path": "resources/models/qwen2.5-3b-instruct-q4_k_m.gguf"
```
**效果**:
- 首字延迟: 1-2秒
- 生成速度: 15-25 tokens/秒
- 内存占用: ~5GB

#### 方案C: 启用流式输出
在代码中实现逐token显示，提升用户体验：
```cpp
// 用户看到第一个字只需2秒，而不是等5秒
connect(llm, &LLMEngine::tokenGenerated,
        ui, &UI::appendToken);
```

---

### 2. 如果内存紧张

#### 减少KV缓存
```json
"f16_kv": true,        // 已启用，保持不变
"context_length": 2048 // 降低到2048
```

#### 关闭表情识别
```json
"emotion": {
  "enabled": false  // 节省~500MB内存
}
```

---

### 3. 提升多任务性能

你的CPU有P-Core（性能核）和E-Core（能效核），可以这样优化：

```cpp
// 设置线程亲和性，LLM使用P-Core
SetThreadAffinityMask(llmThread, 0xF);  // 使用前4个性能核
```

**或者简单地**:
```json
"n_threads": 8  // 只使用性能核，避免E-Core拖慢
```

---

### 4. 表情识别优化

#### 降低检测帧率
```json
"detection_fps": 10  // 从15降到10，节省CPU
```

#### 跳帧检测
```cpp
// 每3帧检测一次，减少75%计算
if (frameCount % 3 == 0) {
    detectEmotion(frame);
}
```

---

### 5. 启动速度优化

#### 延迟加载模型
```cpp
// 不要在启动时加载所有模型
// 应用启动后再加载

Application::initialize() {
    // 1. 先加载UI
    initUI();

    // 2. 后台加载LLM
    QThread::create([=]() {
        loadLLM();
    })->start();
}
```

#### 使用更小的量化版本
```json
// Q4_K_M -> Q3_K_M (稍慢但更小)
// 或 Q5_K_M (稍大但更快)
```

---

## 🎮 游戏模式优化

如果你想在运行游戏时同时使用虚拟女友：

### 低负载模式
```json
{
  "llm": {
    "n_threads": 4,          // 减少线程占用
    "context_length": 2048
  },
  "emotion": {
    "enabled": false,        // 关闭表情识别
    "detection_fps": 5
  }
}
```

### 后台运行优先级
```cpp
// 设置进程优先级为"低"
SetPriorityClass(GetCurrentProcess(), IDLE_PRIORITY_CLASS);
```

---

## 📈 性能监控

### 查看实时性能
```cpp
// 添加到代码中
void PerformanceMonitor::update() {
    qDebug() << "FPS:" << live2D->getFPS();
    qDebug() << "LLM Speed:" << llm->getTokensPerSec() << "t/s";
    qDebug() << "Memory:" << getMemoryUsage() << "MB";
}
```

### Windows任务监视器
```
打开任务管理器 > 性能
观察:
- CPU: 推理时应该<50%
- 内存: 应该<10GB
- GPU: 集成显卡使用率低
```

---

## 🔧 高级优化

### 1. 编译优化

确保使用Release模式编译：
```bash
cmake --build . --config Release
```

启用编译器优化：
```cmake
# CMakeLists.txt
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /O2 /GL")
```

### 2. CPU指令集优化

你的i5-13420H支持AVX2，可以启用：
```cmake
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /march=haswell")
```

### 3. 大页面内存（Windows）
```powershell
# 以管理员身份运行
Enable-WindowsOptionalFeature -Online -FeatureName Client-DeviceLock
```

---

## ⚠️ 常见性能问题

### 问题1: 首次回复很慢（>5秒）
**原因**: 模型冷启动
**解决**:
- 预热模型（启动时生成一次dummy回复）
- 使用更小的context_length

### 问题2: 长时间运行变慢
**原因**: 内存碎片或上下文累积
**解决**:
- 定期清理对话历史（保持<20轮）
- 重启应用

### 问题3: CPU占用过高（>80%）
**原因**: n_threads设置过高
**解决**:
```json
"n_threads": 8  // 留4个核心给系统
```

### 问题4: 内存持续增长
**原因**: 对话历史无限制增长
**解决**:
```json
"chat_history_size": 20  // 限制历史长度
```

---

## 🎯 推荐配置文件

### 日常使用（均衡）⭐
```json
{
  "llm": {
    "model_path": "qwen2.5-7b-instruct-q4_k_m.gguf",
    "n_threads": 12,
    "context_length": 4096,
    "use_mmap": true,
    "f16_kv": true
  },
  "emotion": {
    "enabled": true,
    "detection_fps": 15
  }
}
```

### 极速模式（响应快）
```json
{
  "llm": {
    "model_path": "qwen2.5-3b-instruct-q4_k_m.gguf",
    "n_threads": 12,
    "context_length": 2048
  },
  "emotion": {
    "detection_fps": 10
  }
}
```

### 省资源模式（后台运行）
```json
{
  "llm": {
    "model_path": "qwen2.5-7b-instruct-q4_k_m.gguf",
    "n_threads": 6,
    "context_length": 2048
  },
  "emotion": {
    "enabled": false
  }
}
```

---

## 📝 性能测试

### 测试脚本
```bash
# 测试LLM推理速度
python test_llm_speed.py

# 测试表情识别性能
python test_emotion_fps.py

# 测试内存占用
python test_memory_usage.py
```

### 预期结果
```
✅ Qwen2.5-7B推理速度: 8-15 t/s
✅ 首字延迟: 2-3秒
✅ 表情识别: 15 FPS
✅ 总内存: <10GB
✅ CPU峰值: <70%
```

---

## 💡 最后的建议

1. **优先使用Qwen2.5-7B** - 你的配置完全够用
2. **启用Edge-TTS** - 云端TTS，零资源消耗
3. **保持context_length=4096** - 平衡性能和质量
4. **使用所有12个线程** - 最大化CPU利用率
5. **定期清理对话历史** - 防止内存泄漏

---

**你的配置可以很流畅地运行这个项目！放心使用吧！🚀**
