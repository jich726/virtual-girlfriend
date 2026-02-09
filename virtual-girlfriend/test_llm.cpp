#include "src/dialogue/LLMEngine.h"
#include "src/core/Config.h"
#include <QCoreApplication>
#include <QDebug>
#include <QFile>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    qDebug() << "=== LLM Engine Test ===";

    // Check if model exists
    QString modelPath = "resources/models/qwen2.5-7b-instruct-1m-q4_k_m.gguf";
    if (!QFile::exists(modelPath)) {
        qCritical() << "Model file not found:" << modelPath;
        return 1;
    }
    qDebug() << "Model file found:" << modelPath;

    // Create LLM engine
    VG::LLMEngine llmEngine;
    qDebug() << "LLM Engine created";

    // Initialize
    qDebug() << "Initializing LLM engine...";
    if (!llmEngine.initialize(modelPath, 2048)) {
        qCritical() << "Failed to initialize LLM engine!";
        return 1;
    }
    qDebug() << "LLM engine initialized successfully!";

    // Test generation
    QString prompt = "你好，小Q！";
    qDebug() << "Generating response for prompt:" << prompt;
    qDebug() << "---";

    QString response = llmEngine.generate(prompt);
    qDebug() << "---";
    qDebug() << "Response:" << response;

    return 0;
}
