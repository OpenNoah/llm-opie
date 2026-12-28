// CTTSearchThread: the window that is shown while a pack is searched for exercises, and the thread that searches (libtutorship.so).
#include "cttsearchthread.h"

#include <dlfcn.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <qapplication.h>
#include <qlabel.h>
#include <qlayout.h>

#include <qpeapplication.h>

#include "../libbtsoft/read_zip.h"
#include "cstmsgwindow.h"
#include "tutorship.h"

// The search takes the text as wchar_t; the vendor filled it as unsigned int
#if defined(_WIN32)
typedef wchar_t KeyChar;
#else
typedef unsigned int KeyChar;
#endif

void *tt_search_thread(void *arg);

CTTSearchThread::CTTSearchThread(QList<CRubricIndex> *l, QString &z, QString &k, int t, int n, QWidget *parent, const char *name)
    : QDialog(parent, name, true, WStyle_Customize)
{
    list = l;
    keyword = k;
    zip = z;
    type = t;
    count = n;
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    QVBoxLayout *layout = new QVBoxLayout(this);
    label = new QLabel(this);
    label->setAlignment(AlignCenter);
    QPalette p(label->palette());
    p.setColor(QColorGroup::Foreground, white);
    label->setPalette(p);
    layout->addWidget(label);
    state = 0;
    resize(192, 56);
    setGeometry((QApplication::desktop()->width() - width()) / 2, (QApplication::desktop()->height() - height()) / 2,
                width(), height());
#ifdef NOAH_HOST_RESIZE
    qvCentre(this);
#endif
    status = 0;
    unused = 0;
#ifndef __mips__
    pictureTimer = 0;
#endif
    pollTimer = startTimer(500);
}

void CTTSearchThread::stop()
{
}

void *tt_search_thread(void *arg)
{
    CTTSearchThread *w = (CTTSearchThread *)arg;
    if (w) {
        w->state = 1;
        w->search();
        w->state = 2;
    }
    pthread_exit(NULL);
}

// The first number of a version
int st_getMajor(const char *version)
{
    if (!version)
        return 0;
    const char *p = version;
    for (; *p; p++) {
        int c = *p;
        if (c >= '0' && c <= '9')
            break;
    }
    return atoi(p);
}

// Puts n different numbers from 1 to max into the array and returns the biggest of them
int randArray(int *array, int n, int max)
{
    int last = 0;
    if (max < n) {
        // RE: vendor: the rest is filled with 1, so the first question comes several times. search() never asks for that many
        last = randArray(array, max, max);
        for (int i = max; i < n; i++)
            array[i] = 1;
        return last;
    }
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        bool same;
        do {
            same = false;
            array[i] = 1 + (int)((float)max * rand() / (RAND_MAX + 1.0));
            if (array[i] > last)
                last = array[i];
            for (int k = 0; k < i; k++) {
                if (array[i] == array[k]) {
                    same = true;
                    break;
                }
            }
        } while (same);
    }
    return last;
}

void CTTSearchThread::closeEvent(QCloseEvent *e)
{
#ifdef NOAH_HOST_PORT           // the thread uses this window
    if (state == 1) {
        e->ignore();
        return;
    }
#endif
    QDialog::closeEvent(e);
}

void CTTSearchThread::keyPressEvent(QKeyEvent *e)
{
    if (state == 2)
        QDialog::keyPressEvent(e);
}

void CTTSearchThread::search()
{
    list->clear();
    void *lib;
    if (st_getMajor(g_pkgCfg.version.latin1()) < 2)
        lib = dlopen("libbtsoft.so", RTLD_LAZY);
    else
        lib = dlopen("libbtsoft.2.0.0.so", RTLD_LAZY);
    if (!lib) {
        status = 90001;
    } else {
        SearchQuestion *(*create)() = (SearchQuestion *(*)())dlsym(lib, "create");
        void (*destroy)(SearchQuestion *) = (void (*)(SearchQuestion *))dlsym(lib, "destroy");
        if (!create || !destroy) {
            dlclose(lib);
            status = 90002;
        } else {
            // RE: vendor: two arrays, cleared and not used
            char unused1[40], unused2[40];
            memset(unused1, 0, sizeof(unused1));
            memset(unused2, 0, sizeof(unused2));
            KeyChar *key = new KeyChar[keyword.length() + 1];
            for (uint i = 0; i < keyword.length(); i++)
                key[i] = keyword.at(i).unicode();
            key[keyword.length()] = 0;
            char *file = new char[zip.length() + 1];
            strcpy(file, zip.latin1());
            file[zip.length()] = 0;
            SearchQuestion *s = create();
#ifdef NOAH_HOST_ROOTFS         // the engine opens the file itself
            const QCString host = noahHostPathC(file);
            int found = s->Search((char *)host.data(), (wchar_t *)key, 0, type, &status);
#else
            int found = s->Search(file, (wchar_t *)key, 0, type, &status);
#endif
            if (status >= 10001 && status <= 10006) {
                destroy(s);
                delete[] file;
                delete[] key;
                dlclose(lib);
                return;
            }
            int n = found > count ? count : found;
            int *numbers = new int[n];
            memset(numbers, 0, n * sizeof(int));
            int last = randArray(numbers, n, found > 100 ? 100 : found);
            int *offsets = new int[last];
            int *sizes = new int[last];
            memset(offsets, 0, last * sizeof(int));
            memset(sizes, 0, last * sizeof(int));
            for (int i = 0; i < last; i++)
                if (!s->NextResult(&offsets[i], &sizes[i]))
                    break;
            for (int i = 0; i < n; i++)
                list->append(new CRubricIndex(zip, offsets[numbers[i] - 1], sizes[numbers[i] - 1]));
            delete[] numbers;
            delete[] offsets;
            delete[] sizes;
            destroy(s);
            delete[] file;
            delete[] key;
            dlclose(lib);
        }
    }
}

CTTSearchThread::~CTTSearchThread()
{
}

void CTTSearchThread::start()
{
    label->setText(tr("正在组织数据..."));
    pthread_t t;
    if (pthread_create(&t, NULL, tt_search_thread, this) != 0) {
        CSTMsgWindow w(tr("创建搜索线程失败"), 2000);
        w.exec();
    }
}

void CTTSearchThread::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == pollTimer) {
        if (state == 2) {
            label->setText(tr("正在加载数据..."));
            killTimer(pollTimer);
            accept();
        }
    } else if (e->timerId() == pictureTimer) {
        killTimer(pictureTimer);
        pictureTimer = 0;
        QPixmap back(nk2_qembed_findData("POPUP_BG.png"));
        if (!back.isNull()) {
            setBackgroundPixmap(back);
            label->setBackgroundOrigin(ParentOrigin);
            label->setBackgroundPixmap(back);
        }
    }
    QObject::timerEvent(e);
}

void CTTSearchThread::showEvent(QShowEvent *e)
{
    pictureTimer = startTimer(100);
    QWidget::showEvent(e);
}
