#include "robotdialog.h"
#include "ui_robotdialog.h"
#include <QPushButton>

RobotDialog::RobotDialog(PlayWindow *playWin, DeviceHandler *ble, int winner, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::RobotDialog)
    , winner(winner)
    , m_bleHandler(ble)
    ,playWin(playWin)
{
    ui->setupUi(this);

    setFixedSize(800,500);

    connect (ui->robotAttackOk, &QPushButton::clicked,this, &QDialog::accept);
}

RobotDialog::~RobotDialog()
{
    delete ui;
    if (winner == 2){
        if (!GOwindow){
            GOwindow = new GameOver(playWin, m_bleHandler);
        }
        GOwindow -> showMaximized();
    }

}

void RobotDialog::setResultRobot(int robResult, QString robcoords)
{
    ui->coordsRobotLabel->setText(robcoords);
    switch (robResult)
    {
    case 0:
        ui->robotAttackLabel->setText("TOUCHÉ");
        break;
    case 1:
        ui->robotAttackLabel->setText("COULÉ");
        break;
    case 2:
        ui->robotAttackLabel->setText("RATÉ");
        break;
    default:
        ui->robotAttackLabel->setText("RÉSULTAT INCONNU");
        break;
    }
}
