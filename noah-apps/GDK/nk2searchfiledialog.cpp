// NK2SearchFileDialog (see nk2searchfiledialog.h): GDK's version, close to that of nk2public/early.
//
// The search runs on a pthread. Its state, and the path shown in the dialog, are file
// statics guarded by mutexes (so only one search can run at a time).

#include "nk2searchfiledialog.h"
#include <qlistbox.h>           // not needed; with it the compiler makes the same code as the vendor's
#include <qlabel.h>
#include <qlayout.h>
#include <qpalette.h>
#include <pthread.h>
#include "nk2common.h"
#include <qdir.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qpeapplication.h>
#include <qfile.h>
#include <stdio.h>
#include <qcombobox.h>          // not needed; with it the compiler makes the same code as the vendor's
#include <stdlib.h>
#include <unistd.h>
#include <dirent.h>

static const char s_usrDisk[] = "/mnt/UsrDisk";
static const char s_mmc[] = "/mnt/mmc";

#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#ifdef NOAH_HOST_ROOTFS
#include <qpe/noahfileops.h>
#endif

// The dialog's geometry.
static QRect sfdRect( 57, 67, 205, 79 );

// The search thread's state. The names of 1 and 2 are from the vendor's messages.
enum { T_IDLE = 0, T_RUNNING = 1, T_FINISHED = 2, T_STOP = 3 };

static pthread_mutex_t s_exitMutex = PTHREAD_MUTEX_INITIALIZER;
static int s_exitState;
// Vendor: m_info is shared with the thread without a lock.

static void setExitState(int state)
{
    if (pthread_mutex_lock(&s_exitMutex) == 0) {
        s_exitState = state;
        pthread_mutex_unlock(&s_exitMutex);
    }
}

static int getExitState()
{
    int state = T_RUNNING;
    if (pthread_mutex_lock(&s_exitMutex) == 0) {
        state = s_exitState;
        pthread_mutex_unlock(&s_exitMutex);
    }
    return state;
}

void NK2SearchFileDialog::updateInfo()
{
    if (m_info != m_shownInfo) {
        m_shownInfo = m_info;
        m_infoLabel->setText(m_info);
        m_infoLabel->update();
    }
}

void NK2SearchFileDialog::initUI()
{
    setCaption(tr("Search"));
#ifdef NOAH_HOST_RESIZE
    setGeometry(noahPopupRect(parentWidget(), sfdRect));
#else
    setGeometry(sfdRect);
#endif
    QPixmap bg = nk2Pixmap("bg_popup_large");
    setBackgroundPixmap(bg);

    m_titleLabel = new QLabel(tr("搜索..."), this);
    m_titleLabel->setBackgroundOrigin(ParentOrigin);
    m_titleLabel->setBackgroundPixmap(bg);
    m_titleLabel->setFixedWidth(185);
    m_infoLabel = new QLabel(this);
    m_infoLabel->setBackgroundOrigin(ParentOrigin);
    m_infoLabel->setBackgroundPixmap(bg);
    m_infoLabel->setFixedWidth(185);

    m_layout = new QVBoxLayout(this, 10, 8);
    m_layout->addWidget(m_titleLabel);
    m_layout->addWidget(m_infoLabel);
#ifndef __mips__                        // as HandBookcase's: the text is on dark blue
    QPalette pal(palette());
    pal.setColor(QColorGroup::Foreground, white);
    m_titleLabel->setPalette(pal);
    m_infoLabel->setPalette(pal);
#endif
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
}

static void *searchThread(void *arg)
{
    setExitState(T_RUNNING);
    if (arg)
        ((NK2SearchFileDialog *)arg)->run();
    setExitState(T_FINISHED);
    pthread_exit(0);
}

void NK2SearchFileDialog::run()
{
    while (getExitState() == T_RUNNING && m_paths.count() != 0) {
        searchDir(m_paths.first());
        m_paths.remove(m_paths.first());
    }
}

// The path for display: the storage roots by their (Chinese) names, long paths
// shortened to their first and last 10 characters.
QString NK2SearchFileDialog::getShortPathInfo(const QString &path)
{
    QString info(path);
    if (info.startsWith(QString(s_usrDisk)))
        info.replace(0, 12, QTextCodec::codecForName("GBK")->toUnicode("本地磁盘:"));
    else if (info.startsWith(QString(s_mmc)))
        info.replace(0, 8, QTextCodec::codecForName("GBK")->toUnicode("存储卡:"));
    if (info.length() > 20)
        info = info.left(10) + "..." + info.right(10);
    return info;
}

// Lists the *.ssl files under dir (with the system's find) into m_result.
void NK2SearchFileDialog::searchDir(const QString &dir)
{
    QDir d(dir, QString::null, QDir::Name | QDir::IgnoreCase,
           QDir::Dirs | QDir::Files | QDir::Drives);
    m_info = getShortPathInfo(d.absPath());

#ifdef NOAH_HOST_ROOTFS
    // find(1) would give the host's paths; and no thread, see start()
    const QStringList packs = noahFind(dir, "*.ssl");
    for (uint i = 0; i < packs.count(); i++)
        emit oneFileHaveFound(packs[i]);
    return;
#endif
    QString cmd = QString("find %1 -name *.ssl -print > /tmp/sslfile.lst").arg(dir);
    system(cmd.latin1());

    QFile file(QString("/tmp/sslfile.lst"));
    QString line;
    if (file.exists() && getExitState() == T_RUNNING) {
        file.open(IO_ReadOnly);
        while (!file.atEnd() && getExitState() == T_RUNNING
               && file.readLine(line, 1024) != -1) {
            line = QTextCodec::codecForLocale()->toUnicode(
                line.replace(QRegExp(QString("\n")), QString::null).latin1());
            m_info = getShortPathInfo(line);
            emit oneFileHaveFound(line);
        }
        file.close();
    }
}

void NK2SearchFileDialog::stop()
{
    printf("void NK2SearchFileDialog::stop(void)\n");
    setExitState(T_STOP);
    close();
}

void NK2SearchFileDialog::closeEvent(QCloseEvent *e)
{
    if (getExitState() == T_RUNNING) {
        setExitState(T_STOP);
        while (getExitState() != T_FINISHED)
            qApp->processEvents();
    }
    QDialog::closeEvent(e);
}

NK2SearchFileDialog::~NK2SearchFileDialog()
{
    if (getExitState() == T_RUNNING) {
        setExitState(T_STOP);
        while (getExitState() != T_FINISHED)
            usleep(100);
    }
    if (m_titleLabel) {
        delete m_titleLabel;
        m_titleLabel = 0;
    }
    if (m_infoLabel) {
        delete m_infoLabel;
        m_infoLabel = 0;
    }
    if (m_layout) {
        delete m_layout;
        m_layout = 0;
    }
}

void NK2SearchFileDialog::timerEvent(QTimerEvent *e)
{
    if (!e)
        return;
    QObject::timerEvent(e);
    if (e->timerId() == m_updateTimer) {
        updateInfo();
        return;
    }
    if (e->timerId() == m_finishTimer) {
        if (getExitState() == T_FINISHED) {
            accept();
        }
    }
}

void NK2SearchFileDialog::start(const QStringList &paths, const QString &ext)
{
    if (getExitState() != T_RUNNING) {
        m_paths = paths;
        m_ext = ext;
#ifdef NOAH_HOST_ROOTFS
        // QString of Qt 2 is not made for threads
        setExitState(T_RUNNING);
        run();
        setExitState(T_FINISHED);
#else
        pthread_t thread = 0;
        pthread_create(&thread, 0, searchThread, this);
#endif
        m_updateTimer = startTimer(60);
        m_finishTimer = startTimer(100);
    }
}

NK2SearchFileDialog::NK2SearchFileDialog(QWidget *parent, const char *name)
    : QDialog(parent, name, TRUE, WStyle_Customize), m_shownInfo("")
{
    m_paths.clear();
    m_updateTimer = 0;
    m_finishTimer = 0;
    setExitState(T_IDLE);
    initUI();
}

void NK2SearchFileDialog::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() == Key_Escape) {
        stop();
        return;
    }
    QDialog::keyPressEvent(e);
}
