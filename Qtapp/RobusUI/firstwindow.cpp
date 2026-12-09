#include "firstwindow.h"
#include "ui_firstwindow.h"
#include "mainwindow.h"
#include "DeviceHandler.h"
#include <QRegularExpression>
#include "../../Shared/Messaging/ble_setup.h"

firstwindow::firstwindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::firstwindow)
{

    ui->setupUi(this);
    this->setAttribute(Qt::WA_StyledBackground, true);
    // qDebug() << !QPixmap(":/Simon/Images_App/Simon.png").isNull();
    //ui->ButtonStart->setEnabled(false);
    connect(ui->ButtonStart, &QPushButton::clicked, this, &firstwindow::onPushButtonClicked);

    m_bleHandler = new DeviceHandler(this);
    m_bleHandler->startScan();
    connect(m_bleHandler, &DeviceHandler::ready, this, [this]() {
        m_bleHandler->subscribe(RobotInfoService::UUID,
                                RobotInfoService::LastShotCoordsCharacteristic::UUID); //int 0-7,0-7
        m_bleHandler->subscribe(GameInfoService::UUID,
                                GameInfoService::GameWinnerCharacteristic::UUID); // GameWinner {NONE,PLAYER,ROBOT}
        m_bleHandler->subscribe(RobotInfoService::UUID,
                                RobotInfoService::LastShotResultCharacteristic::UUID); //ShotResult {HIT,SINK,MISS} du coup robot
        m_bleHandler->subscribe(PlayerInfoService::UUID,
                                PlayerInfoService::LastShotResultCharacteristic::UUID); //ShotResult {HIT,SINK,MISS} du coup joueur
    });
}

firstwindow::~firstwindow()
{
    delete ui;
}

void firstwindow::onPushButtonClicked()
{
    if (!mainWin){
        mainWin = new MainWindow(m_bleHandler);
    }
    m_bleHandler->writeValue(GameInfoService::UUID,GameInfoService::IsNewGameRequestedCharacteristic::UUID, QByteArray(1, 1));   // true
    mainWin -> showMaximized();
    this -> hide();

}

void firstwindow::on_checkConnection_clicked()
{
    if(m_bleHandler->getConnection()){
        ui->ButtonStart->setEnabled(true);
    }
}

