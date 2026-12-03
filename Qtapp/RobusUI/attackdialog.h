#pragma once
#ifndef ATTACKDIALOG_H
#define ATTACKDIALOG_H

#include <QDialog>

namespace Ui {
class AttackDialog;
}

class AttackDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AttackDialog(QWidget *parent = nullptr);
    ~AttackDialog();

private:
    Ui::AttackDialog *ui;
};

#endif // ATTACKDIALOG_H
