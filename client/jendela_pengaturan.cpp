#include "jendela_pengaturan.h"
#include <QNetworkInterface>
#include <QHostAddress>

JendelaPengaturan::JendelaPengaturan(QWidget *parent)
    : QDialog(parent), settings("WebcamReceiver", "Config", this)
{
    setWindowTitle(QString::fromUtf8("Pengaturan Webcam Receiver"));
    setMinimumSize(400, 300);

    penemu = new PenemuKamera(this);
    connect(penemu, &PenemuKamera::kameraDitemukan, this, &JendelaPengaturan::kameraDitemukan);
    connect(penemu, &PenemuKamera::pencarianSelesai, this, &JendelaPengaturan::pencarianSelesai);

    muatKonfigurasi();

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // Info IP
    mainLayout->addWidget(new QLabel("IP Laptop Ini: " + dapatkanIP(), this));

    // Mode Selector
    mainLayout->addWidget(new QLabel("Mode Koneksi:", this));
    comboMode = new QComboBox(this);
    comboMode->addItem(QString::fromUtf8("💻 Terima Streaming dari HP (UDP Push)"), "udp_listen");
    comboMode->addItem(QString::fromUtf8("📡 Tarik dari IP Camera (HTTP MJPEG)"), "http_pull");
    comboMode->addItem(QString::fromUtf8("📹 Tarik dari IP Camera (RTSP)"), "rtsp_pull");
    connect(comboMode, QOverload<int>::of(&QComboBox::currentIndexChanged),
            [=](int index){ saatModeBerubah(comboMode->itemData(index).toString()); });
    mainLayout->addWidget(comboMode);

    // UDP Widget
    wadahUdp = new QWidget(this);
    QVBoxLayout *udpLayout = new QVBoxLayout(wadahUdp);
    udpLayout->setContentsMargins(0, 0, 0, 0);
    udpLayout->addWidget(new QLabel("Port Laptop (Listen):"));
    editListenPort = new QLineEdit(config.listen_port);
    udpLayout->addWidget(editListenPort);
    mainLayout->addWidget(wadahUdp);

    // Pull Widget
    wadahPull = new QWidget(this);
    QVBoxLayout *pullLayout = new QVBoxLayout(wadahPull);
    pullLayout->setContentsMargins(0, 0, 0, 0);
    
    QHBoxLayout *discLayout = new QHBoxLayout();
    btnCari = new QPushButton(QString::fromUtf8("🔍 Otomatis Cari Kamera"));
    connect(btnCari, &QPushButton::clicked, this, &JendelaPengaturan::cariKameraOtomaits);
    discLayout->addWidget(btnCari);
    pullLayout->addLayout(discLayout);

    labelCari = new QLabel("");
    pullLayout->addWidget(labelCari);

    pullLayout->addWidget(new QLabel("IP Server/Kamera:"));
    editServerIp = new QLineEdit(config.server_ip);
    pullLayout->addWidget(editServerIp);

    pullLayout->addWidget(new QLabel("Port:"));
    editServerPort = new QLineEdit(config.server_port);
    pullLayout->addWidget(editServerPort);

    labelPath = new QLabel("Path URL (opsional):");
    pullLayout->addWidget(labelPath);
    editPath = new QLineEdit();
    pullLayout->addWidget(editPath);

    mainLayout->addWidget(wadahPull);

    // Action Buttons
    QHBoxLayout *btnLayout = new QHBoxLayout();
    QPushButton *btnBatal = new QPushButton("Batal");
    connect(btnBatal, &QPushButton::clicked, this, &QDialog::reject);
    QPushButton *btnSimpan = new QPushButton("Simpan");
    connect(btnSimpan, &QPushButton::clicked, this, &JendelaPengaturan::simpanDanTutup);

    btnLayout->addStretch();
    btnLayout->addWidget(btnBatal);
    btnLayout->addWidget(btnSimpan);
    mainLayout->addLayout(btnLayout);

    // Set nilai awal combobox yang memicu update visibilitas
    int index = comboMode->findData(config.mode);
    if (index != -1) {
        comboMode->setCurrentIndex(index);
        saatModeBerubah(config.mode);
    }
}

JendelaPengaturan::~JendelaPengaturan() {}

Konfigurasi JendelaPengaturan::dapatkanConfig() const { return config; }

void JendelaPengaturan::saatModeBerubah(const QString &mode)
{
    if (mode == "udp_listen") {
        wadahUdp->show();
        wadahPull->hide();
    } else {
        wadahUdp->hide();
        wadahPull->show();
        if (mode == "http_pull") {
            editPath->setText(config.http_path);
            labelPath->setText("Path HTTP (misal: /video):");
        } else {
            editPath->setText(config.rtsp_path);
            labelPath->setText("Path RTSP (misal: /h264_ulaw.sdp):");
        }
    }
}

void JendelaPengaturan::muatKonfigurasi()
{
    config.mode = settings.value("mode", "udp_listen").toString();
    config.listen_port = settings.value("listen_port", "5000").toString();
    config.server_ip = settings.value("server_ip", "").toString();
    config.server_port = settings.value("server_port", "8080").toString();
    config.http_path = settings.value("http_path", "/video").toString();
    config.rtsp_path = settings.value("rtsp_path", "/h264_ulaw.sdp").toString();
}

void JendelaPengaturan::simpanKonfigurasi()
{
    config.mode = comboMode->currentData().toString();
    config.listen_port = editListenPort->text();
    config.server_ip = editServerIp->text();
    config.server_port = editServerPort->text();
    
    if (config.mode == "http_pull") {
        config.http_path = editPath->text();
    } else if (config.mode == "rtsp_pull") {
        config.rtsp_path = editPath->text();
    }

    settings.setValue("mode", config.mode);
    settings.setValue("listen_port", config.listen_port);
    settings.setValue("server_ip", config.server_ip);
    settings.setValue("server_port", config.server_port);
    settings.setValue("http_path", config.http_path);
    settings.setValue("rtsp_path", config.rtsp_path);
}

void JendelaPengaturan::simpanDanTutup()
{
    simpanKonfigurasi();
    accept();
}

void JendelaPengaturan::cariKameraOtomaits()
{
    labelCari->setText("Mencari kamera di jaringan (3 detik)...");
    btnCari->setEnabled(false);
    kameraDitemukanList.clear();
    penemu->memulaiPencarian();
}

void JendelaPengaturan::kameraDitemukan(const QString &nama, const QString &ip, int port)
{
    QString kemeraFull = QString("%1 (%2:%3)").arg(nama, ip, QString::number(port));
    if (!kameraDitemukanList.contains(kemeraFull)) {
        kameraDitemukanList.append(kemeraFull);
        editServerIp->setText(ip);
        editServerPort->setText(QString::number(port));
        labelCari->setText("Ketemu: " + kemeraFull);
    }
}

void JendelaPengaturan::pencarianSelesai()
{
    btnCari->setEnabled(true);
    if (kameraDitemukanList.isEmpty()) {
        labelCari->setText("Tidak ditemukan kamera otomatis.");
    }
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
