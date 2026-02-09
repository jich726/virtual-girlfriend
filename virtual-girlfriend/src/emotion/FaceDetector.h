#ifndef FACEDETECTOR_H
#define FACEDETECTOR_H

#include <QObject>
// #include <QCamera>  // Qt Multimedia disabled
// #include <QVideoSink>  // Qt Multimedia disabled
#include <QImage>
#include <QMutex>
// #include <opencv2/opencv.hpp>  // OpenCV not integrated

namespace VG {

/**
 * @brief 人脸检测器
 * 使用摄像头捕获画面并检测人脸
 */
class FaceDetector : public QObject {
    Q_OBJECT

public:
    explicit FaceDetector(QObject* parent = nullptr);
    ~FaceDetector();

    // 启动摄像头
    bool start(int cameraId = 0);

    // 停止摄像头
    void stop();

    // 是否正在运行
    bool isRunning() const { return m_running; }

    // 获取最新帧
    cv::Mat getLatestFrame() const;

signals:
    void frameReady(const cv::Mat& frame);
    void error(const QString& message);

private slots:
    void onVideoFrameChanged();

private:
    QCamera* m_camera;
    QVideoSink* m_videoSink;
    cv::Mat m_latestFrame;
    QMutex m_frameMutex;
    bool m_running;
};

} // namespace VG

#endif // FACEDETECTOR_H
