#pragma once

#ifndef GAMEOVER_H
#define GAMEOVER_H

#include <QWidget>
//#include "firstwindow.h"
class firstwindow;

namespace Ui {
class GameOver;
}

class GameOver : public QWidget
{
    Q_OBJECT

public:
    explicit GameOver(QWidget *parent = nullptr);
    ~GameOver();

private slots:
    void on_buttonRecommencer_clicked();

private:
    Ui::GameOver *ui;
    firstwindow *m_firstwindow = nullptr;
};

#endif // GAMEOVER_H