#include "jendela_pengaturan.h"
#include <QNetworkInterface>
#include <QHostAddress>

JendelaPengaturan::JendelaPengaturan(QWidget *parent)
    : QDialog(parent), settings("WebcamServer", "Config", this)
{
    setWindowTitle(QString::fromUtf8("Pengaturan Penyiar Webcam (Server)"));
    setMinimumSize(400, 320);

    muatKonfigurasi();

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // Info IP Server
    mainLayout->addWidget(new QLabel("IP Server/Laptop Ini: " + dapatkanIP(), this));

    // Mode Selector
    mainLayout->addWidget(new QLabel("Mode Siaran:", this));
    comboMode = new QComboBox(this);
    comboMode->addItem(QString::fromUtf8("💻 Dorong langsung ke IP Klien (UDP Push)"), "udp_push");
    comboMode->addItem(QString::fromUtf8("📡 Buka Server HTTP (MJPEG)"), "http_server");
    comboMode->addItem(QString::fromUtf8("📹 Buka Server RTSP (H.264)"), "rtsp_server");
    connect(comboMode, QOverload<int>::of(&QComboBox::currentIndexChanged),
            [=](int index){ saatModeBerubah(comboMode->itemData(index).toString()); });
    mainLayout->addWidget(comboMode);

    // Klien Target (Hanya untuk UDP Push)
    wadahUdpTarget = new QWidget(this);
    QVBoxLayout *udpLayout = new QVBoxLayout(wadahUdpTarget);
    udpLayout->setContentsMargins(0, 0, 0, 0);
    udpLayout->addWidget(new QLabel("IP Klien Penerima (opsional jika UDP):"));
    editKlienIp = new QLineEdit(config.klien_ip);
    editKlienIp->setPlaceholderText("Contoh: 192.168.1.100");
    udpLayout->addWidget(editKlienIp);
    mainLayout->addWidget(wadahUdpTarget);

    mainLayout->addWidget(new QLabel("Port (Kirim Ke / Mendengarkan Di):"));
    editPort = new QLineEdit(config.port);
    mainLayout->addWidget(editPort);

    mainLayout->addWidget(new QLabel("Resolusi Video:"));
    comboResolusi = new QComboBox(this);
    comboResolusi->addItem("640x480", "640x480");
    comboResolusi->addItem("1280x720", "1280x720");
    comboResolusi->addItem("1920x1080", "1920x1080");
    int resIdx = comboResolusi->findData(config.resolusi);
    if(resIdx != -1) comboResolusi->setCurrentIndex(resIdx);
    mainLayout->addWidget(comboResolusi);

    mainLayout->addWidget(new QLabel("Framerate (FPS):"));
    comboFramerate = new QComboBox(this);
    comboFramerate->addItem("15 FPS", "15");
    comboFramerate->addItem("30 FPS", "30");
    comboFramerate->addItem("60 FPS", "60");
    int fpsIdx = comboFramerate->findData(config.framerate);
    if(fpsIdx != -1) comboFramerate->setCurrentIndex(fpsIdx);
    mainLayout->addWidget(comboFramerate);

    cekmDNS = new QCheckBox(QString::fromUtf8("Siarkan kehadiran kamera ke lokal (mDNS) agar Klien bisa otomatis Connect"), this);
    cekmDNS->setChecked(config.mDNS_aktif);
    mainLayout->addWidget(cekmDNS);

    // Action Buttons
    QHBoxLayout *btnLayout = new QHBoxLayout();
    QPushButton *btnBatal = new QPushButton("Batal");
    connect(btnBatal, &QPushButton::clicked, this, &QDialog::reject);
    QPushButton *btnSimpan = new QPushButton("Simpan Konfigurasi");
    connect(btnSimpan, &QPushButton::clicked, this, &JendelaPengaturan::simpanDanTutup);

    btnLayout->addStretch();
    btnLayout->addWidget(btnBatal);
    btnLayout->addWidget(btnSimpan);
    mainLayout->addLayout(btnLayout);

    int index = comboMode->findData(config.mode);
    if (index != -1) {
        comboMode->setCurrentIndex(index);
        saatModeBerubah(config.mode);
    }
}

JendelaPengaturan::~JendelaPengaturan() {}

KonfigurasiServer JendelaPengaturan::dapatkanConfig() const { return config; }

void JendelaPengaturan::saatModeBerubah(const QString &mode)
{
    if (mode == "udp_push") {
        wadahUdpTarget->show();
        cekmDNS->setEnabled(false); // UDP Push tidak butuh mDNS discovery dari sisi server
    } else {
        wadahUdpTarget->hide();
        cekmDNS->setEnabled(true);
    }
}

void JendelaPengaturan::muatKonfigurasi()
{
    config.mode = settings.value("mode", "http_server").toString();
    config.klien_ip = settings.value("klien_ip", "192.168.1.100").toString();
    config.port = settings.value("port", "8080").toString();
    config.resolusi = settings.value("resolusi", "1280x720").toString();
    config.framerate = settings.value("framerate", "30").toString();
    config.mDNS_aktif = settings.value("mDNS_aktif", true).toBool();
}

void JendelaPengaturan::simpanKonfigurasi()
{
    config.mode = comboMode->currentData().toString();
    config.klien_ip = editKlienIp->text();
    config.port = editPort->text();
    config.resolusi = comboResolusi->currentData().toString();
    config.framerate = comboFramerate->currentData().toString();
    config.mDNS_aktif = cekmDNS->isChecked();

    settings.setValue("mode", config.mode);
    settings.setValue("klien_ip", config.klien_ip);
    settings.setValue("port", config.port);
    settings.setValue("resolusi", config.resolusi);
    settings.setValue("framerate", config.framerate);
    settings.setValue("mDNS_aktif", config.mDNS_aktif);
}

void JendelaPengaturan::simpanDanTutup()
{
    simpanKonfigurasi();
    accept();
}

QString JendelaPengaturan::dapatkanIP() const
{
    const QHostAddress &localhost = QHostAddress(QHostAddress::LocalHost);
    for (const QHostAddress &address : QNetworkInterface::allAddresses()) {
        if (address.protocol() == QAbstractSocket::IPv4Protocol && address != localhost)
             return address.toString();
    }
    return "127.0.0.1";
}
