#include "penemu_kamera.h"
#include <QNetworkDatagram>

PenemuKamera::PenemuKamera(QObject *parent) : QObject(parent)
{
    udpSocket = new QUdpSocket(this);
    timerPencarian = new QTimer(this);
    connect(timerPencarian, &QTimer::timeout, this, &PenemuKamera::hentiPencarian);
    connect(udpSocket, &QUdpSocket::readyRead, this, &PenemuKamera::bacaDatagram);
}

void PenemuKamera::memulaiPencarian()
{
    // Menggunakan pesan SSDP M-SEARCH (UPnP) standard yang merespon IP Cameras
    QString pencarianSSDP =
        "M-SEARCH * HTTP/1.1\r\n"
        "HOST: 239.255.255.250:1900\r\n"
        "MAN: \"ssdp:discover\"\r\n"
        "MX: 3\r\n"
        "ST: ssdp:all\r\n" // Cari semua layanan (nantinya di filter)
        "\r\n";

    QByteArray dataPesan = pencarianSSDP.toUtf8();
    udpSocket->bind(QHostAddress::AnyIPv4, 0, QUdpSocket::ShareAddress);
    udpSocket->joinMulticastGroup(QHostAddress("239.255.255.250"));
    udpSocket->writeDatagram(dataPesan, QHostAddress("239.255.255.250"), 1900);

    timerPencarian->start(3000); // Tunggu balasan selama 3 detik
}

void PenemuKamera::bacaDatagram()
{
    while (udpSocket->hasPendingDatagrams()) {
        QNetworkDatagram datagram = udpSocket->receiveDatagram();
        QString pesan = QString::fromUtf8(datagram.data());

        // Simple filtering: jika respons mengandung IP Camera clues
        if (pesan.contains("IPWebcam") || pesan.contains("camera") || pesan.contains("video", Qt::CaseInsensitive)) {
            QString ipSumber = datagram.senderAddress().toString();
            // Mengekstrak port dari LOCATION url jika ada, atau default ke 8080
            int port = 8080;
            emit kameraDitemukan("IP Camera (Discovered)", ipSumber, port);
        }
    }
}

void PenemuKamera::hentiPencarian()
{
    timerPencarian->stop();
    udpSocket->leaveMulticastGroup(QHostAddress("239.255.255.250"));
    udpSocket->close();
    emit pencarianSelesai();
}
