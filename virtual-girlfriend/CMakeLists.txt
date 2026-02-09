cmake_minimum_required(VERSION 3.16)
project(VirtualGirlfriend VERSION 1.0.0 LANGUAGES CXX)

# C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt setup
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt6
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Widgets Concurrent Network OpenGLWidgets Multimedia)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Widgets Concurrent Network OpenGLWidgets Multimedia)

# Find OpenCV (暂时注释掉，后续使用)
# find_package(OpenCV REQUIRED)

# llama.cpp setup - 使用预编译DLL
set(LLAMA_CPP_DIR ${CMAKE_SOURCE_DIR}/third_party/llama.cpp)
set(LLAMA_PREBUILT_DIR ${CMAKE_SOURCE_DIR}/third_party/llama-b7879-bin-win-cpu-x64)

# 检查预编译库是否存在
if(EXISTS ${LLAMA_PREBUILT_DIR}/llama.dll)
    message(STATUS "Found llama.cpp prebuilt DLL: ${LLAMA_PREBUILT_DIR}")
    set(LLAMA_USE_PREBUILT ON)
elseif(EXISTS ${LLAMA_CPP_DIR})
    message(STATUS "Found llama.cpp source: ${LLAMA_CPP_DIR}")
    message(WARNING "Prebuilt DLL not found, using stub implementation")
    set(LLAMA_USE_PREBUILT OFF)
else()
    message(WARNING "llama.cpp not found")
    set(LLAMA_USE_PREBUILT OFF)
endif()

# Include directories
include_directories(
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/core
    ${CMAKE_SOURCE_DIR}/src/dialogue
    ${CMAKE_SOURCE_DIR}/src/ui
    ${CMAKE_SOURCE_DIR}/src/voice
    ${CMAKE_SOURCE_DIR}/third_party/live2d/include
    ${LLAMA_CPP_DIR}/include
    ${LLAMA_CPP_DIR}/ggml/include
    ${CMAKE_SOURCE_DIR}/third_party/whisper.cpp
    # ${OpenCV_INCLUDE_DIRS}
)

# Source files
set(SOURCES
    src/main.cpp
    src/core/Application.cpp
    src/core/EventBus.cpp
    src/core/Config.cpp
    # src/live2d/Live2DRenderer.cpp  # Live2D未实现
    # src/live2d/ModelManager.cpp     # Live2D未实现
    # src/live2d/MotionManager.cpp    # Live2D未实现
    # src/emotion/FaceDetector.cpp    # 表情识别未实现
    # src/emotion/EmotionRecognizer.cpp  # 表情识别未实现
    # src/emotion/EmotionState.cpp     # 表情识别未实现
    # src/voice/ASREngine.cpp          # 语音功能未实现
    # src/voice/TTSEngine.cpp          # 语音功能未实现
    src/dialogue/ChatManager.cpp
    src/dialogue/PromptTemplate.cpp
    src/dialogue/LLMEngine.cpp        # 本地LLM实现
    src/dialogue/LLMEngineAPI.cpp     # API LLM实现
    # src/dialogue/LLMEngineStub.cpp  # 禁用模拟实现
    src/ui/MainWindow.cpp
    src/ui/ChatWidget.cpp
    src/ui/ControlPanel.cpp
)

# Header files
set(HEADERS
    src/core/Application.h
    src/core/EventBus.h
    src/core/Config.h
    # src/live2d/Live2DRenderer.h  # Live2D未实现
    # src/live2d/ModelManager.h     # Live2D未实现
    # src/live2d/MotionManager.h    # Live2D未实现
    # src/emotion/FaceDetector.h    # 表情识别未实现 - 依赖OpenCV和Qt Multimedia
    # src/emotion/EmotionRecognizer.h  # 表情识别未实现 - 依赖OpenCV
    # src/emotion/EmotionState.h     # 表情识别未实现
    # src/voice/ASREngine.h          # 语音功能未实现 - 依赖Qt Multimedia
    # src/voice/TTSEngine.h          # 语音功能未实现 - 依赖Qt Multimedia
    src/dialogue/ChatManager.h
    src/dialogue/LLMEngine.h
    src/dialogue/LLMEngineAPI.h
    src/dialogue/PromptTemplate.h
    src/ui/MainWindow.h
    src/ui/ChatWidget.h
    src/ui/ControlPanel.h
    include/Defines.h
    include/Types.h
)

# Create executable
add_executable(${PROJECT_NAME}
    ${SOURCES}
    ${HEADERS}
)

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Concurrent
    Qt${QT_VERSION_MAJOR}::Network
    # Qt${QT_VERSION_MAJOR}::OpenGLWidgets  # 暂时注释，Live2D未实现
    # Qt${QT_VERSION_MAJOR}::Multimedia      # 暂时注释，语音功能未实现
    # ${OpenCV_LIBS}                         # 暂时注释，表情识别未实现
    # OpenGL::GL                             # 暂时注释，Live2D未实现
)

# Link llama.cpp if available
if(LLAMA_USE_PREBUILT)
    # 使用预编译DLL
    target_link_libraries(${PROJECT_NAME} PRIVATE
        ${LLAMA_PREBUILT_DIR}/llama.dll
        ${LLAMA_PREBUILT_DIR}/ggml.dll
    )
    message(STATUS "Using prebuilt llama.dll")
elseif(EXISTS ${LLAMA_CPP_DIR})
    # 如果没有预编译库，使用源码（需要编译）
    # add_subdirectory(${LLAMA_CPP_DIR} EXCLUDE_FROM_ALL)
    # target_link_libraries(${PROJECT_NAME} PRIVATE llama)
    message(STATUS "llama.cpp source found but prebuilt DLL missing")
endif()

# Windows specific settings
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE ON
        )
    # Copy Qt DLLs
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${Qt6_DIR}/../../../bin"
        $<TARGET_FILE_DIR:${PROJECT_NAME}>
    )

    # Copy llama.cpp DLLs if using prebuilt
    if(LLAMA_USE_PREBUILT)
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${LLAMA_PREBUILT_DIR}/llama.dll"
                $<TARGET_FILE_DIR:${PROJECT_NAME}>/llama.dll
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${LLAMA_PREBUILT_DIR}/ggml.dll"
                $<TARGET_FILE_DIR:${PROJECT_NAME}>/ggml.dll
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${LLAMA_PREBUILT_DIR}/ggml-base.dll"
                $<TARGET_FILE_DIR:${PROJECT_NAME}>/ggml-base.dll
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${LLAMA_PREBUILT_DIR}/ggml-cpu-x64.dll"
                $<TARGET_FILE_DIR:${PROJECT_NAME}>/ggml-cpu-x64.dll
            COMMENT "Copying llama.cpp DLLs"
        )
        message(STATUS "Will copy llama.cpp DLLs on build")
    endif()
endif()

# Install rules
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)

# Test executable for LLM (console mode for debug output)
add_executable(TestLLM
    test_llm.cpp
    src/dialogue/LLMEngine.cpp
    src/core/Config.cpp
    src/core/EventBus.cpp
)

target_link_libraries(TestLLM PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    ${LLAMA_PREBUILT_DIR}/llama.dll
    ${LLAMA_PREBUILT_DIR}/ggml.dll
)

# Test executable for API (Claude/OpenAI API test)
add_executable(TestAPI
    test_api.cpp
    src/dialogue/LLMEngineAPI.cpp
)

target_link_libraries(TestAPI PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Network
)

# Copy DLLs for test
if(LLAMA_USE_PREBUILT)
    add_custom_command(TARGET TestLLM POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${LLAMA_PREBUILT_DIR}/llama.dll"
            $<TARGET_FILE_DIR:TestLLM>/llama.dll
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${LLAMA_PREBUILT_DIR}/ggml.dll"
            $<TARGET_FILE_DIR:TestLLM>/ggml.dll
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${LLAMA_PREBUILT_DIR}/ggml-base.dll"
            $<TARGET_FILE_DIR:TestLLM>/ggml-base.dll
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${LLAMA_PREBUILT_DIR}/ggml-cpu-x64.dll"
            $<TARGET_FILE_DIR:TestLLM>/ggml-cpu-x64.dll
        COMMENT "Copying llama.cpp DLLs for TestLLM"
    )
endif()

# Resources
install(DIRECTORY resources/
    DESTINATION bin/resources
    FILES_MATCHING PATTERN "*.json" PATTERN "*.txt" PATTERN "*.gguf" PATTERN "*.bin"
)

# Copy Live2D models
install(DIRECTORY resources/live2d/
    DESTINATION bin/resources/live2d
)
