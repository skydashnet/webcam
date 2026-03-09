#ifndef PENYIAR_KAMERA_H
#define PENYIAR_KAMERA_H

#include <QObject>
#include <QUdpSocket>

// Menjawab request SSDP dari jaringan lokal agar kamera ini "Ditemukan"
class PenyiarKamera : public QObject
{
    Q_OBJECT

public:
    explicit PenyiarKamera(QObject *parent = nullptr);
    void mulaiSiaranDiscovery(int portStreaming);
    void hentikanSiaranDiscovery();

private slots:
    void prosesDatagram();

private:
    QUdpSocket *udpServer;
    int portAktif;
    bool statusSiaran;
};

#endif // PENYIAR_KAMERA_H
