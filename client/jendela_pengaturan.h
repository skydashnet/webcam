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
#include "penemu_kamera.h"

struct Konfigurasi {
    QString mode;
    QString listen_port;
    QString server_ip;
    QString server_port;
    QString http_path;
    QString rtsp_path;
};

class JendelaPengaturan : public QDialog
{
    Q_OBJECT

public:
    explicit JendelaPengaturan(QWidget *parent = nullptr);
    ~JendelaPengaturan();

    Konfigurasi dapatkanConfig() const;

private slots:
    void saatModeBerubah(const QString &mode);
    void simpanDanTutup();
    void cariKameraOtomaits();
    void kameraDitemukan(const QString &nama, const QString &ip, int port);
    void pencarianSelesai();

private:
    void muatKonfigurasi();
    void simpanKonfigurasi();
    QString dapatkanIP() const;

    QSettings settings;
    Konfigurasi config;
    PenemuKamera *penemu;

    QComboBox *comboMode;
    QWidget *wadahUdp;
    QLineEdit *editListenPort;

    QWidget *wadahPull;
    QLineEdit *editServerIp;
    QLineEdit *editServerPort;
    QLabel *labelPath;
    QLineEdit *editPath;
    
    QPushButton *btnCari;
    QLabel *labelCari;
    
    QList<QString> kameraDitemukanList;
};

#endif // JENDELA_PENGATURAN_H
