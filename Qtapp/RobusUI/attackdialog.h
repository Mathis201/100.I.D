#pragma once
#include "gameover.h"
#include "robotdialog.h"
#ifndef ATTACKDIALOG_H
#define ATTACKDIALOG_H

#include <QDialog>

namespace Ui {
class AttackDialog;
class GameOver;
class PlayWindow;
class RobotDialog;
}

class AttackDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AttackDialog(RobotDialog *robotPopUp, PlayWindow *playWin, DeviceHandler *ble, int winner, QWidget *parent = nullptr);
    ~AttackDialog();

    void setResultAttack(int attResult, QString attcoords);

private:
    Ui::AttackDialog *ui;
    int winner;
    GameOver *GOwindow = nullptr;
    DeviceHandler *m_bleHandler = nullptr;
    PlayWindow *playWin = nullptr;
    RobotDialog *robotPopUp = nullptr;
};

#endif // ATTACKDIALOG_H
