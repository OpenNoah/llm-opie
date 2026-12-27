#include <qfile.h>
#include <qregexp.h>
#include <qstringlist.h>
#include <qtextcodec.h>
#include <qpe/config.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "imagemoreviewer.h"
#include "imagepane.h"
#include "mp3.h"
#include "nm_map.h"

#ifndef __mips__
#define strcpy(buf, text) qstrncpy(buf, text, sizeof(buf))              // Vendor bug: long names
#endif

void ImageMoreViewer::readConfigFile()
{
    Config config("photo");
    config.setGroup("config");
    gradation = config.readNumEntry("Gradation", 1);
    playMode = 1;
    timeSec = config.readNumEntry("Time", 2);
    bgMusic = config.readNumEntry("BGMusic", 1);
    musicFile = config.readEntry("MusicFileName");
    setMode();
    view->setPlayMode(playMode);
    view->setTimeSec(timeSec);
}

void ImageMoreViewer::nextImage()
{
    if (bgMusic > 1 && IsMp3OnIdle())
        PlayMusicFile();
    filename = NM_Map::nextImage(&imageKey);
    QPixmap pm;
    QImage image(filename);
    convert(image, pm);
    setPixmap(pm);
}

void ImageMoreViewer::randomCircleImage()
{
    if (bgMusic > 1 && IsMp3OnIdle())
        PlayMusicFile();
    int count = NM_Map::count();
    srand(time(0));
    int number = rand();
#ifndef __mips__                        // Vendor bug: a division by 0 without pictures
    if (!count)
        return;
#endif
    imageKey = QString("%1").arg(number % count);
    filename = NM_Map::preImage(&imageKey);
    QPixmap pm;
    QImage image(filename);
    convert(image, pm);
    setPixmap(pm);
}

void ImageMoreViewer::PlayMusicFile()
{
    if (bgMusic == 1)
        return;
    char name[256] = {0};
    memset(name, 0, 256);
    if (bgMusic == 2) {
        char command[256];
        memset(command, 0, 256);
        char tmp[] = "/Settings/searchTmpFile";
        sprintf(command, "find %s -name '*.mp3' -type f > %s", "/mnt/UsrDisk/娱乐/诺亚音乐/", tmp);
        system(command);
        QFile f(tmp);
        QStringList files;
        if (f.open(IO_ReadOnly)) {
            char line[256];
            while (f.readLine(line, 255) != -1) {
                QString path = QTextCodec::codecForName("gbk")->toUnicode(line);
                path.replace(QRegExp("[\r\n]"), "");
                files.append(path);
            }
            f.close();
        }
        int count = files.count();
        if (count > 0) {
            int i = rand() % count;
            QString path = files[i];
            strcpy(name, QTextCodec::codecForName("gbk")->fromUnicode(path));
        }
    } else
        strcpy(name, QTextCodec::codecForName("gbk")->fromUnicode(musicFile));
    printf("=======%s========\n", name);
    playmp3(name);
}

void ImageMoreViewer::randomImage()
{
    int count = NM_Map::count();
    srand(time(0));
    int number = rand();
#ifndef __mips__                        // Vendor bug: a division by 0 without pictures
    if (!count)
        return;
#endif
    imageKey = QString("%1").arg(number % count);
    filename = NM_Map::preImage(&imageKey, false);
    QPixmap pm;
    QImage image(filename);
    convert(image, pm);
    setPixmap(pm);
}

ImageMoreViewer::~ImageMoreViewer()
{
    if (view)
        delete view;
}

ImageMoreViewer::ImageMoreViewer(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    QPixmap pm;
    view = new ImageWidget(this);
    stopped = true;
    filename = QString();
    playing = false;
}

void ImageMoreViewer::nextPicture()
{
    filename = NM_Map::nextImage(&imageKey, false);
    if (imageKey.isNull()) {
        close(true);
        return;
    }
    QPixmap pm;
    QImage image(imageKey);             // Vendor bug: the number, not the file name
    convert(image, pm);
    setPixmap(pm);
}

void ImageMoreViewer::preImage()
{
    filename = NM_Map::preImage(&imageKey);
    QPixmap pm;
    QImage image(filename);
    convert(image, pm);
    setPixmap(pm);
}

void ImageMoreViewer::prePicture()
{
    filename = NM_Map::preImage(&imageKey, false);
    if (imageKey.isNull()) {
        close(true);
        return;
    }
    QPixmap pm;
    QImage image(imageKey);             // Vendor bug: the number, not the file name
    convert(image, pm);
    setPixmap(pm);
}

void ImageMoreViewer::convert(QImage &image, QPixmap &pm)
{
#ifndef __mips__                        // Vendor bug: read as 32 bits a pixel in any case
    image = image.convertDepth(32);
#endif
    if (image.width() >= image.height())
        pm.convertFromImage(image.smoothScale(320, 240));
    else {
        QImage dest;
        dest.create(image.height(), image.width(), image.depth());
        for (int y = 0; y < image.height(); y++) {
            unsigned int *src = (unsigned int *)image.scanLine(y);
            for (int x = 0; x < image.width(); x++) {
                unsigned int *d = (unsigned int *)dest.scanLine(image.width() - x - 1);
                d[y] = src[x];
            }
        }
        pm.convertFromImage(dest.smoothScale(320, 240));
    }
}

void ImageMoreViewer::setPixmap(const QPixmap &pm)
{
    view->setPixmap(pm);
    view->resize(pm.width(), pm.height());
    view->setTimerStart();
}

void ImageMoreViewer::setFilePath(QString &key)
{
    imageKey = key;
}

void ImageMoreViewer::setMode()
{
    disconnect(view, SIGNAL(finished()), 0, 0);
    switch (gradation) {
    case 1:
        connect(view, SIGNAL(finished()), this, SLOT(nextImage()));
        break;
    case 2:
        connect(view, SIGNAL(finished()), this, SLOT(randomCircleImage()));
        break;
    }
}

void ImageMoreViewer::closeEvent(QCloseEvent *)
{
    hide();
    view->StopPlay();
    emit finished();
}

void ImageMoreViewer::StopPlay()
{
    if (!IsMp3OnIdle())
        StopMp3();
    view->StopPlay();
    emit finished();
}

void ImageMoreViewer::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape)
        close();
}

void ImageMoreViewer::closeView()
{
    close(true);
}
