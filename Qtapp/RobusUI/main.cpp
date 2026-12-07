#include "mainwindow.h"
#include "firstwindow.h"
#include <QApplication>

int main(int argc, char *argv[])  
{
    QApplication a(argc, argv);

    qInstallMessageHandler([](QtMsgType, const QMessageLogContext &, const QString &msg) {
        if (msg.contains("QPainter")) return;
        fprintf(stderr, "%s\n", msg.toLocal8Bit().constData());
    });

    firstwindow firstWin;
    firstWin.showMaximized();

    return a.exec();
}
