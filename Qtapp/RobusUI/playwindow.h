#pragma once

#ifndef PLAYWINDOW_H
#define PLAYWINDOW_H

#include <QDialog>
#include <QBluetoothDeviceDiscoveryAgent>
#include <QLowEnergyController>
#include <QLowEnergyService>
#include "attackdialog.h"
#include "robotdialog.h"


class DeviceHandler;
class GameOver;
class MainWindow;
class RobotDialog;

namespace Ui {
class PlayWindow;
}

class PlayWindow : public QDialog
{
    Q_OBJECT

public:
    explicit PlayWindow(DeviceHandler *ble, QWidget *parent = nullptr);
    ~PlayWindow();
    void loadBoats(const int grid[8][8]);
    QString playerAttacks = "";
    int lastRobotCoordsX = -1;
    int lastRobotCoordsY = -1;

    bool IsRobotShotResultReceived = false;
    bool AreRobotShotcoordsReceived = false;
    bool IsPlayerShotResultReceived = false;
    bool IsIsGamesFinishedReceived = false;

    int robotShotResult = -1;
    int playerShotResult = -1;
    int winner = -1;

    //void hideOverlay();

private slots:
    void on_attaquer_clicked();

    void on_playerTurn_clicked();

private:
    Ui::PlayWindow *ui;

    enum States {
        playerTurn,
        robusTurn,
        gameFinished
    };
    States state = playerTurn;
    void setState(States s);
    void onBleValue(const QBluetoothUuid &uuid, const QByteArray &value);
    void areTurnDetailsReceived(bool coordsR, bool resultR, bool resultP, bool Iswinner);

    DeviceHandler *m_bleHandler = nullptr;
    GameOver *m_gameover = nullptr;
    AttackDialog *attackDialog = nullptr;
    RobotDialog *Rdialog = nullptr;

    void resultRobot(int resultRobot);
    void resultPlayer(int resultAttack, QString playerAttacks);

    int PlayerBoatsRemaining = 5;
    int RobotBoatsRemaining = 5;

    //QWidget *overlay;
protected:

    bool eventFilter(QObject *obj, QEvent *event) override;
};

#endif // PLAYWINDOW_H
