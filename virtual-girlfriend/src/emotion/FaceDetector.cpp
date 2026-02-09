#include "FaceDetector.h"

namespace VG {

FaceDetector::FaceDetector(QObject* parent)
    : QObject(parent)
    , m_camera(nullptr)
    , m_videoSink(nullptr)
    , m_running(false)
{
}

FaceDetector::~FaceDetector()
{
}

bool FaceDetector::start(int cameraId)
{
    Q_UNUSED(cameraId);
    // TODO: 实现摄像头启动
    m_running = true;
    return false;
}

void FaceDetector::stop()
{
    m_running = false;
    // TODO: 实现摄像头停止
}

cv::Mat FaceDetector::getLatestFrame() const
{
    return m_latestFrame;
}

void FaceDetector::onVideoFrameChanged()
{
    // TODO: 处理视频帧
}

} // namespace VG
