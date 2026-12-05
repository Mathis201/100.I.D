#pragma once
#include "DeviceHandler.h"
#include "gameover.h"
#ifndef ROBOTDIALOG_H
#define ROBOTDIALOG_H

#include <QDialog>

namespace Ui {
class RobotDialog;
class GameOver;
class PlayWindow;
}
class RobotDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RobotDialog(PlayWindow *playWin, DeviceHandler *ble, int winner,QWidget *parent = nullptr);
    ~RobotDialog();

    void setResultRobot(int robResult, QString robcoords);

private:
    Ui::RobotDialog *ui;
    DeviceHandler *m_bleHandler = nullptr;
    GameOver *GOwindow = nullptr;
    PlayWindow *playWin = nullptr;

    int winner;
};

#endif // ROBOTDIALOG_H
