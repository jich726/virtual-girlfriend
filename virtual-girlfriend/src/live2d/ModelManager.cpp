#include "ModelManager.h"

namespace VG {

ModelManager::ModelManager(QObject* parent)
    : QObject(parent)
{
}

ModelManager::~ModelManager()
{
}

bool ModelManager::loadModel(const QString& modelPath)
{
    Q_UNUSED(modelPath);
    // TODO: 实现模型加载
    return false;
}

QString ModelManager::getModelName() const
{
    return m_modelName;
}

QString ModelManager::getModelPath() const
{
    return m_modelPath;
}

bool ModelManager::validateModel(const QString& modelPath)
{
    Q_UNUSED(modelPath);
    // TODO: 实现模型验证
    return false;
}

} // namespace VG
