#include "pengelola_siaran.h"
#include <QDebug>
#include <QSysInfo>
#include <QTimer>

PengelolaSiaran::PengelolaSiaran(QObject *parent) 
    : QObject(parent), berjalan(false)
{
    prosesGst = new QProcess(this);
    penyiarKamera = new PenyiarKamera(this);
    
    connect(prosesGst, &QProcess::started, this, [=]() { berjalan = true; });
    connect(prosesGst, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, [=]() {
                berjalan = false;
                penyiarKamera->hentikanSiaranDiscovery();
            });
}

PengelolaSiaran::~PengelolaSiaran()
{
    hentikan();
}

bool PengelolaSiaran::sedangBerjalan() const
{
    return berjalan || prosesGst->state() == QProcess::Running;
}

void PengelolaSiaran::hentikan()
{
    penyiarKamera->hentikanSiaranDiscovery();
    if (sedangBerjalan()) {
        prosesGst->terminate();
        if (!prosesGst->waitForFinished(3000)) {
            prosesGst->kill();
        }
        berjalan = false;
    }
}

void PengelolaSiaran::mulai(const KonfigurasiServer &config)
{
    if (sedangBerjalan()) return;

    QString osTipe = QSysInfo::productType();
    QString gstCommand = "gst-launch-1.0";
    QStringList args;

    // Tentukan sumber video berdasarkan OS
    QString targetSrc;
    if (osTipe == "arch" || osTipe.contains("linux") || osTipe == "debian" || osTipe == "ubuntu") {
        targetSrc = "v4l2src"; // Gunakan default webcam laptop (biasanya /dev/video0)
    } else {
        targetSrc = "mfvideosrc"; // Windows Media Foundation
    }

    // Resolusi & FPS
    QString capsVideo = QString("video/x-raw,width=%1,height=%2,framerate=%3/1")
        .arg(config.resolusi.split('x')[0], config.resolusi.split('x')[1], config.framerate);

    if (config.mode == "udp_push") {
        args << "-v" << targetSrc << "!" << capsVideo << "!" << "videoconvert"
             << "!" << "jpegenc" << "!" << "rtpjpegpay"
             << "!" << "udpsink" << "host=" + config.klien_ip << "port=" + config.port;
             
    } else if (config.mode == "http_server") {
        // HTTP Server MJPEG via tcpserversink (Simple implementation)
        args << "-v" << targetSrc << "!" << capsVideo << "!" << "videoconvert"
             << "!" << "jpegenc" << "!" << "multipartmux" << "boundary=spioncama"
             << "!" << "tcpserversink" << "host=0.0.0.0" << "port=" + config.port;

        if (config.mDNS_aktif && config.port.toInt() > 0) {
            penyiarKamera->mulaiSiaranDiscovery(config.port.toInt());
        }

    } else if (config.mode == "rtsp_server") {
        // Native RTSP Server di GStreamer biasanya butuh library gst-rtsp-server.
        // Di sini kita sediakan argumen dummy-placeholder jika library tidak ada.
        args << "-v" << targetSrc << "!" << capsVideo << "!" << "videoconvert"
             << "!" << "x264enc" << "tune=zerolatency" << "!" << "rtph264pay"
             << "!" << "udpsink" << "host=127.0.0.1" << "port=" + config.port; 
             // Catatan: idealnya harus program rtsp-server custom utk ini.
        
        if (config.mDNS_aktif && config.port.toInt() > 0) {
            penyiarKamera->mulaiSiaranDiscovery(config.port.toInt());
        }
    }

    prosesGst->start(gstCommand, args);
    QTimer::singleShot(500, this, [=](){
       if(prosesGst->state() != QProcess::Running) berjalan = false;
    });
}
