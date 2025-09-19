#ifndef SETUPPAGE_H
#define SETUPPAGE_H

#include <QWidget>
#include <QVector>
#include <QString>

class QTableWidget;
class QLineEdit;
class QPushButton;

struct Parameter {
    QString name;
    double min;
    double max;
};

class SetupPage : public QWidget
{
    Q_OBJECT

public:
    explicit SetupPage(QWidget *parent = nullptr);
    QVector<Parameter> getParameters() const;
    QString getModelPath() const;
    QString getInputTemplatePath() const;
    QString getOutputPath() const;

private slots:
    void addParameterRow();
    void removeParameterRow();
    void browseModelPath();
    void browseInputTemplatePath();
    void browseOutputPath();

private:
    QGroupBox* createParameterGroup();
    QGroupBox* createModelConfigGroup();
    QWidget* createPathInput(const QString &labelText, QLineEdit* &lineEdit);

    QTableWidget *parameterTable;
    QLineEdit *modelPathLineEdit;
    QLineEdit *inputTemplatePathLineEdit;
    QLineEdit *outputPathLineEdit;
};

#endif // SETUPPAGE_H
