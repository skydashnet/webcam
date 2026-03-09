#ifndef PENGELOLA_STREAMING_H
#define PENGELOLA_STREAMING_H

#include <QObject>
#include <QProcess>
#include "jendela_pengaturan.h"

class PengelolaStreaming : public QObject
{
    Q_OBJECT

public:
    explicit PengelolaStreaming(QObject *parent = nullptr);
    ~PengelolaStreaming();

    void mulai(const Konfigurasi &config);
    void hentikan();
    bool sedangBerjalan() const;

private:
    void verifikasiLinuxV4l2();
    void bersihkanLinuxV4l2();

    QProcess *prosesGst;
    bool berjalan;
};

#endif // PENGELOLA_STREAMING_H
