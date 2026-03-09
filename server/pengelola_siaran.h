#ifndef PENGELOLA_SIARAN_H
#define PENGELOLA_SIARAN_H

#include <QObject>
#include <QProcess>
#include "jendela_pengaturan.h"
#include "penyiar_kamera.h"

class PengelolaSiaran : public QObject
{
    Q_OBJECT

public:
    explicit PengelolaSiaran(QObject *parent = nullptr);
    ~PengelolaSiaran();

    void mulai(const KonfigurasiServer &config);
    void hentikan();
    bool sedangBerjalan() const;

private:
    QProcess *prosesGst;
    PenyiarKamera *penyiarKamera;
    bool berjalan;
};

#endif // PENGELOLA_SIARAN_H
