#ifndef PROMPTTEMPLATE_H
#define PROMPTTEMPLATE_H

#include <QObject>
#include <QString>
#include <QMap>
#include "Types.h"
#include "Defines.h"

namespace VG {

/**
 * @brief 提示词模板管理器
 * 管理不同情绪的提示词模板
 */
class PromptTemplate : public QObject {
    Q_OBJECT

public:
    explicit PromptTemplate(QObject* parent = nullptr);
    ~PromptTemplate();

    // 加载所有模板
    bool loadTemplates(const QString& templatesPath = PROMPTS_PATH);

    // 获取情绪对应的模板
    QString getTemplate(EmotionType emotion) const;

    // 设置默认模板（当没有特定情绪模板时使用）
    void setDefaultTemplate(const QString& tmpl) { m_defaultTemplate = tmpl; }

    // 检查是否有特定情绪的模板
    bool hasTemplate(EmotionType emotion) const;

private:
    // 从文件加载模板
    QString loadTemplateFromFile(const QString& filePath) const;

private:
    QMap<EmotionType, QString> m_templates;
    QString m_defaultTemplate;
    QString m_templatesPath;
};

} // namespace VG

#endif // PROMPTTEMPLATE_H
