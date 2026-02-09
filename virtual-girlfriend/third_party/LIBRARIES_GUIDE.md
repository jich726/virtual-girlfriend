# llama.cpp 集成指南

## 🔧 方法1：使用Git克隆（推荐）

### 方案A：从GitHub克隆
```bash
cd D:\dev\virtual-girlfriend\third_party
git clone https://github.com/ggerganov/llama.cpp.git
```

### 方案B：使用Gitee镜像（国内快）
```bash
cd D:\dev\virtual-girlfriend\third_party
git clone https://gitee.com/mirrors/llama-cpp.git llama.cpp
```

### 方案C：使用浏览器下载
1. 访问：https://github.com/ggerganov/llama.cpp
2. 点击"Code" -> "Download ZIP"
3. 解压到：`D:\dev\virtual-girlfriend\third_party\llama.cpp`

---

## 📦 方法2：手动下载（如果Git失败）

### Windows步骤

1. **下载llama.cpp**
   - 访问：https://github.com/ggerganov/llama.cpp/releases
   - 或直接下载最新版本ZIP

2. **解压到正确位置**
   ```
   解压到: D:\dev\virtual-girlfriend\third_party\llama\
   确保包含: include/ src/ CMakeLists.txt
   ```

3. **验证目录结构**
   ```
   third_party/llama.cpp/
   ├── include/
   │   ├── llama.h
   │   └── llama.hpp
   ├── src/
   │   ├── llama.cpp
   │   └── ...
   ├── examples/
   ├── CMakeLists.txt
   └── README.md
   ```

---

## 🔨 方法3：使用vcpkg安装

```bash
# 安装llama.cpp
vcpkg install llama:x64-windows

# 集成到项目
# 在CMakeLists.txt中添加：
# find_package(llama CONFIG REQUIRED)
# target_link_libraries(${PROJECT_NAME} PRIVATE llama::llama)
```

---

## ⚡ 快速开始

### 推荐方式：Git镜像

```bash
# 使用gitee镜像（国内速度快）
cd D:\dev\virtual-girlfriend\third_party
git clone https://gitee.com/mirrors/llama-cpp.git llama.cpp
```

### 或者直接下载

1. 访问这个链接直接下载ZIP：
   https://github.com/ggerganov/llama.cpp/archive/refs/heads/master.zip

2. 解压到：`D:\dev\virtual-girlfriend\third_party\`

3. 重命名文件夹为 `llama.cpp`

---

## ✅ 验证安装

运行以下命令验证：

```bash
# 检查目录存在
ls D:\dev\virtual-girlfriend\third_party\llama.cpp

# 应该看到：
# CMakeLists.txt
# include/
# src/
# examples/
# README.md
```

---

## 📝 下一步

下载完成后：
1. ✅ 继续实现LLMEngine类
2. ✅ 更新CMakeLists.txt
3. ✅ 测试模型加载

---

**下载完成后告诉我，我们继续实现LLM引擎！** 🚀
