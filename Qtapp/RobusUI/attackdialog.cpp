#include "attackdialog.h"
#include "ui_attackdialog.h"
#include <QPushButton>

AttackDialog::AttackDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AttackDialog)
{
    ui->setupUi(this);
    setFixedSize(800,500);

    connect (ui->OkResultAttack, &QPushButton::clicked,this, &QDialog::accept);
}

AttackDialog::~AttackDialog()
{
    delete ui;
}

void AttackDialog::setResultAttack(int attResult, QString attcoords)
{
    ui->coordsLabelPlayer->setText(attcoords);

    switch (attResult)
    {
    case 0:
        ui->resultLabelPlayer->setText("TOUCHÉ");
        break;
    case 1:
        ui->resultLabelPlayer->setText("COULÉ");
        break;
    case 2:
        ui->resultLabelPlayer->setText("RATÉ");
        break;
    default:
        ui->resultLabelPlayer->setText("RÉSULTAT INCONNU");
        break;
    }

}
