#ifndef JENDELA_PENGATURAN_H
#define JENDELA_PENGATURAN_H

#include <QDialog>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSettings>
#include <QCheckBox>

struct KonfigurasiServer {
    QString mode;         // udp_push, http_server, rtsp_server
    QString klien_ip;     // hanya untuk udp_push
    QString port;         // port target (udp_push) atau port server listen
    QString resolusi;     // misal: 1280x720, 1920x1080
    QString framerate;    // misal: 30, 60
    bool mDNS_aktif;      // Apakah mau broadcast IP/Port ke klien?
};

class JendelaPengaturan : public QDialog
{
    Q_OBJECT

public:
    explicit JendelaPengaturan(QWidget *parent = nullptr);
    ~JendelaPengaturan();

    KonfigurasiServer dapatkanConfig() const;

private slots:
    void saatModeBerubah(const QString &mode);
    void simpanDanTutup();

private:
    void muatKonfigurasi();
    void simpanKonfigurasi();
    QString dapatkanIP() const;

    QSettings settings;
    KonfigurasiServer config;

    QComboBox *comboMode;
    QWidget *wadahUdpTarget;
    QLineEdit *editKlienIp;

    QLineEdit *editPort;
    QComboBox *comboResolusi;
    QComboBox *comboFramerate;
    QCheckBox *cekmDNS;
};

#endif // JENDELA_PENGATURAN_H
