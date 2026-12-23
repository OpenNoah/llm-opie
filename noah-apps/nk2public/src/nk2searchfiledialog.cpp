// NK2SearchFileDialog (see nk2searchfiledialog.h). Vendor object 7, first part
// (0x430b40..0x434880).
//
// The search runs on a pthread. Its state, and the path shown in the dialog, are file
// statics guarded by mutexes (so only one search can run at a time).

#include "nk2searchfiledialog.h"
#include "nk2common.h"

#include <qlabel.h>
#include <qlayout.h>
#include <qpalette.h>
#include <qdir.h>
#include <qfile.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qpeapplication.h>

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dirent.h>
#include <qpe/resource.h>          // not needed; with it the compiler makes the same code as the vendor's

static const char s_usrDisk[] = "/mnt/UsrDisk";
static const char s_mmc[] = "/mnt/mmc";
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

// The dialog's geometry.
static QRect sfdRect( 57, 67, 205, 79 );

// The search thread's state. The names of 1 and 2 are from the vendor's messages.
enum { T_IDLE = 0, T_RUNNING = 1, T_FINISHED = 2, T_STOP = 3 };

static pthread_mutex_t s_exitMutex = PTHREAD_MUTEX_INITIALIZER;
static int s_exitState;
static pthread_mutex_t s_infoMutex = PTHREAD_MUTEX_INITIALIZER;

void NK2SearchFileDialog::getSearchResult(QStringList &result)
{
    // RE: same behaviour, not instruction-identical: block order and registers.
    result = m_result;
}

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

void NK2SearchFileDialog::closeEvent(QCloseEvent *e)
{
    if (getExitState() == T_RUNNING) {
        setExitState(T_STOP);
        printf("getExitState() == T_RUNNING close event\n");
        while (getExitState() != T_FINISHED) {
            printf("getExitState() != T_FINISHED close event\n");
            usleep(10000);
        }
    }
    printf("close event\n");
    QDialog::closeEvent(e);
}

#ifdef NOAH_HOST_ROOTFS
// find(1) for the *.ssl files under dir, a device path; the root has the device's programs.
static void findPacks(const QString &dir, QStringList &result)
{
    QDir d(dir);
    d.setFilter(QDir::Dirs | QDir::Files | QDir::Hidden);
    const QStringList names = d.entryList();
    for (QStringList::ConstIterator it = names.begin(); it != names.end(); ++it) {
        if (getExitState() != T_RUNNING)
            return;
        if (*it == "." || *it == "..")
            continue;
        QFileInfo info(d, *it);
        if ((*it).right(4) == ".ssl")
            result.append(info.filePath());
        if (info.isDir() && !info.isSymLink())
            findPacks(info.filePath(), result);
    }
}

#endif
// Lists the *.ssl files under dir (with the system's find) into m_result.
void NK2SearchFileDialog::searchDir(const QString &dir)
{
    // RE: same behaviour, not instruction-identical: block order and registers.
    QDir d(dir, QString::null, QDir::Name | QDir::IgnoreCase,
           QDir::Dirs | QDir::Files | QDir::Drives);
    pthread_mutex_lock(&s_infoMutex);
    m_info = getShortPathInfo(d.absPath());
    pthread_mutex_unlock(&s_infoMutex);

#ifdef NOAH_HOST_ROOTFS
    findPacks(dir, m_result);
    return;
#endif
    QString cmd = QString("find %1 -name *.ssl -print > /tmp/sslfile.lst").arg(dir);
    printf("---------------access system find--------------- \n");
    system(cmd.latin1());
    printf("---------------exit system find--------------- \n");

    QFile file(QString("/tmp/sslfile.lst"));
    QString line;
    if (file.exists() && getExitState() == T_RUNNING) {
        file.open(IO_ReadOnly);
        while (!file.atEnd() && getExitState() == T_RUNNING
               && file.readLine(line, 1024) != -1) {
            line = QTextCodec::codecForLocale()->toUnicode(
                line.replace(QRegExp(QString("\n")), QString::null).latin1());
            pthread_mutex_lock(&s_infoMutex);
            m_info = getShortPathInfo(line);
            pthread_mutex_unlock(&s_infoMutex);
            m_result.append(line);
        }
        file.close();
    }
}

void NK2SearchFileDialog::updateInfo()
{
    pthread_mutex_lock(&s_infoMutex);
    QString info(m_info);
    pthread_mutex_unlock(&s_infoMutex);
    if (info != m_shownInfo) {
        m_shownInfo = info;
        m_infoLabel->setText(info);
    }
}

void NK2SearchFileDialog::initUI()
{
    // RE: same behaviour, not instruction-identical: registers and instruction order.
    setCaption(tr("Search"));
#ifdef NOAH_HOST_RESIZE
    setGeometry(noahPopupRect(parentWidget(), sfdRect));
#else
    setGeometry(sfdRect);
#endif
    QPixmap bg = nk2Pixmap("bg_popup_large");
    setBackgroundPixmap(bg);

    m_titleLabel = new QLabel(tr("Searching..."), this);
    m_infoLabel = new QLabel(this);
    QPalette pal(m_titleLabel->palette());
    pal.setColor(QColorGroup::Foreground, white);
    m_titleLabel->setPalette(pal);
    m_infoLabel->setPalette(pal);
    m_titleLabel->setBackgroundOrigin(ParentOrigin);
    m_titleLabel->setBackgroundPixmap(bg);
    m_titleLabel->setFixedWidth(185);
    m_infoLabel->setBackgroundOrigin(ParentOrigin);
    m_infoLabel->setBackgroundPixmap(bg);
    m_infoLabel->setFixedWidth(185);

    m_layout = new QVBoxLayout(this, 10, 8);
    m_layout->addWidget(m_titleLabel);
    m_layout->addWidget(m_infoLabel);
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

void NK2SearchFileDialog::stop()
{
    printf("void NK2SearchFileDialog::stop(void)\n");
    setExitState(T_STOP);
    close();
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
    QDialog::timerEvent(e);
    if (e->timerId() == m_updateTimer) {
        updateInfo();
        return;
    }
    if (e->timerId() == m_finishTimer) {
        if (getExitState() == T_FINISHED) {
            killTimer(m_updateTimer);
            killTimer(m_finishTimer);
            accept();
        }
    }
}

void NK2SearchFileDialog::start(const QStringList &paths, const QString &ext)
{
    if (getExitState() != T_RUNNING) {
        m_paths = paths;
        m_ext = ext;
        pthread_t thread = 0;
        pthread_create(&thread, 0, searchThread, this);
        m_updateTimer = startTimer(100);
        m_finishTimer = startTimer(200);
    }
}

NK2SearchFileDialog::NK2SearchFileDialog(QWidget *parent, const char *name)
    : QDialog(parent, name, TRUE, WStyle_Customize | WRepaintNoErase), m_shownInfo("")
{
    m_paths.clear();
    m_result.clear();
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
