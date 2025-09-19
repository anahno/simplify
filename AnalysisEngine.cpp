#include "AnalysisEngine.h"
#include "Sobol.h"
#include "ExternalModel.h"

#include <QtConcurrent/QtConcurrent>
#include <QFuture>
#include <QFutureWatcher>
#include <QDebug>

#include <Eigen/Dense>

AnalysisEngine::AnalysisEngine(QObject *parent) : QObject(parent) {}

void AnalysisEngine::startAnalysis(const QVector<Parameter> &params,
                                   const QString &modelPath,
                                   const QString &inputTemplatePath,
                                   const QString &outputPath,
                                   int numSamples)
{
    int D = params.size();
    if (D == 0) {
        qWarning() << "No parameters to analyze.";
        return;
    }

    emit progressUpdated(0, "Generating Sobol samples...");

    // 1. Generate Sobol samples
    auto sobol_points_01 = Sobol::generate_points(2 * D, numSamples);

    // Scale samples to parameter ranges
    std::vector<std::vector<double>> scaled_points(numSamples, std::vector<double>(2 * D));
    for (int i = 0; i < numSamples; ++i) {
        for (int j = 0; j < D; ++j) {
            // Scale matrix A part
            scaled_points[i][j] = params[j].min + sobol_points_01[i][j] * (params[j].max - params[j].min);
            // Scale matrix B part
            scaled_points[i][j + D] = params[j].min + sobol_points_01[i][j + D] * (params[j].max - params[j].min);
        }
    }

    // Create matrices A, B, and C_i
    std::vector<QVector<double>> all_samples;
    all_samples.reserve(numSamples * (D + 2));

    // A and B matrices samples
    std::vector<QVector<double>> A_samples, B_samples;
    for (int i = 0; i < numSamples; ++i) {
        QVector<double> a_row(D), b_row(D);
        for(int j=0; j<D; ++j) {
            a_row[j] = scaled_points[i][j];
            b_row[j] = scaled_points[i][j+D];
        }
        A_samples.push_back(a_row);
        B_samples.push_back(b_row);
    }
    all_samples.insert(all_samples.end(), A_samples.begin(), A_samples.end());
    all_samples.insert(all_samples.end(), B_samples.begin(), B_samples.end());

    // C_i matrices samples
    for (int i = 0; i < D; ++i) {
        for (int j = 0; j < numSamples; ++j) {
            QVector<double> c_row = B_samples[j];
            c_row[i] = A_samples[j][i]; // Replace i-th column with A's
            all_samples.push_back(c_row);
        }
    }

    emit progressUpdated(20, "Running external model in parallel...");

    // 2. Run model in parallel
    ExternalModel model(modelPath, inputTemplatePath, outputPath);
    auto run_model = [model, params](const QVector<double>& p_values) mutable -> double {
        return model.run(p_values, params);
    };

    QFuture<double> future = QtConcurrent::map(all_samples, run_model);
    QFutureWatcher<double> *watcher = new QFutureWatcher<double>(this);
    connect(watcher, &QFutureWatcher<double>::finished, [this, watcher, future, params, numSamples, D]() {
        emit progressUpdated(80, "Calculating Sobol indices...");

        auto results = future.results();

        // 3. Calculate Sobol indices
        Eigen::VectorXd y_A(numSamples), y_B(numSamples);
        std::vector<Eigen::VectorXd> y_C(D, Eigen::VectorXd(numSamples));

        for(int i=0; i<numSamples; ++i) y_A(i) = results[i];
        for(int i=0; i<numSamples; ++i) y_B(i) = results[numSamples + i];
        for(int d=0; d<D; ++d) {
            for(int i=0; i<numSamples; ++i) {
                y_C[d](i) = results[numSamples * 2 + d * numSamples + i];
            }
        }

        // Estimate mean and variance from y_A
        double f0 = y_A.mean();
        double V_tot = (y_A.array() - f0).square().sum() / (numSamples);

        QVector<double> s1_indices(D), st_indices(D);

        for (int i = 0; i < D; ++i) {
            // First-order index S1
            double V_i = (y_B.dot(y_C[i]) / numSamples) - (f0 * f0);
            s1_indices[i] = V_i / V_tot;

            // Total-order index ST
            double V_Ti = (1.0 / (2.0 * numSamples)) * (y_A - y_C[i]).array().square().sum();
            st_indices[i] = V_Ti / V_tot;
        }

        QVector<QString> paramNames;
        for(const auto& p : params) paramNames.append(p.name);

        qDebug() << "S1 indices:" << s1_indices;
        qDebug() << "ST indices:" << st_indices;

        emit progressUpdated(100, "Analysis complete.");
        emit analysisFinished(paramNames, st_indices);
        watcher->deleteLater();
    });
    watcher->setFuture(future);
}
