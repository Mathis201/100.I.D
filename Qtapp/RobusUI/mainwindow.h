#pragma once

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "DeviceHandler.h"
#include "playwindow.h"
#include <QMainWindow>
//#include "gameover.h"

class GameOver;
class firstwindow;

using namespace std;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(DeviceHandler *ble,QWidget *parent = nullptr);
    ~MainWindow();
    bool rotation = false; //false pour horizontal et true pour vertical
    int grid[8][8] = {0}; //grille 8x8
    int boatNum = 0; //index du bateau a placer
    int boatLength[5] = {2,2,3,4,5};
    int m_nextBoatId = 1;
    QStringList algolevels = (QStringList()<<""<<"Facile"<<"Normal"<<"J-P et Alex");
    bool IsModeChosen = false;
    bool apercuClicked = false;
    int algoIndex = -1;

private slots:
    void checkBoat();
    void on_Rotation_clicked();
    void on_Suivant_clicked();
    void printGrid();
    QString convertGrid(int grid[8][8]);

    void on_difAlgo_currentIndexChanged(int index);

    void on_START_clicked();

    void onFinirGameClicked();

    void on_Pos_blockCountChanged(int newBlockCount);

    void on_Random_clicked();

    void placer_bateau(int grille[8][8],
                       const int liste_bateau[], int nb_bateau);

private:
    Ui::MainWindow *ui;

    PlayWindow *m_PlayWindow;
    QVector<QPoint> boatCells(int row, int col, int dRow, int dCol, int length) const;
    bool canPlace(const QVector<QPoint> &cells) const;
    DeviceHandler *m_bleHandler = nullptr;
    GameOver *m_gameover = nullptr;
    firstwindow *firstwin = nullptr;

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

};
#endif // MAINWINDOW_H
