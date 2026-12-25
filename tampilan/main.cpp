#include "MainWindow.h"

#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("Pencarian Lagu");
    QApplication::setOrganizationName("SpotifySearchProject");

    MainWindow window;
    window.show();

    return app.exec();
}   
