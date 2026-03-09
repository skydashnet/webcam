#ifndef SISTEM_TRAY_H
#define SISTEM_TRAY_H

#include <QSystemTrayIcon>
#include <QObject>
#include <QMenu>
#include <QAction>
#include "jendela_pengaturan.h"
#include "pengelola_siaran.h"

class SistemTray : public QObject
{
    Q_OBJECT

public:
    explicit SistemTray(QObject *parent = nullptr);
    ~SistemTray();
    void tampilkan();

private slots:
    void bukaPengaturan();
    void toggleWebcam();
    void perbaruiStatus();
    void keluarAplikasi();

private:
    void buatMenu();

    QSystemTrayIcon *ikonTray;
    QMenu *menuTray;

    QAction *aksiStatus;
    QAction *aksiPengaturan;
    QAction *aksiToggle;
    QAction *aksiKeluar;

    JendelaPengaturan *jendelaPengaturan;
    PengelolaSiaran *pengelolaSiaran;
};

#endif // SISTEM_TRAY_H
