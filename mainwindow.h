#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QTimer;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButton_cal_clicked();

private:
    Ui::MainWindow *ui;
    QTimer *animTimer = nullptr;
    double solveBrachistochrone(double G, double H, int n);
    double GetTime(double W, double H, int n);
};
#endif // MAINWINDOW_H
