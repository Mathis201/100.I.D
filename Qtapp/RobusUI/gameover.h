#pragma once

#ifndef GAMEOVER_H
#define GAMEOVER_H

#include <QBluetoothDeviceDiscoveryAgent>
#include <QLowEnergyController>
#include <QLowEnergyService>

#include <QWidget>
//#include "firstwindow.h"
class firstwindow;
class DeviceHandler;

namespace Ui {
class GameOver;
}

class GameOver : public QWidget
{
    Q_OBJECT

public:
    explicit GameOver(DeviceHandler *ble,QWidget *parent = nullptr);
    ~GameOver();

private slots:
    void on_buttonRecommencer_clicked();
    void onBleValue(const QBluetoothUuid &uuid, const QByteArray &value);

private:
    Ui::GameOver *ui;
    firstwindow *m_firstwindow = nullptr;
    DeviceHandler *m_bleHandler = nullptr;
};

#endif // GAMEOVER_H
