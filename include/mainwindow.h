#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "functions.h"
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <QWindowStateChangeEvent>
#include <QEvent>
#include <iostream>
#include <chrono>
#define NOCRYPT
#define NOGDI
#include <windows.h> // Or other WinAPI files
#undef NOCRYPT
#undef NOGDI

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    int time =0;
    bool play = false;
    QString WValue;
    QString BValue;
    QString TValue;
    bool GameMode = false;
    bool Tasks2 = true;
    bool kostil = false;
    int Timer =0;
    int TimeSpent = 0;
    void updateValue(int value);
    chrono::steady_clock::time_point pasttime;



private slots:
    void on_pushButton_3_clicked();

    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_4_clicked();

    void on_pushButton_5_clicked();

    void on_pushButton_6_clicked();





private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
