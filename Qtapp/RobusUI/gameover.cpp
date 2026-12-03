#include "gameover.h"
#include "ui_gameover.h"
#include "firstwindow.h"

GameOver::GameOver(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::GameOver)
{
    ui->setupUi(this);
}

GameOver::~GameOver()
{
    delete ui;
}

void GameOver::on_buttonRecommencer_clicked()
{
    if(!m_firstwindow){
        m_firstwindow = new firstwindow();
    }
    m_firstwindow -> show();
    this -> hide();

}