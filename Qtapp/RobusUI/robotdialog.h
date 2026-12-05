#pragma once
#ifndef ROBOTDIALOG_H
#define ROBOTDIALOG_H

#include <QDialog>

namespace Ui {
class RobotDialog;
}

class RobotDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RobotDialog(QWidget *parent = nullptr);
    ~RobotDialog();

    void setResultRobot(int robResult, QString robcoords);

private:
    Ui::RobotDialog *ui;
};

#endif // ROBOTDIALOG_H
