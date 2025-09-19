#ifndef ANALYSISENGINE_H
#define ANALYSISENGINE_H

#include <QObject>
#include <QVector>
#include <QString>
#include "SetupPage.h" // For Parameter struct

class AnalysisEngine : public QObject
{
    Q_OBJECT

public:
    explicit AnalysisEngine(QObject *parent = nullptr);

public slots:
    void startAnalysis(const QVector<Parameter> &params,
                       const QString &modelPath,
                       const QString &inputTemplatePath,
                       const QString &outputPath,
                       int numSamples);

signals:
    void analysisFinished(const QVector<QString> &paramNames, const QVector<double> &st_indices);
    void progressUpdated(int value, const QString &message);
};

#endif // ANALYSISENGINE_H
