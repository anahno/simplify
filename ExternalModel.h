#ifndef EXTERNALMODEL_H
#define EXTERNALMODEL_H

#include <QString>
#include <QVector>
#include "SetupPage.h" // For Parameter struct

class ExternalModel
{
public:
    ExternalModel(const QString &modelPath, const QString &inputTemplatePath, const QString &outputPath);
    double run(const QVector<double> &paramValues, const QVector<Parameter> &params);

private:
    QString modelPath;
    QString inputTemplatePath;
    QString outputPath;
};

#endif // EXTERNALMODEL_H
