#ifndef LIVE2DRENDERER_H
#define LIVE2DRENDERER_H

// #include <QOpenGLWidget>  // OpenGL disabled - Live2D not implemented
#include <QWidget>
#include <QTimer>
#include <QSharedPointer>
#include <QMouseEvent>
#include <QPaintEvent>
#include "Types.h"

// Live2D SDK 前置声明（实际集成时需要替换为真实头文件）
namespace Csm {
    class CubismUserModel;
}

namespace VG {

/**
 * @brief Live2D渲染器
 * 负责渲染Live2D模型和处理动作
 */
class Live2DRenderer : public QWidget {  // Changed from QOpenGLWidget to QWidget
    Q_OBJECT

public:
    explicit Live2DRenderer(QWidget* parent = nullptr);
    ~Live2DRenderer();

    // 初始化Live2D模型
    bool initialize(const QString& modelPath);

    // 设置情绪（触发对应动作）
    void setEmotion(EmotionType emotion);

    // 设置眼球跟随参数（-1到1）
    void setEyeFollow(float x, float y);

    // 开始/停止自动动作
    void setAutoBlink(bool enabled);
    void setAutoBreathe(bool enabled);

signals:
    void emotionTriggered(EmotionType emotion);

protected:
    // OpenGL相关 - 暂时禁用
    // void initializeGL() override;
    // void resizeGL(int w, int h) override;
    // void paintGL() override;

    // 鼠标事件（用于交互）
    void mouseMoveEvent(QMouseEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void paintEvent(QPaintEvent* event) override;  // Standard QWidget paint event

private slots:
    void onUpdate();

private:
    // Live2D内部更新
    void updateModel(float deltaTime);

    // 触发情绪动作
    void playEmotionMotion(EmotionType emotion);

private:
    Csm::CubismUserModel* m_model;
    QTimer* m_updateTimer;

    // 情绪到动作的映射
    QMap<EmotionType, QString> m_emotionToMotion;

    // 自动动作标志
    bool m_autoBlink;
    bool m_autoBreathe;

    // 眼动跟随
    float m_eyeX;
    float m_eyeY;

    // 当前情绪
    EmotionType m_currentEmotion;
};

} // namespace VG

#endif // LIVE2DRENDERER_H
