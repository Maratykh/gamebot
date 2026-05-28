#include "mainwindow.h"

#include <QApplication>

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);
    Game game{};
    Controller controller{ game };
    MainWindow w{ game, controller };
    w.show();
    return a.exec();
}