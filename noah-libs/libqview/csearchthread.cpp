// CSearchThread: the window that is shown while the packs are searched, and the thread that searches (libqview.so).
#include "csearchthread.h"

#include <pthread.h>
#include <string.h>
#include <unistd.h>

#include <qapplication.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpeapplication.h>

#include "../libprecise/precise.h"
#include "cresultwindow.h"
#include "csearchresult.h"
#include "cthreadmutex.h"
#include "qview.h"

#define MAX_QUESTIONS 10000

CThreadMutex state_mutex;
Thread_State g_ts_state;

void *search_thread(void *);

CSearchThread::CSearchThread(QWidget *parent, const char *)
    : NMQDialog(parent, "searchthread", true, WStyle_Customize)
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    QVBoxLayout *layout = new QVBoxLayout(this);
    label = new QLabel(g_msgblank + tr("准备搜索..."), this);
    label->setAlignment(AlignCenter);
    layout->addWidget(label);
    resize(192, 56);
    setGeometry((QApplication::desktop()->width() - width()) / 2, (QApplication::desktop()->height() - height()) / 2,
                width(), height());
#ifdef NOAH_HOST_RESIZE
    qvCentre(this);
#endif
    QPixmap back(nk2_qembed_findData("POPUP_BG.png"));
    if (!back.isNull()) {
        setBackgroundPixmap(back);
        label->setBackgroundOrigin(ParentOrigin);
        label->setBackgroundPixmap(back);
    }
    closeTimer = 0;
    window = NULL;
    pollTimer = 0;
    CSearchResult::clear();
    g_psrList.clear();
    QPalette p(label->palette());
    p.setColor(QColorGroup::Foreground, white);
    label->setPalette(p);
}

void CSearchThread::start()
{
    label->setText(g_msgblank + tr("正在搜索，请稍候..."));
#ifndef __mips__
    setTSState(ThreadRunning);          // vendor: only in the thread
#endif
    pthread_t t;
    if (pthread_create(&t, NULL, search_thread, NULL) != 0) {
        label->setText(g_msgblank + tr("搜索出现异常错误"));
        if (closeTimer)
            killTimer(closeTimer);
        closeTimer = startTimer(2000);
    }
    pollTimer = startTimer(100);
}

void CSearchThread::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == closeTimer) {
        killTimers();
        accept();
    } else if (e->timerId() == pollTimer) {
        if (getTSState() == ThreadDone) {
            killTimer(pollTimer);
            g_TotalCount = 0;
            for (uint i = 0; i < g_psrList.count(); i++) {
                CPackageResult *r = g_psrList.at(i);
                if (r->status == 0)
                    g_TotalCount += r->count;
            }
            if (g_TotalCount == 0) {
                label->setText(g_msgblank + tr("未搜到任何结果"));
                if (closeTimer)
                    killTimer(closeTimer);
                closeTimer = startTimer(2000);
            } else {
                label->setText(g_msgblank + tr("正在加载试题..."));
                window = new CResultWindow(NULL, parentWidget(), "libqview_resultwindow");
                hide();
                window->showMaximized();
                window->setActiveWindow();
                window->exec();
                stop();
                delete window;
                window = NULL;
                killTimers();
                accept();
            }
        }
    }
    QObject::timerEvent(e);
}

void *search_thread(void *)
{
#ifdef __mips__
    setTSState(ThreadRunning);
#endif
    long status = 0;
    long offsets[MAX_QUESTIONS];
    long sizes[MAX_QUESTIONS];
    int n = 0;
    int i = 0;
    for (QStringList::Iterator it = g_slPackage.begin(); it != g_slPackage.end() && n < MAX_QUESTIONS; ++it, i++) {
        if (getTSState() == ThreadStop)
            break;
        char *file = new char[(*it).local8Bit().length() + 1];
        strcpy(file, (*it).local8Bit());
        file[(*it).local8Bit().length()] = 0;
        int count = EASKSearchFirstQuestion(file, g_sKeyword.local8Bit(), g_nOption, offsets + n, sizes + n, MAX_QUESTIONS - n, &status);
        int s = status;
        g_psrList.prepend(new CPackageResult(i, s, count));
        if (status < 10001 || status > 10006) {
            for (int k = 0; k < count; k++) {
                if (n + k >= MAX_QUESTIONS)
                    break;
                g_rlResult.append(new CRubricIndex(file, offsets[n + k], sizes[n + k]));
            }
            n += count;
        }
        delete[] file;
    }
    setTSState(ThreadDone);
    pthread_exit(NULL);
}

void CSearchThread::closeEvent(QCloseEvent *e)
{
    stop();
    QDialog::closeEvent(e);
}

void CSearchThread::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape) {
        killTimers();
        stop();
    }
    QDialog::keyPressEvent(e);
}

void CSearchThread::stop()
{
    if (getTSState() == ThreadRunning) {
        setTSState(ThreadStop);
        while (getTSState() != ThreadDone)
            usleep(100);
    }
}

void setTSState(Thread_State s)
{
    if (state_mutex.lock()) {
        g_ts_state = s;
        state_mutex.unlock();
    }
}

Thread_State getTSState()
{
    Thread_State s = ThreadUnknown;
    if (state_mutex.lock()) {
        s = g_ts_state;
        state_mutex.unlock();
    }
    return s;
}

CSearchThread::~CSearchThread()
{
    if (window) {
        delete window;
        window = NULL;
    }
}
