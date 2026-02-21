#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication a(argc, argv);
    a.processEvents();
    MainWindow w;
    w.showMaximized();
    w.show();
    return a.exec();
}
