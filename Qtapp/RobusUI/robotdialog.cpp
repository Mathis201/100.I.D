#include "robotdialog.h"
#include "ui_robotdialog.h"
#include "playwindow.h"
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

    connect(ui->robotAttackOk, &QPushButton::clicked, this, &QDialog::accept);

    //connect(this, &QDialog::finished, this, [this]() {
    //    this->playWin->hideOverlay();
    //});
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

void RobotDialog::setResultRobot(int robResult, QString robcoords) //Affiche TOUCHÉ,COULÉ, RATÉ, et le pop up change en fonction du résultat
{
    ui->coordsRobotLabel->setText(robcoords);
    switch (robResult)
    {
    case 0:
        ui->robotAttackLabel->setText("TOUCHÉ");

        this->setStyleSheet("QDialog{background-color: #542630}");
        break;
    case 1:
        ui->robotAttackLabel->setText("COULÉ");

        this->setStyleSheet("QDialog{background-color: #542630}");
        break;
    case 2:
        ui->robotAttackLabel->setText("RATÉ");

        this->setStyleSheet("QDialog{background-color: #E8E8E8}");
        ui->robotAttackLabel->setStyleSheet("color: #202124;");
        ui->coordsRobotLabel->setStyleSheet("color: #202124;");
        ui->label->setStyleSheet("color: #202124;");
        ui->label_2->setStyleSheet("color: #202124;");
        ui->label_3->setStyleSheet("color: #202124");
        break;
    default:
        ui->robotAttackLabel->setText("RÉSULTAT INCONNU");

        this->setStyleSheet("QDialog{background-color: #202124}");
        break;
    }
}
