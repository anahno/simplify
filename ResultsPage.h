#ifndef RESULTSPAGE_H
#define RESULTSPAGE_H

#include <QWidget>
#include <QVector>
#include <QString>

QT_BEGIN_NAMESPACE
namespace QtCharts {
    class QChartView;
    class QChart;
}
QT_END_NAMESPACE

using namespace QtCharts;

class ResultsPage : public QWidget
{
    Q_OBJECT

public:
    explicit ResultsPage(QWidget *parent = nullptr);
    void displayResults(const QVector<QString> &paramNames, const QVector<double> &st_indices);

private:
    QChartView *chartView;
    QChart *chart;
};

#endif // RESULTSPAGE_H
