#ifndef PENEMU_KAMERA_H
#define PENEMU_KAMERA_H

#include <QObject>
#include <QUdpSocket>
#include <QTimer>

// Implementasi sederhana mDNS/SSDP (UPnP) untuk mencari layanan IP Camera
class PenemuKamera : public QObject
{
    Q_OBJECT

public:
    explicit PenemuKamera(QObject *parent = nullptr);
    void memulaiPencarian();

signals:
    void kameraDitemukan(const QString &nama, const QString &ip, int port);
    void pencarianSelesai();

private slots:
    void bacaDatagram();
    void hentiPencarian();

private:
    QUdpSocket *udpSocket;
    QTimer *timerPencarian;
};

#endif // PENEMU_KAMERA_H
