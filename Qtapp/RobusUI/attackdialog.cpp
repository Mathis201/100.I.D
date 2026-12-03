#include "attackdialog.h"
#include "ui_attackdialog.h"

AttackDialog::AttackDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AttackDialog)
{
    ui->setupUi(this);
}

AttackDialog::~AttackDialog()
{
    delete ui;
}
