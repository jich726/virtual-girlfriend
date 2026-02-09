#ifndef EMOTIONRECOGNIZER_H
#define EMOTIONRECOGNIZER_H

#include <QObject>
#include <QThread>
#include <QTimer>
#include <QQueue>
// #include <opencv2/opencv.hpp>  // 暂时注释，OpenCV未集成
#include "Types.h"

// MediaPipe 前置声明（实际集成时需要替换）
namespace mediapipe {
    class FaceMesh;
}

namespace VG {

/**
 * @brief 情绪识别器
 * 从人脸图像中识别情绪
 */
class EmotionRecognizer : public QObject {
    Q_OBJECT

public:
    explicit EmotionRecognizer(QObject* parent = nullptr);
    ~EmotionRecognizer();

    // 启动识别
    bool start();

    // 停止识别
    void stop();

    // 是否正在运行
    bool isRunning() const { return m_running; }

    // 处理帧（返回识别结果）
    EmotionResult recognize(const cv::Mat& frame);

signals:
    void emotionRecognized(EmotionResult result);

private slots:
    void processFrame();

private:
    // 初始化MediaPipe
    bool initializeMediaPipe();

    // 提取面部特征点
    QVector<float> extractActionUnits(const cv::Mat& frame);

    // 根据动作单元分类情绪
    EmotionType classifyEmotion(const QVector<float>& actionUnits);

    // 平滑情绪结果
    EmotionResult smoothEmotion(EmotionResult raw);

private:
    mediapipe::FaceMesh* m_faceMesh;
    QTimer* m_timer;

    // 平滑窗口
    QQueue<EmotionResult> m_emotionHistory;
    const int MAX_HISTORY = EMOTION_SMOOTHING_WINDOW;

    // 稳定帧计数
    int m_stableFrames;
    EmotionType m_currentEmotion;

    bool m_running;
};

} // namespace VG

#endif // EMOTIONRECOGNIZER_H
