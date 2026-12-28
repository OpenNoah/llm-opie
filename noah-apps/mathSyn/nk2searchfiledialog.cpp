// NK2SearchFileDialog: searches directories for files on a worker thread (pthread + "find") and
// shows the path being searched. HandBookcase, read and prg have other revisions of this class.

#include <qpe/noahfileops.h>
#include "nk2searchfiledialog.h"
#include "msglobal.h"
#include <qpeapplication.h>
#include <qdir.h>
#include <qfile.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qregexp.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
#include <iostream>

// The search thread's state.
enum { T_IDLE = 0, T_RUNNING = 1, T_FINISHED = 2, T_STOP = 3 };

static pthread_mutex_t s_exitMutex = PTHREAD_MUTEX_INITIALIZER;
static int s_exitState;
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

NK2SearchFileDialog::NK2SearchFileDialog(QWidget *parent, const char *name)
    : QDialog(parent, name, TRUE, WStyle_Customize), m_shownInfo("")
{
    m_paths.clear();
    m_updateTimer = 0;
    m_finishTimer = 0;
    setExitState(T_IDLE);
    initUI();
}

void NK2SearchFileDialog::initUI()
{
    setCaption(tr("Search"));
    QPixmap bg = getLocalImg("themeTypeBox");
    setGeometry(57, 67, bg.isNull() ? 205 : bg.width(), bg.isNull() ? 79 : bg.height());
    setBackgroundPixmap(bg);
    setBackgroundMode(FixedPixmap);
    m_titleLabel = new QLabel(tr("搜索..."), this);
    m_titleLabel->setBackgroundOrigin(ParentOrigin);
    m_titleLabel->setBackgroundPixmap(bg);
    m_titleLabel->setFixedWidth(185);
    QPalette pal(m_titleLabel->palette());
    pal.setColor(QColorGroup::Foreground, white);
    m_titleLabel->setPalette(pal);
    m_infoLabel = new QLabel(this);
    m_infoLabel->setBackgroundOrigin(ParentOrigin);
    m_infoLabel->setBackgroundPixmap(bg);
    m_infoLabel->setFixedWidth(185);
    m_infoLabel->setPalette(pal);

    m_layout = new QVBoxLayout(this, 10, 8);
    m_layout->addWidget(m_titleLabel);
    m_layout->addWidget(m_infoLabel);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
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

NK2SearchFileDialog::~NK2SearchFileDialog()
{
    if (getExitState() == T_RUNNING) {
        setExitState(T_STOP);
        while (getExitState() != T_FINISHED)
            usleep(100);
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

// Reports the files under dir that match m_ext, with the system's find.
void NK2SearchFileDialog::searchDir(const QString &dir)
{
    QDir d(dir, QString::null, QDir::Name | QDir::IgnoreCase,
           QDir::Dirs | QDir::Files | QDir::Drives);
    m_info = getShortPathInfo(d.absPath());

#ifdef NOAH_HOST_PORT
    const QStringList found = noahFind(dir, m_ext);
    for (uint i = 0; i < found.count(); i++) {
        m_info = getShortPathInfo(found[i]);
        emit oneFileHaveFound(found[i]);
    }
#else
    QString cmd = (QString("find %1 -name ") + m_ext + " -print > /tmp/sslfile.lst").arg(dir);
    system(cmd.latin1());

    QFile file(QString("/tmp/sslfile.lst"));
    QString line;
    if (file.exists() && getExitState() == T_RUNNING) {
        file.open(IO_ReadOnly);
        while (!file.atEnd() && getExitState() == T_RUNNING
               && file.readLine(line, 1024) != -1) {
            line = line.replace(QRegExp("\n"), QString::null);
            m_info = getShortPathInfo(line);
            emit oneFileHaveFound(QString::fromLocal8Bit(line));
        }
        file.close();
    }
#endif
}

#ifndef NOAH_HOST_PORT
static void *searchThread(void *arg)
{
    setExitState(T_RUNNING);
    if (arg)
        ((NK2SearchFileDialog *)arg)->run();
    setExitState(T_FINISHED);
    pthread_exit(0);
}
#endif

// The path for display: the storage roots by their (Chinese) names, long paths
// shortened to their first and last 10 characters.
QString NK2SearchFileDialog::getShortPathInfo(const QString &path)
{
#ifdef NOAH_HOST_PORT           // the names are Unicode here
    QString info = path;
#else
    QString info = QString::fromLocal8Bit(path);
#endif
    if (info.startsWith("/mnt/UsrDisk"))
        info.replace(0, 12, tr("本地磁盘:"));
    else if (info.startsWith("/mnt/mmc"))
        info.replace(0, 8, tr("存储卡:"));
    if (info.length() > 20)
        info = info.left(10) + "..." + info.right(10);
    return info;
}

void NK2SearchFileDialog::start(const QStringList &paths, const QString &ext)
{
    if (getExitState() != T_RUNNING) {
        m_paths = paths;
        m_ext = ext;
#ifdef NOAH_HOST_PORT           // a moment's work, and strings are not for two threads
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

void NK2SearchFileDialog::run()
{
    while (getExitState() == T_RUNNING && m_paths.count() != 0) {
        searchDir(m_paths.first());
        m_paths.remove(m_paths.first());
    }
}

void NK2SearchFileDialog::stop()
{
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
