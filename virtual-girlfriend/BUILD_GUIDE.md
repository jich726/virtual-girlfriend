# 构建和测试指南

## 📋 当前进度

✅ **基础框架已完成！**

已实现的模块：
- ✅ Config - 配置管理
- ✅ EventBus - 事件总线
- ✅ MainWindow - 主窗口
- ✅ ChatWidget - 聊天窗口
- ✅ ControlPanel - 控制面板
- ✅ Application - 应用程序主类

待实现的模块（空实现）：
- ⏳ LLMEngine - LLM推理引擎
- ⏳ Live2DRenderer - Live2D渲染器
- ⏳ EmotionRecognizer - 表情识别
- ⏳ ASREngine/TTSEngine - 语音引擎

---

## 🔨 第一步：安装Qt 6

### Windows

1. **下载Qt 6**
   - 访问：https://www.qt.io/download-qt-installer
   - 下载开源版在线安装程序
   - 运行安装程序

2. **安装组件**
   - 选择 **Qt 6.x** (推荐 Qt 6.6 或更高)
   - 选择 **MinGW 64-bit** 编译器
   - 或选择 **MSVC 2022 64-bit**
   - 确保勾选 **Qt Charts** (可选)

3. **环境变量**
   安装程序通常会自动设置。如果需要手动设置：
   ```
   QT_DIR=C:\Qt\6.x.x\mingw_64
   PATH=%QT_DIR%\bin;%PATH%
   ```

### 验证安装

打开命令提示符：
```bash
qmake --version
```
应该显示Qt版本信息。

---

## 🔨 第二步：安装CMake

1. **下载CMake**
   - 访问：https://cmake.org/download/
   - 下载 Windows x64 Installer
   - 安装时选择 "Add CMake to the system PATH"

2. **验证安装**
   ```bash
   cmake --version
   ```

---

## 🔨 第三步：编译项目

### 方式A：使用Qt Creator（推荐）⭐

1. **打开Qt Creator**

2. **打开项目**
   - File -> Open File or Project
   - 选择 `D:\dev\virtual-girlfriend\CMakeLists.txt`

3. **配置项目**
   - 选择编译套件（Kit）
     - MinGW 或 MSVC 都可以
   - 点击 "Configure Project"

4. **构建**
   - 点击左下角的锤子图标（Build）
   - 或按 `Ctrl+B`

5. **运行**
   - 点击绿色三角形（Run）
   - 或按 `Ctrl+R`

### 方式B：使用命令行

```bash
# 1. 打开Qt命令提示符
# 开始菜单 -> Qt -> Qt 6.x.x (MinGW) -> Qt 6.x.x for Desktop

# 2. 进入项目目录
cd D:\dev\virtual-girlfriend

# 3. 创建构建目录
mkdir build
cd build

# 4. 配置项目
cmake .. -G "MinGW Makefiles"

# 5. 编译
cmake --build . --config Release

# 6. 运行
Release\VirtualGirlfriend.exe
```

### 方式C：使用Visual Studio

```bash
# 1. 打开 x64 Native Tools Command Prompt for VS 2022

# 2. 进入项目目录
cd D:\dev\virtual-girlfriend

# 3. 创建构建目录
mkdir build
cd build

# 4. 配置项目
cmake .. -G "Visual Studio 17 2022"

# 5. 编译
cmake --build . --config Release

# 6. 运行
Release\VirtualGirlfriend.exe
```

---

## 🐛 可能遇到的编译错误

### 错误1：找不到Qt6

```
CMake Error: Could not find Qt6
```

**解决方法**：
```bash
# 设置Qt路径
set Qt6_DIR=C:\Qt\6.x.x\mingw_64\lib\cmake\Qt6

# 或在cmake命令中指定
cmake .. -DQt6_DIR=C:\Qt\6.x.x\mingw_64\lib\cmake\Qt6
```

### 错误2：找不到OpenCV

```
CMake Error: Could not find OpenCV
```

**解决方法**：暂时注释掉CMakeLists.txt中的OpenCV部分

```cmake
# find_package(OpenCV REQUIRED)  # 注释掉这一行
# ${OpenCV_INCLUDE_DIRS}         # 注释掉相关引用
# ${OpenCV_LIBS}
```

### 错误3：MOC错误

```
moc error
```

**解决方法**：确保CMakeLists.txt中有：
```cmake
set(CMAKE_AUTOMOC ON)
```

---

## 📱 运行程序

### 首次运行

1. **确保配置文件存在**
   ```bash
   dir D:\dev\virtual-girlfriend\config.json
   ```

2. **运行程序**
   - 方式A：在Qt Creator中点击Run
   - 方式B：直接运行exe
     ```bash
     cd D:\dev\virtual-girlfriend\build
     Release\VirtualGirlfriend.exe
     ```

3. **预期效果**
   - 应该看到一个窗口
   - 左侧：灰色占位区域（Live2D将在这里）
   - 右侧：聊天窗口和控制面板
   - 可以在输入框输入文字并点击发送

---

## 🧪 测试功能

### 基础UI测试

1. **测试聊天窗口**
   - 在输入框输入文字
   - 点击"发送"按钮
   - 应该看到消息显示在聊天区域

2. **测试控制面板**
   - 点击"清空对话"按钮
   - 聊天历史应该被清空

3. **测试情绪显示**
   - 情绪标签应该显示"平静"
   - 颜色应该是粉色

---

## 🔍 调试技巧

### 查看调试输出

在Qt Creator中：
- 底部"Application Output"窗口会显示qDebug()输出

或者在命令行运行：
```bash
VirtualGirlfriend.exe > output.txt 2>&1
```

### 常见问题

**Q: 程序闪退**
- 检查config.json是否在正确位置
- 检查Qt库是否正确加载

**Q: 窗口显示异常**
- 确保Qt版本 >= 6.0
- 检查样式表语法

**Q: 中文乱码**
- 确保源文件保存为UTF-8编码
- 在Qt Creator中：Edit -> Select Encoding -> UTF-8

---

## 📊 当前功能状态

| 功能模块 | 状态 | 说明 |
|---------|------|------|
| **UI界面** | ✅ 可用 | 基本窗口和聊天功能 |
| **配置加载** | ✅ 可用 | 可以读取config.json |
| **事件系统** | ✅ 可用 | EventBus正常工作 |
| **Live2D** | ❌ 占位 | 显示灰色占位区域 |
| **LLM对话** | ❌ 占位 | 返回固定文本 |
| **表情识别** | ❌ 占位 | 未实现 |
| **语音** | ❌ 占位 | 未实现 |

---

## 🎯 下一步

现在你可以：

1. **运行并测试UI** - 确保基本功能正常
2. **实现LLM集成** - 添加llama.cpp支持
3. **集成Live2D** - 添加Live2D渲染
4. **添加表情识别** - 集成MediaPipe

---

## 💡 提示

- **第一次编译可能需要较长时间**（10-30分钟）
- **确保有足够的磁盘空间**（至少2GB用于编译产物）
- **使用Release模式**以获得最佳性能

---

## 🆘 需要帮助？

如果遇到问题：
1. 检查Qt版本是否 >= 6.0
2. 检查CMake版本是否 >= 3.16
3. 确保所有依赖已正确安装
4. 查看编译输出中的错误信息

---

**现在开始编译吧！祝你好运！🚀**
