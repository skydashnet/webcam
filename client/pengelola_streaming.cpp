#include "pengelola_streaming.h"
#include <QDebug>
#include <QSysInfo>
#include <QTimer>

PengelolaStreaming::PengelolaStreaming(QObject *parent) 
    : QObject(parent), berjalan(false)
{
    prosesGst = new QProcess(this);
    connect(prosesGst, &QProcess::started, this, [=]() { berjalan = true; });
    connect(prosesGst, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, [=]() { berjalan = false; });
}

PengelolaStreaming::~PengelolaStreaming()
{
    hentikan();
}

bool PengelolaStreaming::sedangBerjalan() const
{
    return berjalan || prosesGst->state() == QProcess::Running;
}

void PengelolaStreaming::hentikan()
{
    if (sedangBerjalan()) {
        prosesGst->terminate();
        if (!prosesGst->waitForFinished(3000)) {
            prosesGst->kill();
        }
        berjalan = false;
        bersihkanLinuxV4l2();
    }
}

void PengelolaStreaming::mulai(const Konfigurasi &config)
{
    if (sedangBerjalan()) return;

    QString osTipe = QSysInfo::productType();
    QString gstCommand = "gst-launch-1.0";
    QStringList args;

    // Persiapan output sink (Linux v4l2 vs Windows dshow)
    QString targetSink;
    if (osTipe == "arch" || osTipe.contains("linux") || osTipe == "debian" || osTipe == "ubuntu") {
        verifikasiLinuxV4l2();
        targetSink = "v4l2sink device=/dev/video10";
    } else {
        // Asumsi windows -> obsvirtualcamera atau direktori raw, utk demo pakai autovideosink
        targetSink = "autovideosink"; 
    }

    if (config.mode == "udp_listen") {
        args << "-v" << "udpsrc" << "port=" + config.listen_port 
             << "caps=application/x-rtp,media=video,encoding-name=JPEG"
             << "!" << "queue" << "max-size-buffers=0" << "max-size-time=0" << "max-size-bytes=0"
             << "!" << "rtpjpegdepay" << "!" << "jpegdec" << "!" << "videoconvert"
             << "!" << "video/x-raw,format=YUY2"
             << "!" << targetSink.split(' ');
             
    } else if (config.mode == "http_pull") {
        QString url = QString("http://%1:%2%3").arg(config.server_ip, config.server_port, config.http_path);
        args << "-v" << "souphttpsrc" << "location=" + url << "is-live=true"
             << "!" << "multipartdemux" << "!" << "jpegdec" << "!" << "videoconvert"
             << "!" << "video/x-raw,format=YUY2"
             << "!" << targetSink.split(' ');
             
    } else if (config.mode == "rtsp_pull") {
        QString url = QString("rtsp://%1:%2%3").arg(config.server_ip, config.server_port, config.rtsp_path);
        args << "-v" << "rtspsrc" << "location=" + url << "latency=100"
             << "!" << "rtph264depay" << "!" << "decodebin" << "!" << "videoconvert"
             << "!" << "video/x-raw,format=YUY2"
             << "!" << targetSink.split(' ');
    }

    prosesGst->start(gstCommand, args);
    // Timeout jika proses gagal segera
    QTimer::singleShot(500, this, [=](){
       if(prosesGst->state() != QProcess::Running) berjalan = false;
    });
}

void PengelolaStreaming::verifikasiLinuxV4l2()
{
    // Coba load modul (asumsi sudoers sudah diijinkan tanpa pass)
    QProcess::execute("sudo", {"modprobe", "v4l2loopback", "devices=1", "video_nr=10", "card_label=LaptopCam", "exclusive_caps=1"});
}

void PengelolaStreaming::bersihkanLinuxV4l2()
{
    QProcess::execute("sudo", {"rmmod", "v4l2loopback"});
}
