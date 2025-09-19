#include "ExternalModel.h"
#include <QFile>
#include <QTextStream>
#include <QProcess>
#include <QTemporaryFile>
#include <QDebug>

ExternalModel::ExternalModel(const QString &modelPath, const QString &inputTemplatePath, const QString &outputPath)
    : modelPath(modelPath), inputTemplatePath(inputTemplatePath), outputPath(outputPath)
{
}

double ExternalModel::run(const QVector<double> &paramValues, const QVector<Parameter> &params)
{
    // 1. Read input template
    QFile templateFile(inputTemplatePath);
    if (!templateFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Could not open input template file:" << inputTemplatePath;
        return std::numeric_limits<double>::quiet_NaN();
    }
    QString inputContent = templateFile.readAll();
    templateFile.close();

    // 2. Replace placeholders
    for (int i = 0; i < params.size(); ++i) {
        inputContent.replace(QString("{%1}").arg(params[i].name), QString::number(paramValues[i]));
    }

    // 3. Write to temporary input file
    QTemporaryFile tempInputFile;
    if (tempInputFile.open()) {
        QTextStream out(&tempInputFile);
        out << inputContent;
        tempInputFile.close();

        // 4. Execute external model
        QProcess process;
        QStringList arguments;
        arguments << tempInputFile.fileName() << outputPath;
        process.start(modelPath, arguments);

        // 5. Wait for it to finish
        if (!process.waitForFinished()) {
            qWarning() << "External model execution failed:" << process.errorString();
            return std::numeric_limits<double>::quiet_NaN();
        }

        // 6. Parse result from output file
        QFile outputFile(outputPath);
        if (!outputFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qWarning() << "Could not open output file:" << outputPath;
            return std::numeric_limits<double>::quiet_NaN();
        }
        double result = outputFile.readAll().trimmed().toDouble();
        outputFile.close();

        return result;
    }

    qWarning() << "Could not create temporary input file.";
    return std::numeric_limits<double>::quiet_NaN();
}
