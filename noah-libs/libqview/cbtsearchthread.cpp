// CBTSearchThread: the window that is shown while the text of the questions is searched, and the thread that searches (libqview.so).
#include "cbtsearchthread.h"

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

CThreadMutex bt_state_mutex;
BTThread_State g_btts_state;
QString g_msgblank("");

void *btsearch_thread(void *);

void CBTSearchThread::start()
{
    if (!m_libHandle || !BTCreate || !BTDestroy) {
        label->setText(g_msgblank + tr("加载搜索引擎失败"));
        if (closeTimer)
            killTimer(closeTimer);
        closeTimer = startTimer(2000);
        return;
    }
    label->setText(g_msgblank + tr("正在搜索，请稍候..."));
#ifndef __mips__
    setBTTSState(BTThreadRunning);      // vendor: only in the thread, the timer may see the last search's "done"
#endif
    pthread_t t;
    if (pthread_create(&t, NULL, btsearch_thread, NULL) != 0) {
        label->setText(g_msgblank + tr("搜索出现异常错误"));
        if (closeTimer)
            killTimer(closeTimer);
        closeTimer = startTimer(2000);
    }
    pollTimer = startTimer(100);
}

void CBTSearchThread::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == closeTimer) {
        killTimers();
        accept();
    } else if (e->timerId() == pollTimer) {
        if (getBTTSState() == BTThreadDone) {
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

CBTSearchThread::CBTSearchThread(QWidget *parent, const char *)
    : NMQDialog(parent, "btsearchthread", true, WStyle_Customize)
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

void *btsearch_thread(void *)
{
#ifdef __mips__
    setBTTSState(BTThreadRunning);
#endif
    KeyChar *key = new KeyChar[g_sKeyword.length() + 1];
    for (uint k = 0; k < g_sKeyword.length(); k++)
        key[k] = g_sKeyword.at(k).unicode();
    key[g_sKeyword.length()] = 0;
    int status = 0;
    for (int i = g_slPackage.count() - 1; i >= 0; i--) {
        if (getBTTSState() == BTThreadStop)
            break;
        QString &package = g_slPackage[i];
        g_currentPkgIndex = i;
        char *file = new char[package.local8Bit().length() + 1];
        strcpy(file, package.local8Bit());
        file[package.local8Bit().length()] = 0;
        if (g_sqSearch) {
            BTDestroy(g_sqSearch);
            g_sqSearch = NULL;
        }
        g_sqSearch = BTCreate();
#ifdef NOAH_HOST_ROOTFS     // the engine opens the file itself
        int count = g_sqSearch->Search(NOAH_PATH_C(file), (wchar_t *)key, g_nOption, g_nLevel, &status);
#else
        int count = g_sqSearch->Search(file, (wchar_t *)key, g_nOption, g_nLevel, &status);
#endif
        g_psrList.prepend(new CPackageResult(i, status, count));
        delete[] file;
    }
    delete[] key;
    setBTTSState(BTThreadDone);
    pthread_exit(NULL);
}

void CBTSearchThread::closeEvent(QCloseEvent *e)
{
    stop();
    QDialog::closeEvent(e);
}

void CBTSearchThread::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape) {
        killTimers();
        stop();
    }
    QDialog::keyPressEvent(e);
}

void CBTSearchThread::stop()
{
    if (getBTTSState() == BTThreadRunning) {
        setBTTSState(BTThreadStop);
        while (getBTTSState() != BTThreadDone)
            usleep(100);
    }
}

void setBTTSState(BTThread_State s)
{
    if (bt_state_mutex.lock()) {
        g_btts_state = s;
        bt_state_mutex.unlock();
    }
}

BTThread_State getBTTSState()
{
    BTThread_State s = BTThreadUnknown;
    if (bt_state_mutex.lock()) {
        s = g_btts_state;
        bt_state_mutex.unlock();
    }
    return s;
}

CBTSearchThread::~CBTSearchThread()
{
    if (window) {
        delete window;
        window = NULL;
    }
    if (g_sqSearch) {
        BTDestroy(g_sqSearch);
        g_sqSearch = NULL;
    }
}
