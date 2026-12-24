#include "MainWindow.h"

#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("Spotify Track Search");
    QApplication::setOrganizationName("SpotifySearchProject");

    MainWindow window;
    window.show();

    return app.exec();
}   
