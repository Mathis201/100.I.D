#include "robotdialog.h"
#include "ui_robotdialog.h"
#include <QPushButton>

RobotDialog::RobotDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::RobotDialog)
{
    ui->setupUi(this);

    setFixedSize(800,500);

    connect (ui->robotAttackOk, &QPushButton::clicked,this, &QDialog::accept);
}

RobotDialog::~RobotDialog()
{
    delete ui;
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
