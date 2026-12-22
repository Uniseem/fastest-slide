#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <QDebug>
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
    // 输入参数校验
    if (W <= 0 || H <= 0 || n <= 1) {
        qDebug() << "Invalid input parameters";
        return 0.0;
    }

    // 摆线参数计算
    // 最速降线参数方程: x = a(θ - sinθ), y = a(1 - cosθ)
    // 我们需要找到合适的a和θ_end使得曲线通过(W, H)

    const double tolerance = 1e-6;
    const int maxIterations = 1000;
    double a = H;  // 初始猜测
    double theta_end = 2.0;  // 初始猜测

    // 使用牛顿迭代法求解参数a和θ_end
    bool converged = false;
    for (int i = 0; i < maxIterations; ++i) {
        double sin_theta = sin(theta_end);
        double cos_theta = cos(theta_end);

        // 我们需要满足:
        // W = a*(theta_end - sin_theta)
        // H = a*(1 - cos_theta)

        // 定义误差函数
        double f = H * (theta_end - sin_theta) - W * (1 - cos_theta);

        if (fabs(f) < tolerance) {
            converged = true;
            break;
        }

        // 导数计算
        double df_dtheta = H * (1 - cos_theta) - W * sin_theta;

        // 牛顿迭代更新
        theta_end -= f / df_dtheta;

        // 确保theta_end在合理范围内
        if (theta_end < 0 || theta_end > 2*M_PI) {
            theta_end = 2.0;  // 重置
        }
    }

    if (!converged) {
        qDebug() << "Failed to converge on cycloid parameters";
        return 0.0;
    }

    // 计算a
    double a_val = H / (1 - cos(theta_end));

    // 计算总时间 (使用最速降线时间公式)
    double g = 9.8;  // 重力加速度
    double t_total = theta_end * sqrt(a_val / g);

    // 生成摆线上的点
    QVector<double> x(n), y(n);
    for (int i = 0; i < n; ++i) {
        double theta = (double)i / (n - 1) * theta_end;
        x[i] = a_val * (theta - sin(theta));
        y[i] = H - a_val * (1 - cos(theta));  // 转换为H-y为y轴
    }

    // 绘制图形
    if (ui->HJW) {
        ui->HJW->clearGraphs();
        ui->HJW->addGraph();
        ui->HJW->graph(0)->setData(x, y);

        // 设置坐标轴标签
        ui->HJW->xAxis->setLabel("x");
        ui->HJW->yAxis->setLabel("H-y");

        // 设置图形范围
        ui->HJW->xAxis->setRange(0, W);
        ui->HJW->yAxis->setRange(0, H);

        // 重绘图形
        ui->HJW->replot();
    } else {
        qDebug() << "CustomPlot widget not found";
    }

    return t_total;
}

double MainWindow::solveBrachistochrone(double G, double H, int n) {
    if (G <= 0 || H <= 0 || n <= 1) {
        qDebug() << "Invalid input parameters";
        return 0.0;
    }
    double h = H / n; // 每个切片的高度
    double g = 9.8;   // 重力加速度

    // 初始化二分法的区间 [a, b]
    double a = 0;
    double b = 1 / (sqrt(2 * g * H));
    double c = (a + b) / 2; // 中点

    double f = 1.0; // 用于控制迭代
    int i = 1;      // 迭代计数器

    // 二分法求解参数 c
    while (std::abs(f) > 1e-10 && i < 100000) {
        double s = 0;

        // 计算 s
        for (int j = 1; j <= n; j++) {
            double v = sqrt(2 * g * j * h);
            s += v / sqrt(1.0 - c * c * v * v);
        }

        // 计算 f
        f = c - G / (h * s);

        // 更新区间 [a, b]
        if (f > 0) {
            b = c;
        } else {
            a = c;
        }

        // 更新中点 c
        c = (a + b) / 2;
        i++;
    }

    // 计算路径 x 和总时间 T
    vector<double> x(n + 1);
    x[0] = sqrt(g * h / 2) * c * h / sqrt(1.0 - c * c * 2 * g * h);

    double T = sqrt(x[0] * x[0] + h * h) / sqrt(2 * g * h);

    for (int k = 1; k <= n; k++) {
        double v = sqrt(2 * g * k * h);
        x[k] = x[k - 1] + c * v * h / sqrt(1.0 - c * c * v * v);
        T += sqrt((x[k] - x[k - 1]) * (x[k] - x[k - 1]) + h * h) / v;
    }

    // 输出路径宽度
    double width = x[n] - x[0];
    cout << "计算出的路径宽度: " << width << endl;
    vector<double> y(n + 1);
    for(int i=0;i<=n;i++){
        y[i]=H-i*h;
    }
    QVector<double> xVec, yVec;
    for (int i = 0; i <= n; ++i) {
        xVec.append(x[i]);
        yVec.append(y[i]);
    }

    // 获取FYC控件（假设FYC是QCustomPlot类型）
    QCustomPlot *customPlot = ui->FYC;

    // 清除之前的图形
    customPlot->clearGraphs();

    // 添加一个新的图形
    customPlot->addGraph();

    // 设置坐标轴范围
    customPlot->xAxis->setRange(*std::min_element(xVec.constBegin(), xVec.constEnd()),
                                *std::max_element(xVec.constBegin(), xVec.constEnd()));
    customPlot->yAxis->setRange(*std::min_element(yVec.constBegin(), yVec.constEnd()),
                                *std::max_element(yVec.constBegin(), yVec.constEnd()));

    // 创建定时器
    QTimer *timer = new QTimer(this);
    int interval = 30;  // 每次更新的时间间隔（毫秒）
    int totalTime = 3000;  // 总时间为3秒
    int steps = totalTime / interval;  // 总步数
    int currentStep = 0;  // 当前步数

    // 连接定时器的超时信号
    connect(timer, &QTimer::timeout, this, [=]() mutable {
        if (currentStep >= steps) {
            timer->stop();  // 停止定时器
            timer->deleteLater();  // 释放定时器
            return;
        }

        // 计算当前需要绘制的点的数量
        int pointsToDraw = (xVec.size() * currentStep) / steps;

        // 设置部分数据
        QVector<double> partialX(xVec.constBegin(), xVec.constBegin() + pointsToDraw);
        QVector<double> partialY(yVec.constBegin(), yVec.constBegin() + pointsToDraw);
        customPlot->graph(0)->setData(partialX, partialY);

        // 重新绘制图形
        customPlot->replot();

        // 更新步数
        currentStep++;
    });

    // 启动定时器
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
    QString s1="正在计算中，请稍等",s2="计算完成！";
    ui->lineEdit_state->setText(s1);
    double T=solveBrachistochrone(G,H,n);
    double T2=GetTime(G,H,n);
    ui->lineEdit_state->setText(s2);
    QString s = QString::number(T, 'f', 6);
    QString s3 = QString::number(T2, 'f', 6);
    ui->lineEdit_out->setText(s);
    ui->lineEdit_pre->setText(s3);
}




