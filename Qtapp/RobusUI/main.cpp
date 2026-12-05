#include "mainwindow.h"
#include "firstwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{   
{
    QApplication a(argc, argv);

    firstwindow firstWin;
    firstWin.show();
    firstWin.showFullScreen();

    //MainWindow w;
    //w.show();
    return a.exec();
}
