#include "penyiar_kamera.h"
#include <QNetworkDatagram>

PenyiarKamera::PenyiarKamera(QObject *parent) 
    : QObject(parent), portAktif(0), statusSiaran(false)
{
    udpServer = new QUdpSocket(this);
    connect(udpServer, &QUdpSocket::readyRead, this, &PenyiarKamera::prosesDatagram);
}

void PenyiarKamera::mulaiSiaranDiscovery(int portStreaming)
{
    if (statusSiaran) return;
    portAktif = portStreaming;
    
    // Bind multicast untuk mendengarkan M-SEARCH standar
    udpServer->bind(QHostAddress::AnyIPv4, 1900, QUdpSocket::ShareAddress);
    udpServer->joinMulticastGroup(QHostAddress("239.255.255.250"));
    statusSiaran = true;
}

void PenyiarKamera::hentikanSiaranDiscovery()
{
    if (!statusSiaran) return;
    
    udpServer->leaveMulticastGroup(QHostAddress("239.255.255.250"));
    udpServer->close();
    statusSiaran = false;
    portAktif = 0;
}

void PenyiarKamera::prosesDatagram()
{
    while (udpServer->hasPendingDatagrams()) {
        QNetworkDatagram datagram = udpServer->receiveDatagram();
        QString pesanMasuk = QString::fromUtf8(datagram.data());

        // Jika pesan adalah query pencarian "M-SEARCH" SSDP
        if (pesanMasuk.startsWith("M-SEARCH") && (pesanMasuk.contains("ssdp:all") || pesanMasuk.contains("camera"))) {
            // Berikan balasan UPnP/SSDP dengan nama "Laptop Kamera" dan mencantumkan portAktif
            QString responsSSDP =
                "HTTP/1.1 200 OK\r\n"
                "CACHE-CONTROL: max-age=1800\r\n"
                "EXT:\r\n"
                "LOCATION: http://%1:%2/\r\n"
                "SERVER: OS/Version UPnP/1.1 LaptopCamera/1.0\r\n"
                "ST: urn:schemas-upnp-org:device:Basic:1\r\n"
                "USN: uuid:11111111-2222-3333-4444-555555555555::urn:schemas-upnp-org:device:Basic:1\r\n"
                "\r\n";
            
            // Note: lokasi parameter IP sender kita pakai di client. Yg terpenting ngirim LOCATION format
            QString responsPenuh = responsSSDP.arg("IPWebcam", QString::number(portAktif));
            udpServer->writeDatagram(responsPenuh.toUtf8(), datagram.senderAddress(), datagram.senderPort());
        }
    }
}
