#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QListWidget;
class QStackedWidget;
class SetupPage;
class ResultsPage;
class AnalysisEngine;
class QPushButton;
class QStatusBar;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void runAnalysis();

private:
    void createSidebar();
    void onAnalysisFinished(const QVector<QString> &paramNames, const QVector<double> &st_indices);

    QListWidget *sidebar;
    QStackedWidget *stackedWidget;
    SetupPage *setupPage;
    ResultsPage *resultsPage;
    AnalysisEngine *analysisEngine;
    QPushButton *runButton;
};
#endif // MAINWINDOW_H
