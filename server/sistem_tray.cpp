#include "sistem_tray.h"
#include <QApplication>
#include <QIcon>
#include <QTimer>

SistemTray::SistemTray(QObject *parent) : QObject(parent)
{
    // Menggunakan icon berbeda untuk Server jika ada, fallback ke kamera
    QIcon ikon = QIcon::fromTheme("camera", QIcon(":/icons/camera-ready.png"));
    
    ikonTray = new QSystemTrayIcon(ikon, this);
    jendelaPengaturan = new JendelaPengaturan();
    pengelolaSiaran = new PengelolaSiaran(this);

    buatMenu();

    QTimer *timerStatus = new QTimer(this);
    connect(timerStatus, &QTimer::timeout, this, &SistemTray::perbaruiStatus);
    timerStatus->start(2000); 

    perbaruiStatus();
}

SistemTray::~SistemTray()
{
    delete menuTray;
    delete jendelaPengaturan;
}

void SistemTray::tampilkan()
{
    ikonTray->show();
}

void SistemTray::buatMenu()
{
    menuTray = new QMenu();

    aksiStatus = new QAction("Status: Memeriksa...", this);
    aksiStatus->setEnabled(false);
    menuTray->addAction(aksiStatus);

    menuTray->addSeparator();

    aksiPengaturan = new QAction(QString::fromUtf8("⚙️ Pengaturan Siaran"), this);
    connect(aksiPengaturan, &QAction::triggered, this, &SistemTray::bukaPengaturan);
    menuTray->addAction(aksiPengaturan);

    menuTray->addSeparator();

    aksiToggle = new QAction("Mulai Siaran", this);
    connect(aksiToggle, &QAction::triggered, this, &SistemTray::toggleWebcam);
    menuTray->addAction(aksiToggle);

    menuTray->addSeparator();

    aksiKeluar = new QAction("Keluar", this);
    connect(aksiKeluar, &QAction::triggered, this, &SistemTray::keluarAplikasi);
    menuTray->addAction(aksiKeluar);

    ikonTray->setContextMenu(menuTray);
}

void SistemTray::bukaPengaturan()
{
    jendelaPengaturan->showNormal();
    jendelaPengaturan->activateWindow();
}

void SistemTray::toggleWebcam()
{
    if (pengelolaSiaran->sedangBerjalan()) {
        pengelolaSiaran->hentikan();
    } else {
        pengelolaSiaran->mulai(jendelaPengaturan->dapatkanConfig());
    }
    QTimer::singleShot(500, this, &SistemTray::perbaruiStatus);
}

void SistemTray::perbaruiStatus()
{
    bool aktif = pengelolaSiaran->sedangBerjalan();
    if (aktif) {
        QString mode = jendelaPengaturan->dapatkanConfig().mode == "udp_push" ? "UDP Push" : "HTTP/RTSP Server";
        aksiStatus->setText("Menyiarkan: AKTIF (" + mode + ")");
        aksiToggle->setText("Hentikan Siaran");
        ikonTray->setToolTip("Webcam Server (Siaran Aktif)");
        ikonTray->setIcon(QIcon::fromTheme("camera-video-active", QIcon::fromTheme("camera-web")));
    } else {
        aksiStatus->setText("Siaran: MATI");
        aksiToggle->setText("Mulai Siaran Webcam");
        ikonTray->setToolTip("Webcam Server (Diam)");
        ikonTray->setIcon(QIcon::fromTheme("camera", QIcon::fromTheme("camera")));
    }
}

void SistemTray::keluarAplikasi()
{
    pengelolaSiaran->hentikan();
    qApp->quit();
}
