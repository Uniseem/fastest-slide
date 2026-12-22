#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <QDebug>
#include <QPen>
#include <QString>
#include <QTime>
#include <QTimer>
#include <QVector>
#include <qcustomplot.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

using namespace std;

double MainWindow::GetTime(double W, double H, int n)
{
    if (W <= 0 || H <= 0 || n <= 1) {
        qDebug() << "Invalid input parameters";
        return 0.0;
    }

    // 最速降线摆线参数方程:
    //   x(θ) = a * (θ - sin θ)
    //   y(θ) = a * (1 - cos θ)  (向下位移)
    // 比值 g(θ) = (θ - sin θ) / (1 - cos θ) 在 (0, 2π) 上严格单调递增，值域 (0, +∞)，
    // 对任意 W > 0, H > 0 均存在唯一精确解 θ_end ∈ (0, 2π)。
    const double targetRatio = W / H;
    double lo = 1e-9;
    double hi = 2.0 * M_PI - 1e-9;
    for (int iter = 0; iter < 100; ++iter) {
        double mid = 0.5 * (lo + hi);
        double ratio = (mid - std::sin(mid)) / (1.0 - std::cos(mid));
        if (ratio < targetRatio) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    double theta_end = 0.5 * (lo + hi);
    double a_val = H / (1.0 - std::cos(theta_end));

    const double g = 9.8;
    double t_total = theta_end * std::sqrt(a_val / g);

    QVector<double> x(n), y(n);
    double yMin = H;
    double yMax = 0.0;
    for (int i = 0; i < n; ++i) {
        double theta = static_cast<double>(i) / (n - 1) * theta_end;
        x[i] = a_val * (theta - std::sin(theta));
        y[i] = H - a_val * (1.0 - std::cos(theta));
        yMin = std::min(yMin, y[i]);
        yMax = std::max(yMax, y[i]);
    }

    if (ui->HJW) {
        ui->HJW->clearGraphs();
        ui->HJW->addGraph();
        ui->HJW->graph(0)->setPen(QPen(QColor(0xE0, 0x3E, 0x2D), 2.0));
        ui->HJW->graph(0)->setData(x, y);

        ui->HJW->xAxis->setLabel("x");
        ui->HJW->yAxis->setLabel("H-y");

        double padY = std::max(0.05 * H, 0.05 * (yMax - yMin));
        ui->HJW->xAxis->setRange(0, W);
        ui->HJW->yAxis->setRange(std::min(0.0, yMin - padY), yMax + 0.02 * H);

        ui->HJW->replot();
    } else {
        qDebug() << "CustomPlot widget not found";
    }

    return t_total;
}

double MainWindow::solveBrachistochrone(double G, double H, int n)
{
    if (G <= 0 || H <= 0 || n <= 1) {
        qDebug() << "Invalid input parameters";
        return 0.0;
    }

    const double g = 9.8;

    // 约翰·伯努利分层折射律数值法: sin(α) / v = c
    // 每层匀加速运动的平均速度 v_bar = (v_{k-1} + v_k) / 2
    auto widthDownOnly = [&](double c) -> double {
        double dy = H / n;
        double w = 0.0;
        for (int k = 0; k < n; ++k) {
            double v0 = std::sqrt(2.0 * g * k * dy);
            double v1 = std::sqrt(2.0 * g * (k + 1) * dy);
            double vb = 0.5 * (v0 + v1);
            double cv = c * vb;
            if (cv >= 1.0) {
                return 1e300;
            }
            w += (cv / std::sqrt(1.0 - cv * cv)) * dy;
        }
        return w;
    };

    double vLastAvg = 0.5 * (std::sqrt(2.0 * g * (n - 1) * H / n) + std::sqrt(2.0 * g * H));
    double cMaxDown = 1.0 / vLastAvg;
    double maxMonotonicW = widthDownOnly(cMaxDown * (1.0 - 1e-12));

    QVector<double> xVec, yVec;
    xVec.reserve(n + 1);
    yVec.reserve(n + 1);
    xVec.append(0.0);
    yVec.append(H);
    double T = 0.0;

    if (G <= maxMonotonicW) {
        // 单调下降情形 (W / H <= π / 2)
        double lo = 0.0;
        double hi = cMaxDown * (1.0 - 1e-12);
        for (int iter = 0; iter < 90; ++iter) {
            double mid = 0.5 * (lo + hi);
            if (widthDownOnly(mid) < G) {
                lo = mid;
            } else {
                hi = mid;
            }
        }
        double c = 0.5 * (lo + hi);
        double dy = H / n;
        for (int k = 0; k < n; ++k) {
            double v0 = std::sqrt(2.0 * g * k * dy);
            double v1 = std::sqrt(2.0 * g * (k + 1) * dy);
            double vb = 0.5 * (v0 + v1);
            double cv = c * vb;
            double dx = (cv / std::sqrt(1.0 - cv * cv)) * dy;
            xVec.append(xVec.back() + dx);
            yVec.append(H - (k + 1) * dy);
            T += std::hypot(dx, dy) / vb;
        }
    } else {
        // 过最低点回升情形 (W / H > π / 2):
        // 曲线先下潜至全反射深度 Y_turn = 1 / (2 * g * c^2) > H，再对称回升至深度 H
        struct TurnEval {
            double width;
            double yTurn;
            int n1;
            int n2;
        };

        auto evalTurn = [&](double c) -> TurnEval {
            double yTurn = 1.0 / (2.0 * g * c * c);
            if (yTurn <= H) {
                return {maxMonotonicW, H, n, 0};
            }
            double totalDy = yTurn + (yTurn - H);
            int n1 = std::max(2, std::min(n - 1, static_cast<int>(std::lround(n * yTurn / totalDy))));
            int n2 = std::max(1, n - n1);
            double dy1 = yTurn / n1;
            double dy2 = (yTurn - H) / n2;
            double w = 0.0;
            for (int k = 0; k < n1; ++k) {
                double vb = 0.5 * (std::sqrt(2.0 * g * k * dy1) + std::sqrt(2.0 * g * (k + 1) * dy1));
                double cv = c * vb;
                w += (cv / std::sqrt(std::max(1e-18, 1.0 - cv * cv))) * dy1;
            }
            for (int k = 0; k < n2; ++k) {
                double y0 = yTurn - k * dy2;
                double y1 = yTurn - (k + 1) * dy2;
                double vb = 0.5 * (std::sqrt(2.0 * g * y0) + std::sqrt(2.0 * g * y1));
                double cv = c * vb;
                w += (cv / std::sqrt(std::max(1e-18, 1.0 - cv * cv))) * dy2;
            }
            return {w, yTurn, n1, n2};
        };

        double cHi = (1.0 / std::sqrt(2.0 * g * H)) * (1.0 - 1e-11);
        double cLo = cHi * 0.5;
        while (evalTurn(cLo).width < G) {
            cLo *= 0.5;
        }
        for (int iter = 0; iter < 90; ++iter) {
            double mid = 0.5 * (cLo + cHi);
            if (evalTurn(mid).width < G) {
                cHi = mid;
            } else {
                cLo = mid;
            }
        }
        double c = 0.5 * (cLo + cHi);
        TurnEval res = evalTurn(c);
        double dy1 = res.yTurn / res.n1;
        double dy2 = (res.yTurn - H) / res.n2;

        for (int k = 0; k < res.n1; ++k) {
            double vb = 0.5 * (std::sqrt(2.0 * g * k * dy1) + std::sqrt(2.0 * g * (k + 1) * dy1));
            double cv = c * vb;
            double dx = (cv / std::sqrt(std::max(1e-18, 1.0 - cv * cv))) * dy1;
            xVec.append(xVec.back() + dx);
            yVec.append(H - (k + 1) * dy1);
            T += std::hypot(dx, dy1) / vb;
        }
        for (int k = 0; k < res.n2; ++k) {
            double y0 = res.yTurn - k * dy2;
            double y1 = res.yTurn - (k + 1) * dy2;
            double vb = 0.5 * (std::sqrt(2.0 * g * y0) + std::sqrt(2.0 * g * y1));
            double cv = c * vb;
            double dx = (cv / std::sqrt(std::max(1e-18, 1.0 - cv * cv))) * dy2;
            xVec.append(xVec.back() + dx);
            yVec.append(H - y1);
            T += std::hypot(dx, dy2) / vb;
        }
    }

    QCustomPlot *customPlot = ui->FYC;
    if (animTimer) {
        animTimer->stop();
        animTimer->deleteLater();
        animTimer = nullptr;
    }

    customPlot->clearGraphs();
    customPlot->addGraph();
    customPlot->graph(0)->setPen(QPen(QColor(0x00, 0x66, 0xFF), 2.0));
    customPlot->xAxis->setLabel("x");
    customPlot->yAxis->setLabel("H-y");

    double yMin = *std::min_element(yVec.constBegin(), yVec.constEnd());
    double yMax = *std::max_element(yVec.constBegin(), yVec.constEnd());
    double padY = std::max(0.05 * H, 0.05 * (yMax - yMin));
    customPlot->xAxis->setRange(0.0, G);
    customPlot->yAxis->setRange(std::min(0.0, yMin - padY), yMax + 0.02 * H);

    animTimer = new QTimer(this);
    int interval = 25;
    int totalTime = 1500;
    int steps = totalTime / interval;
    int currentStep = 1;

    QTimer *timer = animTimer;
    connect(timer, &QTimer::timeout, this, [=]() mutable {
        if (currentStep >= steps) {
            customPlot->graph(0)->setData(xVec, yVec);
            customPlot->replot();
            timer->stop();
            if (animTimer == timer) {
                animTimer = nullptr;
            }
            timer->deleteLater();
            return;
        }

        int pointsToDraw = std::max(2, static_cast<int>((xVec.size() * currentStep) / steps));
        pointsToDraw = std::min(pointsToDraw, static_cast<int>(xVec.size()));

        QVector<double> partialX(xVec.constBegin(), xVec.constBegin() + pointsToDraw);
        QVector<double> partialY(yVec.constBegin(), yVec.constBegin() + pointsToDraw);
        customPlot->graph(0)->setData(partialX, partialY);
        customPlot->replot();

        currentStep++;
    });

    timer->start(interval);
    return T;
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("最速降线求解器");
    ui->lineEdit_H->setPlaceholderText("例如: 5");
    ui->lineEdit_W->setPlaceholderText("例如: 5");
    ui->lineEdit_n->setPlaceholderText("例如: 1000");
    ui->lineEdit_out->setReadOnly(true);
    ui->lineEdit_pre->setReadOnly(true);
    ui->lineEdit_state->setReadOnly(true);
}

MainWindow::~MainWindow()
{
    if (animTimer) {
        animTimer->stop();
    }
    delete ui;
}

void MainWindow::on_pushButton_cal_clicked()
{
    double H = ui->lineEdit_H->text().toDouble();
    double G = ui->lineEdit_W->text().toDouble();
    int n = ui->lineEdit_n->text().toInt();
    if (H <= 0 || G <= 0 || n <= 1) {
        ui->lineEdit_state->setText("请输入有效参数（宽、高 > 0，切片数 > 1）");
        return;
    }
    QString s1 = "正在计算中，请稍等", s2 = "计算完成！";
    ui->lineEdit_state->setText(s1);
    double T = solveBrachistochrone(G, H, n);
    double T2 = GetTime(G, H, n);
    ui->lineEdit_state->setText(s2);
    QString s = QString::number(T, 'f', 6);
    QString s3 = QString::number(T2, 'f', 6);
    ui->lineEdit_out->setText(s);
    ui->lineEdit_pre->setText(s3);
}
