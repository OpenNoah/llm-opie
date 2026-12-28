// ProgressDialog (see progressdialog.h).

#include "progressdialog.h"
#include <qapplication.h>
#include <qfile.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
#include "kpspublic.h"

static const char s_usrDisk[] = "/mnt/UsrDisk";
static const char s_mmc[] = "/mnt/mmc";

#define FILE_LIST "/tmp/sslfile.lst"

T_THREAD_STATE g_state;
pthread_mutex_t search_file_thread_mutex;
static pthread_mutex_t s_textMutex;

T_THREAD_STATE getExitState()
{
    if (pthread_mutex_lock(&search_file_thread_mutex))
        return SEARCH_RUN;
    T_THREAD_STATE state = g_state;
    pthread_mutex_unlock(&search_file_thread_mutex);
    return state;
}

void setExitState(T_THREAD_STATE state)
{
    if (pthread_mutex_lock(&search_file_thread_mutex))
        return;
    g_state = state;
    pthread_mutex_unlock(&search_file_thread_mutex);
}

void *SearchThread(void *arg)
{
    ProgressDialog *dialog = (ProgressDialog *)arg;
    setExitState(SEARCH_RUN);
    if (dialog) {
        dialog->setInfo(QObject::tr("storage disk"));
        dialog->SearchFilesRun(s_mmc);
        dialog->setInfo(QObject::tr("local disk"));
        dialog->SearchFilesRun(s_usrDisk);
    }
    setExitState(SEARCH_DONE);
    pthread_exit(0);
}

ProgressDialog::ProgressDialog(QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, WStyle_Customize, true)
{
    setCaption(tr("Search"));
    resize(192, 56);
    setGeometry((QApplication::desktop()->width() - width()) / 2,
                (QApplication::desktop()->height() - height()) / 2, width(), height());
#ifdef NOAH_HOST_RESIZE
    qvCentre(this);
#endif
    clearWFlags(WStyle_Minimize);
    QVBoxLayout *layout = new QVBoxLayout(this);
    m_frame = new QFrame(this);
    layout->addWidget(m_frame);
    QPalette pal(palette());
    pal.setColor(QColorGroup::Foreground, white);
    m_title = new QLabel(tr("Searching..."), m_frame);
    m_info = new QLabel(m_frame);
    m_title->setPalette(pal);
    m_info->setPalette(pal);
    QPixmap background(nk2_qembed_findData("POPUP_BG.png"));
    if (!background.isNull()) {
        setBackgroundPixmap(background);
        m_frame->setBackgroundOrigin(ParentOrigin);
        m_frame->setBackgroundPixmap(background);
        m_title->setBackgroundOrigin(ParentOrigin);
        m_title->setBackgroundPixmap(background);
        m_info->setBackgroundOrigin(ParentOrigin);
        m_info->setBackgroundPixmap(background);
    }
    m_titleBox = new QHBoxLayout();
    m_titleBox->addSpacing(20);
    m_titleBox->setAlignment(AlignLeft);
    m_titleBox->addWidget(m_title);
    m_infoBox = new QHBoxLayout();
    m_infoBox->addSpacing(20);
    m_infoBox->setAlignment(AlignLeft);
    m_infoBox->addWidget(m_info);
    m_box = new QVBoxLayout(m_frame, 4, 4);
    m_box->setAlignment(AlignTop);
    m_box->addSpacing(2);
    m_box->addLayout(m_titleBox);
    m_box->addSpacing(2);
    m_box->addLayout(m_infoBox);
    m_box->addStretch(10);
    setExitState(SEARCH_IDLE);
    m_infoTimer = startTimer(60);
    m_endTimer = 0;
}

ProgressDialog::~ProgressDialog()
{
    if (getExitState() == SEARCH_RUN) {
        setExitState(SEARCH_STOP);
        while (getExitState() != SEARCH_DONE)
            usleep(100);
    }
    if (m_info) {
        delete m_info;
        m_info = 0;
    }
    if (m_box) {
        delete m_box;
        m_box = 0;
    }
    if (m_frame) {
        delete m_frame;
        m_frame = 0;
    }
}

void ProgressDialog::customEvent(QCustomEvent *e)
{
    if (e->type() == 1001)
        m_title->setText(m_text);
}

void ProgressDialog::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == m_infoTimer)
        UpdateInfo();
    else if (e->timerId() == m_endTimer) {
#ifdef NOAH_HOST_PORT
        if (getExitState() == SEARCH_IDLE) {
            killTimer(m_endTimer);
            setExitState(SEARCH_RUN);
            SearchFilesRun(s_mmc);
            SearchFilesRun(s_usrDisk);
            setExitState(SEARCH_DONE);
        }
#endif
        if (getExitState() == SEARCH_DONE)
            accept();
    }
}

void ProgressDialog::setInfo(QString text)
{
    pthread_mutex_lock(&s_textMutex);
    m_text = text;
    pthread_mutex_unlock(&s_textMutex);
}

void ProgressDialog::UpdateInfo()
{
    pthread_mutex_lock(&s_textMutex);
    QString text = m_text;
    pthread_mutex_unlock(&s_textMutex);
    if (m_shown != text) {
        m_shown = text;
        m_info->setText(text);
        m_info->update();
    }
}

void ProgressDialog::SearchFilesStart()
{
#ifndef NOAH_HOST_PORT           // the results make icons, which belong to this thread
    pthread_t thread;
    pthread_create(&thread, 0, SearchThread, this);
#endif
    m_endTimer = startTimer(100);
}

void ProgressDialog::SearchFilesRun(const char *path)
{
    if (getExitState() != SEARCH_RUN)
        return;
#ifdef NOAH_HOST_PORT
    const QStringList found = noahFind(path, "*.ssl");
    for (QStringList::ConstIterator it = found.begin(); it != found.end() && getExitState() == SEARCH_RUN; ++it)
        emit OneFileHaveFound(*it);
    return;
#endif
    QString command = QString("find %1 -name *.ssl -print > " FILE_LIST).arg(path);
    system(command.latin1());
    QFile f(FILE_LIST);
    if (f.exists()) {
        f.open(IO_ReadOnly);
        while (!f.atEnd()) {
            if (getExitState() != SEARCH_RUN)
                break;
            QString line;
            if (f.readLine(line, 1024) == -1)
                break;
            QTextCodec *codec = QTextCodec::codecForLocale();
            emit OneFileHaveFound(codec->toUnicode(line.replace(QRegExp("\n"), QString::null).latin1()));
        }
        f.close();
    }
}

bool ProgressDialog::SearchSpecifPath(const char *path, QStringList *files)
{
    files->clear();
#ifdef NOAH_HOST_PORT
    *files = noahFind(path, "*.ssl");
    return true;
#endif
    QString command = QString("find %1 -name *.ssl -print > " FILE_LIST).arg(path);
    system(command.latin1());
    QFile f(FILE_LIST);
    if (!f.exists())
        return false;
    f.open(IO_ReadOnly);
    while (!f.atEnd()) {
        QString line;
        if (f.readLine(line, 1024) == -1)
            break;
        QTextCodec *codec = QTextCodec::codecForLocale();
        files->append(codec->toUnicode(line.replace(QRegExp("\n"), QString::null).latin1()));
    }
    f.close();
    return true;
}
