#include "mainwindow.h"
#include "firstwindow.h"
#include <QApplication>

int main(int argc, char *argv[])  
{
    QApplication a(argc, argv);

    firstwindow firstWin;
    firstWin.showMaximized();

    return a.exec();
}
