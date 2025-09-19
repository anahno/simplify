#include "SetupPage.h"

#include <QTableWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFileDialog>
#include <QHeaderView>
#include <QLabel>

SetupPage::SetupPage(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // Create and add the groups to the main layout
    mainLayout->addWidget(createParameterGroup());
    mainLayout->addWidget(createModelConfigGroup());
    mainLayout->addStretch();
}

QGroupBox* SetupPage::createParameterGroup()
{
    QGroupBox *groupBox = new QGroupBox("Input Parameters");

    parameterTable = new QTableWidget(0, 3, this);
    parameterTable->setHorizontalHeaderLabels({"Parameter Name", "Minimum Value", "Maximum Value"});
    parameterTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    addParameterRow(); // Start with one parameter

    QPushButton *addButton = new QPushButton("Add");
    QPushButton *removeButton = new QPushButton("Remove");

    connect(addButton, &QPushButton::clicked, this, &SetupPage::addParameterRow);
    connect(removeButton, &QPushButton::clicked, this, &SetupPage::removeParameterRow);

    QHBoxLayout *buttonLayout = new QHBoxLayout;
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(removeButton);

    QVBoxLayout *groupLayout = new QVBoxLayout;
    groupLayout->addWidget(parameterTable);
    groupLayout->addLayout(buttonLayout);

    groupBox->setLayout(groupLayout);
    return groupBox;
}

QGroupBox* SetupPage::createModelConfigGroup()
{
    QGroupBox *groupBox = new QGroupBox("External Model Configuration");

    modelPathLineEdit = new QLineEdit();
    inputTemplatePathLineEdit = new QLineEdit();
    outputPathLineEdit = new QLineEdit();

    QVBoxLayout *groupLayout = new QVBoxLayout;
    groupLayout->addWidget(createPathInput("Model Script/Executable:", modelPathLineEdit));
    groupLayout->addWidget(createPathInput("Input Template File:", inputTemplatePathLineEdit));
    groupLayout->addWidget(createPathInput("Output File:", outputPathLineEdit));

    groupBox->setLayout(groupLayout);
    return groupBox;
}

QWidget* SetupPage::createPathInput(const QString &labelText, QLineEdit* lineEdit)
{
    QWidget *container = new QWidget();
    QHBoxLayout *layout = new QHBoxLayout(container);
    layout->setContentsMargins(0,0,0,0);
    layout->addWidget(new QLabel(labelText));
    layout->addWidget(lineEdit);
    QPushButton *browseButton = new QPushButton("Browse...");
    layout->addWidget(browseButton);

    if (labelText.startsWith("Model")) {
        connect(browseButton, &QPushButton::clicked, this, &SetupPage::browseModelPath);
    } else if (labelText.startsWith("Input")) {
        connect(browseButton, &QPushButton::clicked, this, &SetupPage::browseInputTemplatePath);
    } else {
        connect(browseButton, &QPushButton::clicked, this, &SetupPage::browseOutputPath);
    }

    return container;
}


QVector<Parameter> SetupPage::getParameters() const
{
    QVector<Parameter> params;
    for (int row = 0; row < parameterTable->rowCount(); ++row) {
        Parameter p;
        QTableWidgetItem* nameItem = parameterTable->item(row, 0);
        QTableWidgetItem* minItem = parameterTable->item(row, 1);
        QTableWidgetItem* maxItem = parameterTable->item(row, 2);

        if (nameItem && minItem && maxItem) {
            p.name = nameItem->text();
            p.min = minItem->text().toDouble();
            p.max = maxItem->text().toDouble();
            params.append(p);
        }
    }
    return params;
}

QString SetupPage::getModelPath() const { return modelPathLineEdit->text(); }
QString SetupPage::getInputTemplatePath() const { return inputTemplatePathLineEdit->text(); }
QString SetupPage::getOutputPath() const { return outputPathLineEdit->text(); }

void SetupPage::addParameterRow()
{
    int row = parameterTable->rowCount();
    parameterTable->insertRow(row);
    parameterTable->setItem(row, 0, new QTableWidgetItem("NewParam"));
    parameterTable->setItem(row, 1, new QTableWidgetItem("0.0"));
    parameterTable->setItem(row, 2, new QTableWidgetItem("1.0"));
}

void SetupPage::removeParameterRow()
{
    int currentRow = parameterTable->currentRow();
    if (currentRow >= 0) {
        parameterTable->removeRow(currentRow);
    }
}

void SetupPage::browseModelPath() {
    QString path = QFileDialog::getOpenFileName(this, "Select Model");
    if (!path.isEmpty()) modelPathLineEdit->setText(path);
}

void SetupPage::browseInputTemplatePath() {
    QString path = QFileDialog::getOpenFileName(this, "Select Input Template");
    if (!path.isEmpty()) inputTemplatePathLineEdit->setText(path);
}

void SetupPage::browseOutputPath() {
    QString path = QFileDialog::getOpenFileName(this, "Select Output File");
    if (!path.isEmpty()) outputPathLineEdit->setText(path);
}
