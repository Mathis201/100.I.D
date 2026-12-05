#pragma once

#include "DeviceHandler.h"
#include <QRegularExpression>
#include "../../Shared/Messaging/ble_setup.h"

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

    void on_checkConnection_clicked();

private:
    Ui::firstwindow *ui;
    MainWindow *mainWin = nullptr;
    DeviceHandler *m_bleHandler = nullptr; // Instance du gestionnaire BLE

};

#endif // FIRSTWINDOW_H
