#include "firstwindow.h"
#include "ui_firstwindow.h"
#include "mainwindow.h"

firstwindow::firstwindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::firstwindow)
{
    ui->setupUi(this);
    connect(ui->ButtonStart, &QPushButton::clicked, this, &firstwindow::onPushButtonClicked);
}

firstwindow::~firstwindow()
{
    delete ui;
}

void firstwindow::onPushButtonClicked()
{
    if (!mainWin){
        mainWin = new MainWindow();
    }
    mainWin -> showFullScreen();
    this -> hide();
}