#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "DeviceHandler.h"
#include <QRegularExpression>
#include "../../Shared/Messaging/ble_setup.h"
#include "BoardWidget.h"
#include "gameover.h"
#include "firstwindow.h"
#include <QKeyEvent>

using namespace std;

    MainWindow::MainWindow(DeviceHandler *ble,QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), m_bleHandler(ble)
{
    ui->setupUi(this);
    ui->Pos->installEventFilter(this);
    connect(ui->FinirGame, &QPushButton::clicked, this, &MainWindow::onFinirGameClicked);
    ui->difAlgo->addItems(algolevels);
    m_PlayWindow = new PlayWindow(m_bleHandler);
    ui->START->setEnabled(false);
    srand(time(nullptr));

}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_Rotation_clicked()
{
    if (rotation){
        rotation = false;
        qDebug() <<"→" ;
        ui->Rotation->setText("→");
    }
    else{
        rotation = true;
        qDebug() <<"↓" ;
        ui->Rotation->setText("↓");
    }
}

void MainWindow::checkBoat(){
    // if (!IsModeChosen){
    //     ui->Invalide->setText("Choisissez un mode de jeu en premier");
    //     return;
    // }

    QString content = ui->Pos->toPlainText().trimmed();
    static const QRegularExpression coordRegex("^[a-hA-H][1-8]$");

    if (coordRegex.match(content).hasMatch()) {
        ui->Invalide->setText("");
        // Convert coordinate to indexes 0-7
        int row = content[0].toUpper().unicode() - 'A';
        int col = content[1].digitValue() - 1;

        int length = boatLength[boatNum];
        int dRow = rotation ? 1 : 0;   // vertical: moves down
        int dCol = rotation ? 0 : 1;   // horizontal: moves right


        if(!apercuClicked){
            QVector<QPoint> cells = boatCells(row, col, dRow, dCol, length);
            ui->myBoard->setPreview(cells, canPlace(cells));
            ui->Suivant->setText("Suivant");
            apercuClicked = true;
            return;
        }

        // Est-ce que le bateau reste dans la grid
        int endRow = row + dRow * (length - 1);
        int endCol = col + dCol * (length - 1);
        if (endRow > 7 || endCol > 7) {
            ui->Invalide->setText("Le bateau sort de la grille");
            return;
        }

        // Est-ce que le bateau tombe sur un autre
        for (int i = 0; i < length; i++) {
            if (grid[row + dRow * i][col + dCol * i]) {
                ui->Invalide->setText("Un bateau est déjà à cet endroit");
                return;
            }
        }

        const int boatId = m_nextBoatId++;

        // Place le bateau
        for (int i = 0; i < length; i++) {
            int r = row + dRow * i;
            int c = col + dCol * i;

            grid[r][c] = boatNum + 1;                          // your game state (unchanged)
            ui->myBoard->setShip(r, c, boatId); // display
            ui->label_3->setText("Placez le bateau #" + QString::number(boatNum + 2));
            ui->labelTailleBateau->setText("Longueur du bateau: " + QString::number(boatLength[boatNum + 1]) + " cases");
        }

        apercuClicked = false;
        boatNum++; //on passe au prochain bateau
        printGrid();

    } else {
        ui->Invalide->setText("Entrée invalide");
    }
}

void MainWindow::on_Suivant_clicked()
{
    QVector<QPoint> cells = boatCells(0,0,0,0,0);
    ui->myBoard->setPreview(cells, canPlace(cells));
    checkBoat();
    if (boatNum >= 5){
        ui->Suivant->setEnabled(false);
        ui->label_3->setText("Tous les bateaux sont placés");
        ui->labelTailleBateau->setText("");
        ui->Pos->setEnabled(false);
        ui->Rotation->setEnabled(false);
        if (IsModeChosen == true){
            ui->START->setEnabled(true);
        }
    }
    if(!apercuClicked){
        ui->Pos->clear();
    }

}

void MainWindow::printGrid()
{
    QString out = "\n  A B C D E F G H\n";
    for (int row = 0; row < 8; row++) {
        out += QString::number(row + 1) + " ";
        for (int col = 0; col < 8; col++) {
            if (grid[row][col] == 0)
                out += ". ";
            else
                out += QString::number(grid[row][col]) + " ";
        }
        out += "\n";
    }
    qDebug().noquote() << out;
    qDebug().noquote() << convertGrid(grid);
}

QString MainWindow::convertGrid(int grid[8][8]){

    QString sgrid = "";

    for(int i = 0; i < 8; i++){
        for (int j=0; j < 8; j++){
            sgrid += to_string(grid[i][j]);
        }
    }
    return sgrid;
}



void MainWindow::on_difAlgo_currentIndexChanged(int index)
{
    if (index != 0){
        algoIndex = index;
        IsModeChosen = true;
        if (boatNum >= 5){
            ui->START->setEnabled(true);

        }
    }
    else{
        IsModeChosen = false;
    }
}

QVector<QPoint> MainWindow::boatCells(int row, int col, int dRow, int dCol, int length) const
{
    QVector<QPoint> cells;
    for (int i = 0; i < length; ++i)
        cells << QPoint(col + dCol * i, row + dRow * i);   // QPoint is (col, row)
    return cells;
}

bool MainWindow::canPlace(const QVector<QPoint> &cells) const
{
    for (const QPoint &p : cells) {
        if (p.x() < 0 || p.x() >= 8 || p.y() < 0 || p.y() >= 8)
            return false;                  // out of the board
        if (grid[p.y()][p.x()] != 0)
            return false;                  // overlaps another boat
    }
    return true;
}



void MainWindow::on_START_clicked()
{
    algoIndex = static_cast<quint8>(algoIndex);
    QByteArray payload;
    QDataStream stream(&payload , QIODevice::WriteOnly);
    stream.setByteOrder(QDataStream::LittleEndian);

    stream << algoIndex - 1 ;

    m_bleHandler->writeValue(GameInfoService::UUID, GameInfoService::AlgorithmStrengthCharacteristic::UUID, payload); //0 facile, 1 normal, 2 difficile

    m_bleHandler->writeValue(PlayerInfoService::UUID, PlayerInfoService::GridCharacteristic::UUID, convertGrid(grid).toUtf8());
    m_PlayWindow->loadBoats(grid);
    this->hide();
    m_PlayWindow->showMaximized();
    return;
}

void MainWindow::onFinirGameClicked()
{
    if(!m_gameover)
    {
        firstwin = new firstwindow;
    }
    m_bleHandler->disconnectDevice();
    firstwin -> showMaximized();
    this -> hide();

}


void MainWindow::on_Pos_blockCountChanged(int newBlockCount)
{
    ui->myBoard->clearPreview();
}

bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == ui->Pos && event->type() == QEvent::KeyPress) {
        auto *key = static_cast<QKeyEvent *>(event);
        if (key->key() == Qt::Key_Return || key->key() == Qt::Key_Enter) {
            ui->Suivant->click();   // your place/preview button
            return true;            // swallow the key so no line break is added
        }
    }
    return QMainWindow::eventFilter(obj, event);
}

void MainWindow::on_Random_clicked()
{
    placer_bateau(grid, boatLength, 5);

    ui->myBoard->clearPreview();
    ui->myBoard->clear();
    for (int r = 0; r < 8; ++r)
        for (int c = 0; c < 8; ++c)
            if (grid[r][c] > 0)
                ui->myBoard->setShip(r, c, grid[r][c]);

    ui->Suivant->setEnabled(false);
    boatNum = 5;
    apercuClicked = false;
}

void calculer_offsets(char orientation, int &offsetX, int &offsetY) {
    offsetX = 0;
    offsetY = 0;

    if (orientation == 'D') {
        offsetX = 1;
    } else if (orientation == 'G') {
        offsetX = -1;
    } else if (orientation == 'H') {
        offsetY = -1;
    } else if (orientation == 'B') {
        offsetY = 1;
    }
}

bool validation(int grille[8][8], int x, int y,
                int longueur_bateau, char orientation) {
    int offsetX, offsetY;
    calculer_offsets(orientation, offsetX, offsetY);

    for (int i = 0; i < longueur_bateau; i++) {

        if (x < 0 || x >= 8 || y < 0 || y >= 8) {
            return false;
        }
        if (grille[y][x] != 0) {
            return false;
        }

        x += offsetX;
        y += offsetY;
    }
    return true;
}

void rajouter_bateau(int grille[8][8], int x, int y,
                     int numero_bateau, int longueur_bateau, char orientation) {
    int offsetX, offsetY;
    calculer_offsets(orientation, offsetX, offsetY);

    for (int i = 0; i < longueur_bateau; i++) {
        grille[y][x] = numero_bateau;
        x += offsetX;
        y += offsetY;
    }
}

void MainWindow::placer_bateau(int grille[8][8],
                   const int liste_bateau[], int nb_bateau) {
    const char orientations[4] = {'H', 'B', 'G', 'D'};

    // remet la grille à 0 à chaque appel de la fonction
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            grille[i][j] = 0;
        }
    }

    for (int b = 0; b < nb_bateau; b++) {
        int longueur = liste_bateau[b];
        bool valide = false;

        while (!valide) {
            char orientation = orientations[rand() % 4];
            int x = rand() % 8;
            int y = rand() % 8;

            if (validation(grille, x, y, longueur, orientation)) {
                rajouter_bateau(grille, x, y, b + 1, longueur, orientation);
                valide = true;
            }
        }
    }
}


