#include "MainWindow.h"
#include "SetupPage.h"
#include "ResultsPage.h"
#include "AnalysisEngine.h"

#include <QListWidget>
#include <QStackedWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWidget>
#include <QPushButton>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // Create the central widget and main layout
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    QHBoxLayout *contentLayout = new QHBoxLayout();

    // Create the sidebar for navigation
    createSidebar();
    contentLayout->addWidget(sidebar);

    // Create the stacked widget to hold the pages
    stackedWidget = new QStackedWidget(this);
    setupPage = new SetupPage(this);
    resultsPage = new ResultsPage(this);
    stackedWidget->addWidget(setupPage);
    stackedWidget->addWidget(resultsPage);
    contentLayout->addWidget(stackedWidget);

    mainLayout->addLayout(contentLayout);

    // Create the Run button
    runButton = new QPushButton("Run Analysis", this);
    mainLayout->addWidget(runButton);

    // Set the central widget
    setCentralWidget(centralWidget);

    // Create analysis engine and status bar
    analysisEngine = new AnalysisEngine(this);
    setStatusBar(new QStatusBar(this));

    // Connect signals and slots
    connect(sidebar, &QListWidget::currentRowChanged, stackedWidget, &QStackedWidget::setCurrentIndex);
    connect(runButton, &QPushButton::clicked, this, &MainWindow::runAnalysis);
    connect(analysisEngine, &AnalysisEngine::analysisFinished, this, &MainWindow::onAnalysisFinished);
    connect(analysisEngine, &AnalysisEngine::progressUpdated, statusBar(), &QStatusBar::showMessage);

    // Set initial state
    sidebar->setCurrentRow(0);
    resize(800, 600);
}

MainWindow::~MainWindow()
{
}

void MainWindow::createSidebar()
{
    sidebar = new QListWidget(this);
    sidebar->addItem("Setup");
    sidebar->addItem("Results");
    sidebar->setMaximumWidth(150);
}

void MainWindow::runAnalysis()
{
    runButton->setEnabled(false);
    statusBar()->showMessage("Starting analysis...");

    // Get configuration from SetupPage
    QVector<Parameter> params = setupPage->getParameters();
    QString modelPath = setupPage->getModelPath();
    QString inputTemplatePath = setupPage->getInputTemplatePath();
    QString outputPath = setupPage->getOutputPath();
    int numSamples = 1024; // Hardcoded for now

    // Start the analysis
    analysisEngine->startAnalysis(params, modelPath, inputTemplatePath, outputPath, numSamples);
}

void MainWindow::onAnalysisFinished(const QVector<QString> &paramNames, const QVector<double> &st_indices)
{
    resultsPage->displayResults(paramNames, st_indices);
    stackedWidget->setCurrentWidget(resultsPage);
    runButton->setEnabled(true);
    statusBar()->showMessage("Analysis finished.", 5000);
}
