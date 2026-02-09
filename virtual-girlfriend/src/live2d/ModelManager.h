#ifndef MODELMANAGER_H
#define MODELMANAGER_H

#include <QObject>
#include <QString>

namespace VG {

/**
 * @brief Live2D模型管理器
 * 负责加载和管理Live2D模型资源
 */
class ModelManager : public QObject {
    Q_OBJECT

public:
    explicit ModelManager(QObject* parent = nullptr);
    ~ModelManager();

    // 加载模型
    bool loadModel(const QString& modelPath);

    // 获取模型信息
    QString getModelName() const;
    QString getModelPath() const;

    // 检查模型文件完整性
    bool validateModel(const QString& modelPath);

private:
    QString m_modelPath;
    QString m_modelName;
};

} // namespace VG

#endif // MODELMANAGER_H
