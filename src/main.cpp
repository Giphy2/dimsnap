#include <QApplication>
#include <QIcon>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("DimSnap");
    app.setOrganizationName("DimSnap");
    app.setQuitOnLastWindowClosed(false); // Keep running in background
    
    MainWindow window;
    window.hide(); // Start hidden, only system tray
    
    return app.exec();
}