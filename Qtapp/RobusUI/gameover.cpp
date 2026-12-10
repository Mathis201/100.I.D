#include "DeviceHandler.h"
#include "ui_gameover.h"
#include "firstwindow.h"
#include "../../Shared/Messaging/ble_setup.h"
#include "mainwindow.h"
#include "playwindow.h"
#include <QPixmap>
#include <QDebug>


GameOver::GameOver(PlayWindow *PlayWin, DeviceHandler *ble, QWidget *parent)
    : QWidget(parent), ui(new Ui::GameOver),PlayWin(PlayWin), m_bleHandler(ble)
{
    ui->setupUi(this);
    this->setAttribute(Qt::WA_StyledBackground, true);

    m_bleHandler->readValue(GameInfoService::UUID, GameInfoService::GameWinnerCharacteristic::UUID);
    connect(m_bleHandler, &DeviceHandler::valueReceived,
            this, &GameOver::onBleValue);
    PlayWin->close();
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
    m_firstwindow -> showMaximized();
    this -> hide();
    m_bleHandler->disconnectDevice();

}

void GameOver::onBleValue(const QBluetoothUuid &uuid, const QByteArray &value){
    static const QBluetoothUuid winnerUuid(QString::fromStdString(
        GameInfoService::GameWinnerCharacteristic::UUID));

    if(static_cast<quint8>(value.at(0)) == 1){ //player
        ui->labelResult->setText("VICTOIRE, Félicitations !");
        this->setStyleSheet("#GameOver {border-image :url(://Images_App/Victoire_2.png);}");
    }
    else if(static_cast<quint8>(value.at(0)) == 2){ //robot
        ui->labelResult->setText("DÉFAITE, Meilleure chance la prochaine fois !");
        this->setStyleSheet("#GameOver {border-image :url(://Images_App/Defaite_2.png);}");
    }

}

