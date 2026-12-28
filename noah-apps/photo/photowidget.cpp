#include <qdir.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qiconview.h>
#include <qimage.h>
#include <qpixmap.h>
#include <qregexp.h>
#include <qscrollbar.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/applnk.h>
#include <qpe/config.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include "buttonimages.h"
#include "effects.h"
#include "filemanagercomb.h"
#include "imagemoreviewer.h"
#include "imagesetdialog.h"
#include "imageviewer.h"
#include "mp3.h"
#include "nmfilebrowser.h"
#include "nmmessagedialog.h"
#include "nmqiconviewitem.h"
#include "nm_map.h"
#include "photowaiting.h"
#include "photowidget.h"

#ifndef __mips__
#define sprintf(buf, ...) snprintf(buf, sizeof(buf), __VA_ARGS__)       // Vendor bug: long names
#define strcpy(buf, text) qstrncpy(buf, text, sizeof(buf))
#endif

#ifdef NOAH_HOST_PORT
#include <qlabel.h>
#include <qpainter.h>
#include <qpe/noahfileops.h>
#include <qpe/noahmedialist.h>
#include <qpe/noahresize.h>
#include <qpe/noahrootfs.h>
#include "photoscreen.h"
#define PICTURES "bmp jpg jpeg png gif"
#define COLUMNS columns()
#define PER_PAGE perPage()
#else
#define COLUMNS 3
#define PER_PAGE 6
#endif

static int pictureCount;
static int tmpCount;
static int lastPicture;

void PhotoWidget::SetDestopBackGroundPixmap(int mode)
{
    desktopMode = mode;
    QTimer::singleShot(0, this, SLOT(SetDestop()));
}

void PhotoWidget::setViewMode()
{
    if (!setDialog)
        setDialog = new ImageSetDialog(0);
    setDialog->readConfigFile();
    setDialog->show();
}

void PhotoWidget::StopPlaySliter(bool on)
{
#ifndef NOAH_HOST_PORT           // PhotoScreen
    playTimer->stop();
    StopShowImage(on);
    StopPlayMp3();
    releaseMouse();
    playing = false;
    showMaximized();
#endif
}

void PhotoWidget::StopPlayMp3()
{
    if (bgMusic == 1)
        return;
    if (!IsMp3OnIdle())
        StopMp3();
#ifndef NOAH_HOST_PORT
    showMaximized();
#endif
}

void PhotoWidget::SetDestop()
{
    QIconViewItem *item = icons->currentItem();
    if (!item)
        return;
    Global::setDesktopBackgroupMode(desktopMode);
    QString path;
    path = pictures->find(item->key().toInt()).data();
    path = analyzeImage(path);
    Global::setDesktopBackgroupPixmap(QPixmap(path));
}

PhotoWidget::PhotoWidget(const QString &dir)
    : NMQDialog(0, 0, false, 0, false), setDialog(0), playing(false), playTimer(0), current(dir)
{
#ifdef NOAH_HOST_PORT
    noahOwnLayout(this);
    icons = 0;
    shownPerPage = 0;
    first = 0;
    effect = 0;
    bgMusic = 1;
#endif
    setCaption(QObject::tr("photo"));
    setName("PhotoWidget");
    setWFlags(getWFlags() | WResizeNoErase | WRepaintNoErase);
    clearWFlags(WStyle_Minimize);
    setWFlags(getWFlags() | WStyle_ContextHelp);
    QFont font("noah", 12, 50, false);
    setFont(font);
    NM_Map::createMap();
    pictures = NM_Map::getMap();
    dirText = new FileManagerComb(this);
    dirText->setGeometry(0, 0, 320, 20);
    dirText->dispText("/mnt/UsrDisk/娱乐/我的相册");
    connect(dirText, SIGNAL(dispDirList(QString)), this, SLOT(OpenImageFile(QString)));
    icons = new QIconView(this);
    icons->setGeometry(0, 20, 320, 194);
    icons->setSelectionMode(QIconView::NoSelection);
    icons->setMaxItemWidth(94);
    icons->setVScrollBarMode(QScrollView::AlwaysOff);
    connect(icons, SIGNAL(clicked(QIconViewItem *)), this, SLOT(PictureView(QIconViewItem *)));
    connect(icons, SIGNAL(returnPressed (QIconViewItem *)), this, SLOT(PictureView(QIconViewItem *)));
    connect(icons, SIGNAL(currentChanged (QIconViewItem *)), this, SLOT(refreshDirText()));
    bar = new QScrollBar(this);
    bar->setOrientation(QScrollBar::Vertical);
    bar->setTracking(false);
    bar->setGeometry(304, 20, 16, 194);
    bar->setMinValue(0);
    bar->setPageStep(1);
    connect(bar, SIGNAL(valueChanged (int )), this, SLOT(procScrollBar(int)));
    bar->hide();
    viewer = new ImageViewer(0, 0, WRepaintNoErase);
#ifdef NOAH_HOST_PORT
    moreViewer = 0;
    screen = new PhotoScreen;
    connect(screen, SIGNAL(nextShown()), this, SLOT(procTimeOut()));
    connect(screen, SIGNAL(finished(QString &,QString &)), this, SLOT(StopPlayMp3()));
#else
    moreViewer = new ImageMoreViewer(0, 0, 0);
    connect(moreViewer, SIGNAL(finished()), this, SLOT(StopPlayMp3()));
    connect(moreViewer, SIGNAL(MusicStoped()), this, SLOT(PlayMusicFile()));    // Vendor bug: not a slot
#endif
    browser = 0;
    busy = false;
    playTimer = new QTimer(this);
#ifndef NOAH_HOST_PORT
    connect(playTimer, SIGNAL(timeout()), this, SLOT(procTimeOut()));
#endif
    addTimer = new QTimer(this);
    connect(addTimer, SIGNAL(timeout()), this, SLOT(procAddTimeOut()));
    QTimer::singleShot(0, this, SLOT(AutoSearchFile()));
#ifndef NOAH_HOST_PORT
    moreViewer->installEventFilter(this);
#endif
    viewer->installEventFilter(this);
    icons->installEventFilter(this);
    installEventFilter(this);
    mp3Ready = InitMp3();
    memset(buffer, 0, sizeof(buffer));
    desktopMode = 0;
    viewing = false;
    setFocusProxy(icons);
    SetCustomButtons(5);
    showMaximized();
}

// The reduced copy in /tmp, if there is one
QString PhotoWidget::analyzeImage(QString &path)
{
#ifdef NOAH_HOST_PORT           // no copies: another folder's picture could have the same name
    return path;
#endif
    int slash = path.findRev("/");
    QString name = path.right(path.length() - slash - 1);
    QString tmp("/tmp/");
    tmp += name;
    QImage image(tmp);
    if (image.isNull())
        return path;
    return tmp;
}

#ifdef NOAH_HOST_PORT
int PhotoWidget::columns() const
{
    return QMAX((width() - 16) / 101, 1);
}

int PhotoWidget::perPage() const
{
    return columns() * QMAX((height() - 20) / 97, 1);
}

// The scroll bar for the pages, and the page's first picture
void PhotoWidget::setPages()
{
    const int per = perPage(), pages = (pictureCount + per - 1) / per;
    const bool was = busy;
    busy = true;                        // procScrollBar()
    first = QMAX(QMIN(first / per, pages - 1), 0) * per;
    bar->setMaxValue(QMAX(pages - 1, 0));
    bar->setValue(first / per);
    busy = was;
    if (pages > 1)
        bar->show();
    else
        bar->hide();
    shownPerPage = per;
}

void PhotoWidget::resizeEvent(QResizeEvent *e)
{
    NMQDialog::resizeEvent(e);
    if (!icons)
        return;
    dirText->setGeometry(0, 0, width(), 20);
    icons->setGeometry(0, 20, width(), height() - 20);
    bar->setGeometry(width() - 16, 20, 16, height() - 20);
    if (!busy && pictureCount && perPage() != shownPerPage) {
        QIconViewItem *item = icons->currentItem();
        const int current = item ? item->key().toInt() : first;
        first = current;                // stays on the page
        setPages();
        AddPageIcon();
        for (item = icons->firstItem(); item; item = item->nextItem())
            if (item->key().toInt() == current)
                icons->setCurrentItem(item);
    }
}

// In its own proportions; a frame for a file that can't be read
QPixmap PhotoWidget::thumbnail(const QString &path)
{
    if (thumbnails.contains(path))
        return thumbnails[path];
    QPixmap pm(94, 74);
    pm.fill(white);
    QPainter p(&pm);
    QImage image(path);
    if (image.isNull()) {
        p.setPen(gray);
        p.drawRect(0, 0, 94, 74);
    } else {
        const double f = QMIN(1.0, QMIN(94.0 / image.width(), 74.0 / image.height()));
        const int w = QMAX((int)(f * image.width() + 0.5), 1), h = QMAX((int)(f * image.height() + 0.5), 1);
        QPixmap small;
        small.convertFromImage(image.convertDepth(32).smoothScale(w, h));
        p.drawPixmap((94 - w) / 2, (74 - h) / 2, small);
    }
    p.end();
    if (thumbnails.count() > 1000)
        thumbnails.clear();
    thumbnails[path] = pm;
    return pm;
}
#endif

// Shows the page that begins with the picture `first`.
void PhotoWidget::AddPageIcon()
{
    if (pictures->count() == 0)
        return;
    busy = true;
    icons->clear();
    int number = first;
    QString unused;
    int n = 0;
#ifdef NOAH_HOST_PORT
    QTextCodec *gbk = QTextCodec::codecForName("gbk");
    for (; n < perPage() && number < pictureCount; n++, number++) {
        const QString path = pictures->find(number).data();
        QString name = path.mid(path.findRev("/") + 1), t = name;
        const bool cut = gbk->fromUnicode(name).length() > 14;
        while (gbk->fromUnicode(t).length() > (cut ? 10u : 13u))        // no half characters
            t.truncate(t.length() - 1);
        NMQIconViewItem *item = new NMQIconViewItem(icons, cut ? t + "..." : t, thumbnail(path));
        item->setKey(QString::number(number));
    }
#else
    while (n < 6) {
        QString path = pictures->find(number).data();
        path = analyzeImage(path);
        if (path == QString::null)
#ifdef __mips__
            continue;                   // Vendor bug: the same entry again, for ever
#else
            break;
#endif
        int slash = path.findRev("/");
        QString name = path.right(path.length() - slash - 1);
        char text[256] = {0};
        memset(text, 0, 256);
        strcpy(text, QTextCodec::codecForName("gbk")->fromUnicode(name));
        char base[256] = {0};
        memset(base, 0, 256);
        int len = strlen(text) - 4;
        if (len > 10) {
            memcpy(base, text, 10);
            strcat(base, "...");
        } else
            strcpy(base, text);
        char title[16] = {0};
        memmove(title, base, 13);
        QString t = QTextCodec::codecForName("gbk")->toUnicode(title);
        QImage image(path);
        if (!image.isNull()) {
            QPixmap pm(94, 74);
            pm.setOptimization(QPixmap::BestOptim);
            pm.convertFromImage(image.smoothScale(94, 74));
            NMQIconViewItem *item = new NMQIconViewItem(icons, t, pm);
            item->setKey(QString("%1").arg(number));
        }
        n++;
        number++;
        if (number == pictureCount)
            break;
    }
#endif
    if (icons->count()) {
        icons->setCurrentItem(icons->firstItem());
        icons->ensureItemVisible(icons->firstItem());
    }
    busy = false;
}

#ifdef NOAH_HOST_PORT
// The slide show goes on: the next song after the end of one
void PhotoWidget::procTimeOut()
{
    if (bgMusic != 1 && IsMp3OnIdle())
        PlayMusicFile();
}
#else
void PhotoWidget::EffectPlaySlider()
{
    if (icons->currentItem()) {
        grabMouse();
        init_myfb(1);
        imageKey = icons->currentItem()->key();
        filename = pictures->find(imageKey.toInt()).data();
        filename = analyzeImage(filename);
        lastPicture = imageKey.toInt();
        QImage src(filename);
        QImage image;
        image = src.smoothScale(320, 240);
        image = image.convertDepth(32);
        unsigned char *bits = image.bits();
        memmove(buffer, bits, image.numBytes());
        show_aaa(buffer);
        playTimer->start(timeSec * 1000, false);
        playing = true;
        while (playing)
            qApp->processEvents();
    }
}

void PhotoWidget::procTimeOut()
{
    if (IsMp3OnIdle())
        PlayMusicFile();
    if (gradation == 2) {
        time_t t;
        time(&t);
        srand(t);
        int count = NM_Map::count();
#ifndef __mips__                        // Vendor bug: a division by 0 without pictures
        if (!count)
            return;
#endif
        int number = rand() % count;
        if (number == lastPicture)
            lastPicture = number = (number + 1) % count;
        else
            lastPicture = number;
        imageKey = QString("%1").arg(number);
        filename = pictures->find(imageKey.toInt()).data();
    } else
        filename = NM_Map::nextImage(&imageKey);
    QImage src(analyzeImage(filename));
#ifndef __mips__                        // Vendor bug: read as 32 bits a pixel in any case
    src = src.convertDepth(32);
#endif
    QImage image;
    if (src.width() >= src.height())
        image = src.smoothScale(320, 240);
    else {
        QImage dest;
        dest.create(src.height(), src.width(), src.depth());
        for (int y = 0; y < src.height(); y++) {
            unsigned int *s = (unsigned int *)src.scanLine(y);
            for (int x = 0; x < src.width(); x++) {
                unsigned int *d = (unsigned int *)dest.scanLine(src.width() - x - 1);
                d[y] = s[x];
            }
        }
        image = dest.smoothScale(320, 240);
    }
    image = image.convertDepth(32);
    unsigned char *bits = image.bits();
    memmove(buffer, bits, image.numBytes());
    show_aaa(buffer);
}

#endif

void PhotoWidget::refreshDirText()
{
    QIconViewItem *item = icons->currentItem();
    if (item) {
        int number = item->key().toInt();
        QString path = pictures->find(number).data();
        path = QTextCodec::codecForName("gbk")->fromUnicode(path);
        int slash = path.findRev("/");
        path = path.remove(slash, path.length() - path.findRev("/"));
        dirText->dispText(path);
    }
}

// not called, the name is ours
void PhotoWidget::addIcon(const QString &name, const char *file)
{
    QString path(file);
    path = QTextCodec::codecForName("gbk")->toUnicode(path.latin1());
    char text[256] = {0};
    memset(text, 0, 256);
    strcpy(text, QTextCodec::codecForName("gbk")->fromUnicode(name));
    char title[50] = {0};
    memmove(title, text, 10);
    QString t = QTextCodec::codecForName("gbk")->toUnicode(title);
    QImage image(path);
    if (!image.isNull()) {
        QPixmap pm(94, 74);
        pm.setOptimization(QPixmap::BestOptim);
        pm.convertFromImage(image.smoothScale(94, 74));
        NMQIconViewItem *item = new NMQIconViewItem(icons, t, pm);
        icons->ensureItemVisible(item);
        item->setKey(QString("%1").arg(pictureCount));
    }
}

void PhotoWidget::PictureView(QIconViewItem *item)
{
    if (!item)
        return;
    if (viewing || viewer->isVisible())
        return;
    viewing = true;
    QString key = item->key();
    int number = key.toInt();
    QString path = pictures->find(number).data();
#ifdef NOAH_HOST_PORT
    viewer->setOpenFilePath(path, key);
    if (viewer->hasPicture()) {
        if (width() > 320 || height() > 214) {
            viewer->resize(size());
            viewer->show();
        } else
            viewer->showMaximized();
    }
    viewing = false;
    return;
#endif
    path = analyzeImage(path);
    QPixmap pm(path);
    if (!key.isNull() && !pm.isNull()) {
        viewer->setOpenFilePath(path, key);
        viewer->showMaximized();
    }
    viewing = false;
}

void PhotoWidget::endOpenFile()
{
    if (browser->result() == 1) {
        if (!browser->isMultiSelection())
            return;
        NMFileItem *item = browser->firstChild();
        if (!item)
            return;
        QString name = item->getFilePath();
        newFiles.clear();
        while (item) {
            QString path;
            QTextCodec *codec = QTextCodec::codecForName("gbk");
            if (item->isSelected()) {
                path = item->getFilePath();
                char dir[256] = {0};
                memset(dir, 0, 256);
                strcpy(dir, QTextCodec::codecForName("gbk")->fromUnicode(path));
                if (QFileInfo(path).isFile()) {
                    if (!NM_Map::findImage(path))
                        newFiles.append(path);
                } else if (strcmp("/..", codec->fromUnicode(path).right(3))) {
#ifdef NOAH_HOST_PORT
                    const QStringList found = noahFindMedia(dir, PICTURES);
                    for (uint i = 0; i < found.count(); i++) {
                        QString file = codec->toUnicode(found[i].latin1());
                        if (!NM_Map::findImage(file))
                            newFiles.append(file);
                    }
#else
                    char command[1024];
                    memset(command, 0, 1024);
                    char tmp[] = "/Settings/searchTmpFile";
                    char dir[256] = {0};
                    memset(dir, 0, 256);
                    strcpy(dir, QTextCodec::codecForName("gbk")->fromUnicode(path));
                    sprintf(command, "find %s -name '*.[Bb][Mm][Pp]' -type f > %s", dir, tmp);
                    system(command);
                    sprintf(command, "find %s -name '*.[Jj][Pp][Gg]' -type f >> %s", dir, tmp);
                    system(command);
                    sprintf(command, "find %s -name '*.[Pp][Nn][Gg]' -type f >> %s", dir, tmp);
                    system(command);
                    sprintf(command, "find %s -name '*.[Gg][Ii][Ff]' -type f >> %s", dir, tmp);
                    system(command);
                    QFile f(tmp);
                    QStringList files;
                    files.clear();
                    if (f.open(IO_ReadOnly)) {
                        QTextCodec::codecForName("gbk");
                        QString found;
                        char line[256];
                        while (f.readLine(line, 255) != -1) {
                            found = QTextCodec::codecForName("gbk")->toUnicode(line);
                            found.replace(QRegExp("[\r\n]"), "");
                            files.append(found);
                        }
                        f.close();
                    }
                    QString found;
                    for (QStringList::Iterator it = files.begin(); it != files.end(); ++it) {
                        found = *it;
                        if (!NM_Map::findImage(found))
                            newFiles.append(found);
                    }
#endif
                }
            }
            item = (NMFileItem *)item->nextSibling();
        }
        QString path;
        for (int i = 0; i < pictureCount; i++) {
            QMap<int, QString>::Iterator it = pictures->find(i);
            if (it != pictures->end()) {
                path = *it;
                newFiles.append(path);
            }
        }
        waiting->show();
        addTimer->start(200, true);
    }
}

void PhotoWidget::MorePictureView()
{
    if (!icons->currentItem())
        return;
    Config config("photo");
    config.setGroup("config");
    gradation = config.readNumEntry("Gradation", 2);
    effect = config.readNumEntry("Effect", 2);
    timeSec = config.readNumEntry("Time", 2);
    bgMusic = config.readNumEntry("BGMusic", 2);
    musicFile = config.readEntry("MusicFileName");
#ifdef NOAH_HOST_PORT
    const QString key = icons->currentItem()->key();
    screen->play(this, key, pictures->find(key.toInt()).data(), gradation == 2, effect != 1, timeSec);
    PlayMusicFile();
#else
    playing = true;
    if (effect == 1) {
        QPixmap pm;
        int number = icons->currentItem()->key().toInt();
        QString key = icons->currentItem()->key();
        QImage src(analyzeImage(pictures->find(number).data()));
#ifndef __mips__                        // Vendor bug: read as 32 bits a pixel in any case
        src = src.convertDepth(32);
#endif
        if (src.width() >= src.height())
            pm.convertFromImage(src.smoothScale(320, 240));
        else {
            QImage dest;
            dest.create(src.height(), src.width(), src.depth());
            for (int y = 0; y < src.height(); y++) {
                unsigned int *s = (unsigned int *)src.scanLine(y);
                for (int x = 0; x < src.width(); x++) {
                    unsigned int *d = (unsigned int *)dest.scanLine(src.width() - x - 1);
                    d[y] = s[x];
                }
            }
            pm.convertFromImage(dest.smoothScale(320, 240));
        }
        moreViewer->readConfigFile();
        moreViewer->setFilePath(key);
        moreViewer->setPixmap(pm);
        moreViewer->showFullScreen();
        moreViewer->setFocus();
    } else {
        SetTitleVisible(false);
        PlayMusicFile();
        EffectPlaySlider();
        SetTitleVisible(true);
        showMaximized();
    }
#endif
}

void PhotoWidget::PlayMusicFile()
{
    if (bgMusic == 1 || !mp3Ready)
        return;
    char name[256] = {0};
    memset(name, 0, 256);
    if (bgMusic == 2) {
#ifdef NOAH_HOST_PORT
        const QStringList files = noahFindMedia("/mnt/UsrDisk/娱乐/诺亚音乐/", "mp3");
        if (files.count())
            strcpy(name, files[rand() % files.count()].latin1());
#else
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
#endif
    } else
        strcpy(name, QTextCodec::codecForName("gbk")->fromUnicode(musicFile));
    printf("=======%s========\n", name);
#ifdef NOAH_HOST_PORT
    if (name[0])
        playmp3(NOAH_PATH_C(name));
#else
    playmp3(name);
#endif
}

void PhotoWidget::AutoSearchFile()
{
    waiting = new PHOTOWaiting(this, "photoWaitingwin");
    waiting->show();
    icons->clear();
    pictures->clear();
    busy = true;
    pictureCount = 0;
    first = 0;
    SearchingLesson();
#ifdef NOAH_HOST_PORT
    setPages();
#else
    int pages = pictureCount % 6 ? pictureCount / 6 + 1 : pictureCount / 6;
    bar->setMinValue(0);
    bar->setPageStep(1);
    bar->setMaxValue(pages - 1);
    if (bar->maxValue() > 0)
        bar->show();
    else
        bar->hide();
    bar->setValue(0);
#endif
    AddPageIcon();
    SetCustomButtons(5);
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), false));
    busy = false;
    waiting->hide();
}

PhotoWidget::~PhotoWidget()
{
    ClearTmpImage();
    if (icons)
        delete icons;
    icons = 0;
    delete pictures;
    pictures = 0;
    if (browser) {
        delete browser;
        browser = 0;
    }
    if (setDialog) {
        delete setDialog;
        setDialog = 0;
    }
    DestroyMp3();
    if (viewer)
        delete viewer;
    viewer = 0;
#ifdef NOAH_HOST_PORT
    delete screen;
#else
    if (moreViewer)
        delete moreViewer;
    moreViewer = 0;
#endif
}

void PhotoWidget::SearchingLesson()
{
    qApp->processEvents();
#ifdef NOAH_HOST_PORT
    QStringList found = noahFindMedia("/mnt/UsrDisk/娱乐/我的相册/", PICTURES);
    found += noahFindMedia("/mnt/mmc/娱乐/我的相册/", PICTURES);
    QStringList files;
    for (uint i = 0; i < found.count(); i++)
        files.append(QTextCodec::codecForName("gbk")->toUnicode(found[i].latin1()));
    files.sort();
    for (QStringList::Iterator it = files.begin(); it != files.end() && busy; ++it) {
        if (!QImage::imageFormat(*it))
            continue;
        pictures->insert(pictureCount++, *it);
        if (pictureCount % 20 == 0) {
            waiting->setText((*it).mid((*it).findRev("/") + 1));
            qApp->processEvents();
        }
    }
#else
    if (busy) {
        char command[256];
        memset(command, 0, 256);
        char tmp[] = "/Settings/searchTmpFile";
        sprintf(command, "find %s -name '*.[Bb][Mm][Pp]' -type f > %s", "/mnt/UsrDisk/娱乐/我的相册/", tmp);
        system(command);
        sprintf(command, "find %s -name '*.[Jj][Pp][Gg]' -type f >> %s", "/mnt/UsrDisk/娱乐/我的相册/", tmp);
        system(command);
        sprintf(command, "find %s -name '*.[Jj][Pp][Ee][Gg]' -type f >> %s", "/mnt/UsrDisk/娱乐/我的相册/", tmp);
        system(command);
        sprintf(command, "find %s -name '*.[Pp][Nn][Gg]' -type f >> %s", "/mnt/UsrDisk/娱乐/我的相册/", tmp);
        system(command);
        sprintf(command, "find %s -name '*.[Gg][Ii][Ff]' -type f >> %s", "/mnt/UsrDisk/娱乐/我的相册/", tmp);
        system(command);
        sprintf(command, "find %s -name '*.[Bb][Mm][Pp]' -type f >> %s", "/mnt/mmc/娱乐/我的相册/", tmp);
        system(command);
        sprintf(command, "find %s -name '*.[Jj][Pp][Gg]' -type f >> %s", "/mnt/mmc/娱乐/我的相册/", tmp);
        system(command);
        sprintf(command, "find %s -name '*.[Jj][Pp][Ee][Gg]' -type f >> %s", "/mnt/mmc/娱乐/我的相册/", tmp);
        system(command);
        sprintf(command, "find %s -name '*.[Pp][Nn][Gg]' -type f >> %s", "/mnt/mmc/娱乐/我的相册/", tmp);
        system(command);
        sprintf(command, "find %s -name '*.[Gg][Ii][Ff]' -type f >> %s", "/mnt/mmc/娱乐/我的相册/", tmp);
        system(command);
        QFile f(tmp);
        QStringList files;
        files.clear();
        if (f.open(IO_ReadOnly)) {
            QTextCodec::codecForName("gbk");
            QString path;
            char line[256];
            while (f.readLine(line, 255) != -1) {
                if (!busy)
                    return;
                qApp->processEvents();
                path = QTextCodec::codecForName("gbk")->toUnicode(line);
                path.replace(QRegExp("[\r\n]"), "");
                files.append(path);
            }
            f.close();
        }
        if (files.count() != 0) {
            QString path;
            QString name;
            for (QStringList::Iterator it = files.begin(); it != files.end(); ++it) {
                qApp->processEvents();
                if (!busy)
                    return;
                path = *it;
                waiting->setText(path.right(path.length() - path.findRev("/") - 1));
                QImage image(path);
                if (image.isNull())
                    continue;
                if (image.width() > 320 || image.height() > 240) {
                    double ws = 320.0 / image.width();
                    double hs = 240.0 / image.height();
                    double factor = ws < hs ? ws : hs;
                    image = image.smoothScale((int)(factor * image.width()), (int)(factor * image.height()));
                    int slash = path.findRev("/");
                    QString name = path.right(path.length() - slash - 1);
                    QString tmpName("/tmp/");
                    tmpName += name;
                    if (!image.save(tmpName, QImage::imageFormat(path)))
                        continue;
                    tmpCount++;
                }
                pictures->insert(pictureCount, path);
                pictureCount++;
            }
        }
    }
#endif
}

void PhotoWidget::removeTmpImages()
{
#ifndef NOAH_HOST_PORT           // nobody calls it; not only its own files
    char command[256];
    memset(command, 0, 256);
    strcpy(command, "rm /tmp/*.bmp -rf");
    system(command);
    strcpy(command, "rm /tmp/*.jpg -rf");
    system(command);
    strcpy(command, "rm /tmp/*.png -rf");
    system(command);
    strcpy(command, "rm /tmp/*.gif -rf");
    system(command);
#endif
}

// Removes the reduced copies.
void PhotoWidget::ClearTmpImage()
{
#ifndef NOAH_HOST_PORT           // there are none; the picture itself may be below /tmp
    QMap<int, QString>::Iterator it = pictures->begin();
    while (it != pictures->end()) {
        QString path = analyzeImage(it.data());
        if (QString::null != path && path.find(QString("/tmp/")) == 0)
            QFile::remove(path);
        ++it;
    }
#endif
}

QString PhotoWidget::GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const
{
    QString src;
    bool down = (state & 1) && (state & 2);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        src += BUTTON_IMAGE(BtnSetting);
        return src;
    case WindowDecorationInterface::ExtraB:
        src += BUTTON_IMAGE(BtnClear);
        return src;
    case WindowDecorationInterface::ExtraC:
        src += BUTTON_IMAGE(BtnDelete);
        return src;
    case WindowDecorationInterface::ExtraD:
        src += BUTTON_IMAGE(BtnSlide);
        return src;
    case WindowDecorationInterface::ExtraE:
        src += BUTTON_IMAGE(BtnAdd);
        return src;
    default:
        return QString::null;
    }
}

void PhotoWidget::NewFileAdd()
{
    busy = true;
    pictureCount = 0;
    pictures->clear();
    for (QStringList::Iterator it = newFiles.begin(); it != newFiles.end(); ++it) {
        qApp->processEvents();
        if (!busy)
            return;
        QString path = *it;
#ifdef NOAH_HOST_PORT
        if (QImage::imageFormat(path))
            pictures->insert(pictureCount++, path);
        continue;
#endif
        {
            int slash = path.findRev("/");
            QString name = path.right(path.length() - slash - 1);
            QString tmp("/tmp/");
            tmp += name;
            QImage image(tmp);
            if (!image.isNull()) {
                waiting->setText(tmp.right(tmp.length() - tmp.findRev("/") - 1));
                pictures->insert(pictureCount, path);
                pictureCount++;
                continue;
            }
        }
        waiting->setText(path.right(path.length() - path.findRev("/") - 1));
        QImage image(path);
        if (image.isNull())
            continue;
        if (image.width() > 320 || image.height() > 240) {
            double factor;
            if (image.width() >= image.height()) {
                double ws = 320.0 / image.width();
                double hs = 240.0 / image.height();
                factor = ws < hs ? ws : hs;
            } else {
                double ws = 240.0 / image.width();
                double hs = 320.0 / image.height();
                factor = ws < hs ? ws : hs;
            }
            image = image.smoothScale((int)(factor * image.width()), (int)(factor * image.height()));
            int slash = path.findRev("/");
            QString name = path.right(path.length() - slash - 1);
            QString tmp("/tmp/");
            tmp += name;
            if (!image.save(tmp, QImage::imageFormat(path)))
                continue;
            tmpCount++;
        }
        pictures->insert(pictureCount, path);
        pictureCount++;
    }
#ifdef NOAH_HOST_PORT
    waiting->hide();
    first = 0;
    setPages();
#else
    int pages;
    if (pictureCount % 6)
        pages = pictureCount / 6 + 1;
    else
        pages = pictureCount / 6;
    waiting->hide();
    bar->setMaxValue(pages - 1);
    bar->setValue(0);
    if (bar->maxValue() > 0)
        bar->show();
    else
        bar->hide();
    first = 0;
#endif
    AddPageIcon();
    busy = false;
}

void PhotoWidget::DeleteFile()
{
    QIconViewItem *item = icons->currentItem();
    if (!item)
        return;
    int result = NMMessageDialog::confirm(this, QObject::tr("delete the picture?"), QObject::tr("ok"),
                                          QObject::tr("cancel"), 0, 0, -1, 220, 124);
    if (result) {
        if (pictures->count() == 1) {
            ClearTmpImage();
            icons->clear();
            pictures->clear();
            icons->updateContents();
            pictureCount = 0;
            bar->setMaxValue(0);
            bar->hide();
            return;
        }
        int number = item->key().toInt();
        QString path = pictures->find(number).data();
        path = analyzeImage(path);
#ifndef NOAH_HOST_PORT           // the picture itself here
        if (QString::null != path) {
            if (path.find(QString("/tmp/")) == 0)
                QFile::remove(path);
        }
#endif
        pictures->remove(number);
        int count = pictures->count();
        int page = (count - 1) / PER_PAGE;
        if (page < bar->value()) {
            disconnect(bar, SIGNAL(valueChanged (int )), 0, 0);
            bar->setValue(page);
            connect(bar, SIGNAL(valueChanged (int )), this, SLOT(procScrollBar(int)));
        }
        if (page < bar->maxValue()) {
            if (first > page * PER_PAGE)
                first = page * PER_PAGE;
            bar->setMaxValue(page);
        }
        if (bar->maxValue() > 0)
            bar->show();
        else
            bar->hide();
        QStringList files;
        files.clear();
        QString name;
        for (int i = 0; i < pictureCount; i++) {
            QMap<int, QString>::Iterator it = pictures->find(i);
            if (it != pictures->end()) {
                name = *it;
                files.append(name);
            }
        }
        pictureCount = 0;
        pictures->clear();
        QStringList::Iterator it;
        for (it = files.begin(); it != files.end(); ++it) {
            QString file = *it;
            pictures->insert(pictureCount, file);
            pictureCount++;
        }
        AddPageIcon();
    }
}

// Removes the pictures below a directory; not used either.
void PhotoWidget::DeleteAllLesson(const char *path)
{
    if (!path)
        return;
    char name[256];
    memset(name, 0, 256);
    strcpy(name, path);
    strcat(name, "/");
    DIR *dir = opendir(name);
    if (!dir)
        return;
    struct dirent *entry;
    while ((entry = readdir(dir)) != 0) {
        strcpy(name, path);
        strcat(name, "/");
        strcat(name, entry->d_name);
        struct stat st;
        if (stat(name, &st) == -1)
            continue;
        if (S_ISDIR(st.st_mode)) {
            if (strcmp(entry->d_name, ".") && strcmp(entry->d_name, ".."))
                DeleteAllLesson(name);
        } else {
            char ext[5] = {0};
            int len = strlen(name);
            if (len < 5)
                continue;
            memcpy(ext, name + len - 4, 4);
            for (int i = 0; i < 4; i++)
                if (ext[i] >= 'A' && ext[i] <= 'Z')
                    ext[i] += 'a' - 'A';
            if (!memcmp(ext, ".png", 4) || !memcmp(ext, ".bmp", 4) || !memcmp(ext, ".gif", 4)
                || !memcmp(ext, ".jpg", 4))
                remove(name);
        }
    }
    closedir(dir);
}

void PhotoWidget::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        setViewMode();
        break;
    case WindowDecorationInterface::ExtraB:
        if (busy)
            return;
        QTimer::singleShot(0, this, SLOT(deleteAllFile()));
        break;
    case WindowDecorationInterface::ExtraC:
        if (busy)
            return;
        DeleteFile();
        break;
    case WindowDecorationInterface::ExtraD:
        if (busy)
            return;
        if (!icons->count())
            return;
        MorePictureView();
        break;
    case WindowDecorationInterface::ExtraE:
        if (busy)
            return;
        modifyInArtist();
        break;
    }
}

QString PhotoWidget::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = QObject::tr("slide setting");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = QObject::tr("clear all");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = QObject::tr("image delete");
        break;
    case WindowDecorationInterface::ExtraD:
        tip = QObject::tr("slide viewer");
        break;
    case WindowDecorationInterface::ExtraE:
        tip = QObject::tr("modify");
        break;
    }
    return tip;
}

void PhotoWidget::procScrollBar(int value)
{
    if (busy)
        return;
    if (!bar->maxValue())
        return;
    first = value * PER_PAGE;
    AddPageIcon();
}

void PhotoWidget::closeEvent(QCloseEvent *e)
{
    if (busy)
        busy = false;
    if (playing)
        StopPlaySliter(true);
    e->accept();
}

void PhotoWidget::deleteAllFile()
{
    if (icons->currentItem()
        && NMMessageDialog::confirm(this, QObject::tr("delete all picture?"), QObject::tr("ok"),
                                    QObject::tr("cancel"), 0, 0, -1, 220, 124) == 1) {
        ClearTmpImage();
        icons->clear();
        pictures->clear();
        icons->updateContents();
        pictureCount = 0;
        bar->setMaxValue(0);
        busy = false;
        bar->hide();
    } else
        qDebug("====file no exist=====\n");
}

bool PhotoWidget::eventFilter(QObject *o, QEvent *e)
{
    if (o == this && e->type() == QEvent::WindowDeactivate && effect != 1 && playing)
        StopPlaySliter(false);
    if (e->type() == QEvent::KeyPress) {
        QKeyEvent *k = (QKeyEvent *)e;
        if (o == viewer && (k->key() == Key_F12 || k->key() == Key_Menu))
            viewer->close();
#ifndef NOAH_HOST_PORT
        if (o == moreViewer && (k->key() == Key_F12 || k->key() == Key_Menu)) {
            moreViewer->StopPlay();
            moreViewer->close();
            playing = false;
        }
#endif
        if (o == icons && e->type() == QEvent::KeyPress) {
            if (k->key() == Key_Up) {
                if (playing)
                    return true;
                int value = bar->value();
                if (value > 0 && icons->currentItem()->index() < COLUMNS) {
                    bar->setValue(value - 1);
                    return true;
                }
            } else if (k->key() == Key_Down) {
                if (playing)
                    return true;
                int value = bar->value();
                if (value < bar->maxValue() && icons->currentItem()->index() >= PER_PAGE - COLUMNS) {
                    bar->setValue(value + 1);
                    return true;
                }
            } else if (k->key() == Key_Left) {
                if (playing)
                    return true;
                int value = bar->value();
                if (value > 0 && icons->currentItem()->index() == 0) {
                    bar->setValue(value - 1);
                    return true;
                }
            } else if (k->key() == Key_Right) {
                if (playing)
                    return true;
                int value = bar->value();
                if (value < bar->maxValue() && icons->currentItem()->index() == PER_PAGE - 1) {
                    bar->setValue(value + 1);
                    return true;
                }
            } else if (k->key() == Key_Next) {
                if (playing)
                    return true;
                int value = bar->value();
                if (value != bar->maxValue())
                    bar->setValue(value + 1);
                return true;
            } else if (k->key() == Key_Prior) {
                if (playing)
                    return true;
                int value = bar->value();
                if (value != 0)
                    bar->setValue(value - 1);
                return true;
            } else if (k->key() == Key_Menu) {
                if (playing)
                    StopPlaySliter(true);
                else
                    showMinimized();
                return true;
            } else if (k->key() == Key_Escape) {
                if (busy) {
                    busy = false;
                    close();
                } else if (playing)
                    StopPlaySliter(true);
                else
                    close();
                return true;
            } else if (playing)
                return true;
        }
    }
    return QObject::eventFilter(o, e);
}

void PhotoWidget::OpenImageFile(QString path)
{
    if (browser) {
        delete browser;
        browser = 0;
    }
    browser = new NMFileBrowser(0, 0, false, 0);
    connect(browser, SIGNAL(lostFocus()), this, SLOT(endOpenFile()));
    QString dir = QTextCodec::codecForName("gbk")->toUnicode(path.latin1());
    browser->setDir(dir);
    browser->setNameFilter("*.png;*.bmp;*.jpg;*.jpeg;*.gif");
    browser->setMultiSelection(true);
    browser->showMaximized();
}

void PhotoWidget::procAddTimeOut()
{
    NewFileAdd();
}

void PhotoWidget::modifyInArtist()
{
    QIconViewItem *item = icons->currentItem();
    if (item) {
        int number = item->key().toInt();
        QString path = pictures->find(number).data();
        if (QString::null != path) {
#ifdef NOAH_HOST_PORT           // also without the desktop
            if (noahCanExecute("artist"))
                noahLaunch("artist", path);
            return;
#endif
            AppLnk lnk(QPEApplication::qpeDir() + "apps/5Amusement/" + "03artist.desktop");
            if (lnk.isValid()) {
                Global::terminate(&lnk);
                QString text = QString("%1######%2").arg(lnk.exec())
                                   .arg(QString::fromLocal8Bit(path.local8Bit()));
                Global::xxExecute(text);
            }
        } else
            NMMessageDialog::warning(this, tr("No such file!"), QString::null, QString::null, QString::null);
    } else
        NMMessageDialog::warning(this, tr("Please choose a file!"), QString::null, QString::null,
                                 QString::null);
}

// not called, the names are ours
void PhotoWidget::selectItem(int index)
{
    QIconViewItem *item = icons->firstItem();
    for (int i = 0; !item; i++) {       // Vendor bug: the test is the wrong way round
        if (i == index) {
            item->setSelected(true);
            return;
        }
        item = item->nextItem();
    }
}

QImage PhotoWidget::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    return QImage(PHOTO_PICS + GetButtonImageSrc(b, state).ascii());
}
