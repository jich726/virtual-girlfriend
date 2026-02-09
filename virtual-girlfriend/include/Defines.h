#ifndef DEFINES_H
#define DEFINES_H

#include <QtCore/QtGlobal>

// 版本信息
#define APP_VERSION "1.0.0"
#define APP_NAME "Virtual Girlfriend"

// 性能常量
#define LIVE2D_TARGET_FPS 60
#define EMOTION_DETECTION_FPS 15
#define EMOTION_SMOOTHING_WINDOW 10
#define MIN_STABLE_FRAMES 5

// 对话配置
#define MAX_HISTORY_SIZE 20
#define DEFAULT_CONTEXT_LENGTH 4096
#define DEFAULT_TEMPERATURE 0.8f
#define DEFAULT_TOP_P 0.9f

// 路径常量
#define LIVE2D_MODEL_PATH "resources/live2d/Haru/"
#define PROMPTS_PATH "resources/prompts/"
#define MODELS_PATH "resources/models/"

// 音频配置
#define AUDIO_SAMPLE_RATE 16000
#define AUDIO_CHANNELS 1

// 调试宏
#ifdef QT_DEBUG
    #define DBG_PRINT(msg) qDebug() << "[DEBUG]" << msg
    #define DBG_WARN(msg) qWarning() << "[WARN]" << msg
#else
    #define DBG_PRINT(msg)
    #define DBG_WARN(msg)
#endif

#endif // DEFINES_H
