#include <QApplication>
#include <QMessageBox>
#include "sistem_tray.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setQuitOnLastWindowClosed(false); // Biarkan aplikasi berjalan di background walau jendela ditutup

    if (!QSystemTrayIcon::isSystemTrayAvailable()) {
        QMessageBox::critical(nullptr, "Webcam Receiver",
                              "Sistem tray tidak terdeteksi pada sistem ini.");
        return 1;
    }

    SistemTray tray;
    tray.tampilkan();

    return app.exec();
}
