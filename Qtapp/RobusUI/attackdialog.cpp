#include "attackdialog.h"
#include "ui_attackdialog.h"
#include "playwindow.h"
#include <QPushButton>
#include <QPoint>
#include <QRect>

AttackDialog::AttackDialog(RobotDialog *robotPopUp, PlayWindow *playWin, DeviceHandler *ble, int winner, QWidget *parent)

    : QDialog(parent)
    , ui(new Ui::AttackDialog)
    , winner(winner)
    , m_bleHandler(ble)
    , playWin(playWin)
    , robotPopUp(robotPopUp)

{
    ui->setupUi(this);
    setFixedSize(500,300);

    connect (ui->OkResultAttack, &QPushButton::clicked,this, &QDialog::accept);
}

AttackDialog::~AttackDialog()
{
    delete ui;
    if (winner == 1){
        if (!GOwindow){
            GOwindow = new GameOver(playWin, m_bleHandler);
        }
        GOwindow -> showMaximized();
    }
    else if (robotPopUp != nullptr)
    {
            robotPopUp -> setFixedSize(500,300);

        // Centre de PlayWindow
        QPoint center = playWin->mapToGlobal(playWin->rect().center());
        // Centre de AttackDialog
        QPoint attackCenter = this->frameGeometry().center();
        // Position miroir
        int x = 2 * center.x() - attackCenter.x() - robotPopUp->width() / 2;
        int y = this->y();
        robotPopUp->move(x, y);
        robotPopUp->show();
    }
}

void AttackDialog::setResultAttack(int attResult, QString attcoords)
{
    ui->coordsLabelPlayer->setText(attcoords);

    switch (attResult)
    {
    case 0:
        ui->resultLabelPlayer->setText("TOUCHÉ");
        this->setStyleSheet("QDialog{background-color: #542630}");
        break;
    case 1:
        ui->resultLabelPlayer->setText("COULÉ");
        this->setStyleSheet("QDialog{background-color: #542630}");
        break;
    case 2:
        ui->resultLabelPlayer->setText("RATÉ");
        this->setStyleSheet("QDialog{background-color: #E8E8E8}");
        ui->resultLabelPlayer->setStyleSheet("color: #202124;");
        ui->coordsLabelPlayer->setStyleSheet("color: #202124;");
        ui->label->setStyleSheet("color: #202124;");
        ui->label_2->setStyleSheet("color: #202124;");
        ui->label_3->setStyleSheet("color: #202124");
        break;
    default:
        ui->resultLabelPlayer->setText("RÉSULTAT INCONNU");
        break;
    }

}
