#include "sistem_tray.h"
#include <QApplication>
#include <QIcon>
#include <QTimer>

SistemTray::SistemTray(QObject *parent) : QObject(parent)
{
    // Coba load ikon standar dari sistem tema
    QIcon ikon = QIcon::fromTheme("camera-video", QIcon(":/icons/camera-video.png"));
    
    ikonTray = new QSystemTrayIcon(ikon, this);
    jendelaPengaturan = new JendelaPengaturan();
    pengelolaStreaming = new PengelolaStreaming(this);

    buatMenu();

    // Timer untuk cek status background (misalnya jika process mati mendadak)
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

    aksiPengaturan = new QAction(QString::fromUtf8("⚙️ Pengaturan IP & Mode"), this);
    connect(aksiPengaturan, &QAction::triggered, this, &SistemTray::bukaPengaturan);
    menuTray->addAction(aksiPengaturan);

    menuTray->addSeparator();

    aksiToggle = new QAction("Toggle Webcam", this);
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
    if (pengelolaStreaming->sedangBerjalan()) {
        pengelolaStreaming->hentikan();
    } else {
        pengelolaStreaming->mulai(jendelaPengaturan->dapatkanConfig());
    }
    QTimer::singleShot(500, this, &SistemTray::perbaruiStatus);
}

void SistemTray::perbaruiStatus()
{
    bool aktif = pengelolaStreaming->sedangBerjalan();
    if (aktif) {
        QString mode = jendelaPengaturan->dapatkanConfig().mode == "udp_listen" ? "UDP Push" : "Pull Stream";
        aksiStatus->setText("Status: AKTIF (" + mode + ")");
        aksiToggle->setText("Stop Webcam Receiver");
        ikonTray->setToolTip("Webcam Receiver (Aktif)");
        // Tetapkan ikon aktif jika ada (fallback ke set yang sama)
        ikonTray->setIcon(QIcon::fromTheme("camera-video"));
    } else {
        aksiStatus->setText("Status: MATI");
        aksiToggle->setText("Start Webcam Receiver");
        ikonTray->setToolTip("Webcam Receiver (Mati)");
        ikonTray->setIcon(QIcon::fromTheme("camera-video-symbolic", QIcon::fromTheme("camera-web")));
    }
}

void SistemTray::keluarAplikasi()
{
    pengelolaStreaming->hentikan();
    qApp->quit();
}
