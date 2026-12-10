#include "playwindow.h"
#include "gameover.h"
#include "ui_playwindow.h"
#include "BoardWidget.h"
#include <qregularexpression.h>
#include "DeviceHandler.h"
#include "../../Shared/Messaging/ble_setup.h"

PlayWindow::PlayWindow(DeviceHandler *ble, QWidget *parent)
    : QDialog(parent), ui(new Ui::PlayWindow), m_bleHandler(ble)
{
    ui->setupUi(this);
    ui->attaqueCoords->installEventFilter(this);
    connect(m_bleHandler, &DeviceHandler::valueReceived,
            this, &PlayWindow::onBleValue); //on connecte le subscribe a une fonction de playwindow

    overlay = new QWidget(this);
    overlay -> setStyleSheet("background-color: rgba(30, 30, 30, 160);");
    overlay->hide();
}

PlayWindow::~PlayWindow()
{
    delete ui;
}

void PlayWindow::loadBoats(const int grid[8][8])
{
    ui->myBoard->clear();

    for (int r = 0; r < 8; ++r)
        for (int c = 0; c < 8; ++c)
            if (grid[r][c] > 0)
                ui->myBoard->setShip(r, c, grid[r][c]);   // the value is the boat ID
}

void PlayWindow::setState(States s){
    //copie du .h
    /*enum states {
        playerTurn,
        robusTurn,
        gameFinished
    };
    states state = playerTurn;*/

    state = s;

    switch (state) {
    case playerTurn:
        //overlay->hide();

        qDebug() << "state playerTurn";
        ui->attaquer->setEnabled(true);
        ui->attaqueCoords->setEnabled(true);
        ui->turnIndicator->setText("À votre tour");
        break;
    case robusTurn:
        overlay->setGeometry(rect());
        overlay->raise();
        overlay->show();

        ui->attaquer->setEnabled(false);
        ui->attaqueCoords->setEnabled(false);
        ui->turnIndicator->setText("Tour du robot, attendez le résultat");
        qDebug() << "state robusTurn";
        break;
    case gameFinished:
        // if(!m_gameover)
        // {
        //     m_gameover = new GameOver(m_bleHandler);
        // }
        // m_gameover->show();
        // this -> hide();
        //overlay->hide();

        break;
    }
}

void PlayWindow::on_attaquer_clicked()
{
    QString coords = ui->attaqueCoords->toPlainText().trimmed().toUpper();
    static const QRegularExpression coordRegex("^[a-hA-H][1-8]$");

    if (!coordRegex.match(coords).hasMatch()) {
        ui->Invalide->setText("Entrée invalide");
        return;
    }
    else if (playerAttacks.contains(coords, Qt::CaseInsensitive)){
        ui->Invalide->setText("Coordonnée déjà attaquée");
        return;
    }
    else {
        ui->attaqueCoords->clear();
        playerAttacks += coords;
        qDebug() << playerAttacks;

        m_bleHandler->writeValue(PlayerInfoService::UUID, PlayerInfoService::LastShotCoordsCharacteristic::UUID, coords.toUpper().toUtf8()); //send player attack coords
        setState(robusTurn);
    }
}

void PlayWindow::onBleValue(const QBluetoothUuid &uuid, const QByteArray &value){

    qDebug() << "BLE:" << uuid << value.toHex();

    static const QBluetoothUuid robotCoords(QString::fromStdString(
        RobotInfoService::LastShotCoordsCharacteristic::UUID));
    static const QBluetoothUuid robotResult(QString::fromStdString(
        RobotInfoService::LastShotResultCharacteristic::UUID));
    static const QBluetoothUuid gameOver(QString::fromStdString(
        GameInfoService::GameWinnerCharacteristic::UUID));
    static const QBluetoothUuid playerResult(QString::fromStdString(
        PlayerInfoService::LastShotResultCharacteristic::UUID));

    if (value.isEmpty()) return;

    if (uuid == gameOver) { //player == 1, robot == 2
        IsIsGamesFinishedReceived = true;
        winner = static_cast<quint8>(value.at(0));
    }

    else if (uuid == robotCoords) {
        if (value.size() < 2) return;

        int row = toupper(static_cast<quint8>(value.at(0))) - 'A';
        int col = static_cast<quint8>(value.at(1)) - '1';

        if (row < 0 || row > 7 || col < 0 || col > 7) return;

        lastRobotCoordsX = row;
        lastRobotCoordsY = col;
        AreRobotShotcoordsReceived = true;
    }
    else if (uuid == robotResult) {
        robotShotResult = static_cast<quint8>(value.at(0));
        IsRobotShotResultReceived = true;
    }
    else if (uuid == playerResult){
        playerShotResult = static_cast<quint8>(value.at(0));
        IsPlayerShotResultReceived = true;
    }
    areTurnDetailsReceived(AreRobotShotcoordsReceived, IsRobotShotResultReceived, IsPlayerShotResultReceived, IsIsGamesFinishedReceived);
}


void PlayWindow::areTurnDetailsReceived(bool coordsR, bool resultR, bool resultP, bool Iswinner){
    if (coordsR and resultR and resultP and Iswinner){

        if (robotShotResult == 0) {          // touché
            ui->myBoard->setShot(lastRobotCoordsX, lastRobotCoordsY, true, true);
        }
        else if (robotShotResult == 1) {     // coulé
            ui->myBoard->setShot(lastRobotCoordsX, lastRobotCoordsY, true, true);
            if (state == robusTurn) {
                PlayerBoatsRemaining--;
                ui->playerBoatsLabel->setText("Bateaux restants du joueur : " + QString::number(PlayerBoatsRemaining));
            }
        }
        else if (robotShotResult == 2) {     // raté
            ui->myBoard->setShot(lastRobotCoordsX, lastRobotCoordsY, false, true);
        }
        if(playerShotResult == 1){
            RobotBoatsRemaining--;
            ui->robotBoatsLabel->setText("Bateaux restants du robot : " + QString::number(RobotBoatsRemaining));
        }//coulé

        if (state == robusTurn){ //spawn pop up
            Rdialog = nullptr;
            if(winner == 2 or winner == 0){
                resultRobot(robotShotResult);
            }
            resultPlayer(playerShotResult , playerAttacks.trimmed().right(2));

        }


        AreRobotShotcoordsReceived = false;
        IsRobotShotResultReceived = false;
        IsPlayerShotResultReceived = false;
        IsIsGamesFinishedReceived = false;
        setState(playerTurn);
    }
    else return;
}



void PlayWindow:: resultRobot(int resultRobot)
{
    Rdialog = new RobotDialog(this, m_bleHandler,winner, this);

    QString coords = QString(QChar('A' + lastRobotCoordsX)) + QString::number(lastRobotCoordsY+1);

    Rdialog -> setResultRobot(resultRobot, coords);
    Rdialog -> setAttribute (Qt:: WA_DeleteOnClose);
    Rdialog -> setModal(true);
    //Rdialog -> setFixedSize(500,300);
    //Rdialog -> show();

    connect(Rdialog, &QDialog::finished, this, [this]() {
        Rdialog = nullptr;
        hideOverlay();
    });
}



void PlayWindow:: resultPlayer(int resultAttack, QString playerAttacks)
{
    ui->Invalide->setText("");

    AttackDialog *Adialog = new AttackDialog(Rdialog, this, m_bleHandler, winner,this);
    Adialog -> setResultAttack(resultAttack, playerAttacks.right(2));
    Adialog -> setAttribute (Qt:: WA_DeleteOnClose);
    Adialog -> setModal(true);
    Adialog -> setFixedSize(500,300);

    double size = qMin(ui->myBoard->width(), ui->myBoard->height());
    double cs = size / 9.0;

    QPoint anchor = ui->myBoard->mapToGlobal(
        QPoint(int(cs * 5), int(cs * 5))
        );
    Adialog->move(
        anchor.x() - Adialog->width() / 2 - 100,
        anchor.y() - Adialog->height() /2 -100
        );


    if (Rdialog == nullptr) {
        connect(Adialog, &QDialog::finished, this, [this]() {
            hideOverlay();
        });
    }

    overlay->raise();
    overlay->show();

    Adialog -> show();
}

bool PlayWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == ui->attaqueCoords && event->type() == QEvent::KeyPress) {
        auto *key = static_cast<QKeyEvent *>(event);
        if (key->key() == Qt::Key_Return || key->key() == Qt::Key_Enter) {
            ui->attaquer->click();   // your place/preview button
            return true;            // swallow the key so no line break is added
        }
    }
    return QDialog::eventFilter(obj, event);
}

void PlayWindow::hideOverlay()
{
    overlay->hide();
}
