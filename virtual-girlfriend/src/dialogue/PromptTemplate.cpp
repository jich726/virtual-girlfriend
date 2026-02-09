#include "PromptTemplate.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>

namespace VG {

PromptTemplate::PromptTemplate(QObject* parent)
    : QObject(parent)
    , m_templatesPath(PROMPTS_PATH)
{
    // 自动加载所有模板
    loadTemplates(m_templatesPath);
    qDebug() << "PromptTemplate: Loaded" << m_templates.size() << "templates";
}

PromptTemplate::~PromptTemplate()
{
}

bool PromptTemplate::loadTemplates(const QString& templatesPath)
{
    m_templatesPath = templatesPath;

    qDebug() << "Loading prompt templates from:" << m_templatesPath;

    // 加载各种情绪的模板
    m_templates[EmotionType::Happy] = loadTemplateFromFile(m_templatesPath + "happy.txt");
    m_templates[EmotionType::Sad] = loadTemplateFromFile(m_templatesPath + "sad.txt");
    m_templates[EmotionType::Angry] = loadTemplateFromFile(m_templatesPath + "angry.txt");
    m_templates[EmotionType::Neutral] = loadTemplateFromFile(m_templatesPath + "default.txt");

    qDebug() << "Loaded templates:";
    qDebug() << "  - Happy:" << (m_templates[EmotionType::Happy].isEmpty() ? "EMPTY" : "OK (" + QString::number(m_templates[EmotionType::Happy].length()) + " chars)");
    qDebug() << "  - Sad:" << (m_templates[EmotionType::Sad].isEmpty() ? "EMPTY" : "OK (" + QString::number(m_templates[EmotionType::Sad].length()) + " chars)");
    qDebug() << "  - Angry:" << (m_templates[EmotionType::Angry].isEmpty() ? "EMPTY" : "OK (" + QString::number(m_templates[EmotionType::Angry].length()) + " chars)");
    qDebug() << "  - Neutral:" << (m_templates[EmotionType::Neutral].isEmpty() ? "EMPTY" : "OK (" + QString::number(m_templates[EmotionType::Neutral].length()) + " chars)");

    return true;
}

QString PromptTemplate::getTemplate(EmotionType emotion) const
{
    if (m_templates.contains(emotion)) {
        return m_templates.value(emotion);
    }
    return m_defaultTemplate;
}

// setDefaultTemplate() 已在头文件中内联定义

bool PromptTemplate::hasTemplate(EmotionType emotion) const
{
    return m_templates.contains(emotion);
}

QString PromptTemplate::loadTemplateFromFile(const QString& filePath) const
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Failed to open prompt file:" << filePath;
        return QString();
    }

    QTextStream in(&file);
    QString content = in.readAll();
    file.close();

    return content;
}

} // namespace VG
