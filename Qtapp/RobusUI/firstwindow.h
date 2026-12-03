#pragma once

#ifndef FIRSTWINDOW_H
#define FIRSTWINDOW_H

#include <QWidget>
//#include "mainwindow.h"

class MainWindow;

namespace Ui {
class firstwindow;
}

class firstwindow : public QWidget
{
    Q_OBJECT

public:
    explicit firstwindow(QWidget *parent = nullptr);
    ~firstwindow();

private slots:
    void onPushButtonClicked();

private:
    Ui::firstwindow *ui;
    MainWindow *mainWin = nullptr;

};

#endif // FIRSTWINDOW_H
