#include "ResultsPage.h"

#include <QtCharts/QChartView>
#include <QtCharts/QHorizontalBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QValueAxis>
#include <QtCharts/QBarCategoryAxis>
#include <QVBoxLayout>

ResultsPage::ResultsPage(QWidget *parent) : QWidget(parent)
{
    chart = new QChart();
    chart->setTitle("Total-Order (ST) Sensitivity Indices (Tornado Plot)");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    chartView = new QChartView(chart, this);
    chartView->setRenderHint(QPainter::Antialiasing);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(chartView);
}

void ResultsPage::displayResults(const QVector<QString> &paramNames, const QVector<double> &st_indices)
{
    chart->removeAllSeries();
    if (chart->axisY()) chart->removeAxis(chart->axisY());
    if (chart->axisX()) chart->removeAxis(chart->axisX());

    QHorizontalBarSeries *series = new QHorizontalBarSeries(chart);
    QBarSet *set = new QBarSet("ST Index", series);

    for (const double val : st_indices) {
        *set << val;
    }
    series->append(set);
    chart->addSeries(series);

    QBarCategoryAxis *axisY = new QBarCategoryAxis(chart);
    axisY->append(paramNames);
    chart->setAxisY(axisY, series);

    QValueAxis *axisX = new QValueAxis(chart);
    axisX->setRange(0, *std::max_element(st_indices.begin(), st_indices.end()) * 1.1);
    chart->setAxisX(axisX, series);

    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);
}
