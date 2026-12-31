#include "mainwindow.h"

#include <QApplication>
#include <QSplashScreen>
#include <QTimer>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Create and show the splash screen
    QPixmap splashImage(":/icons/FB_bg.ico");  // Replace with the path to your logo
    QSplashScreen splash(splashImage);
    splash.show();

    // Add a delay (optional)
    QTimer::singleShot(3000, &splash, &QSplashScreen::close);  // Show the splash screen for 3 seconds

    MainWindow w;
    w.show();
    return a.exec();
}
