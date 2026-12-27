#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <string.h>
#include "wdjkwaiting.h"
#include "wdjkdictanalyze.h"
#include "wdjkglobal.h"

bool WDJKWaiting::threadStop = false;

WDJKWaiting::WDJKWaiting(QWidget *parent, const char *name)
    : QDialog(parent, name, TRUE, WType_TopLevel | WStyle_Customize | WStyle_NoBorderEx)
{
    QPalette pal(palette());
    pal.setColor(QColorGroup::Foreground, white);
    setPalette(pal);
    m_notFound = false;
    initUI();
    Global::hideInputMethod();
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
}

WDJKWaiting::~WDJKWaiting()
{
    if (m_pDictPath)
        delete[] m_pDictPath;
}

void WDJKWaiting::initUI()
{
    threadStop = false;
    m_pKeyWord = 0;
    m_pDictPath = 0;
    setFixedHeight(56);
    setFixedWidth(192);
    setBackgroundPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "Infobackimage.png"));
    m_pDictPath = new char[DICTPATH.local8Bit().length() + 1];
    strcpy(m_pDictPath, DICTPATH.local8Bit());
    m_pDictPath[DICTPATH.local8Bit().length()] = 0;

    QVBoxLayout *layout = new QVBoxLayout(this, 0);
    m_pLabel = new QLabel(tr("搜索中......"), this);
    m_pLabel->setAlignment(AlignCenter);
    m_pLabel->setBackgroundPixmap(*m_pLabel->parentWidget()->backgroundPixmap());
    m_pLabel->setBackgroundOrigin(ParentOrigin);
    layout->addWidget(m_pLabel);

    m_pTimer = new QTimer(this);
    connect(m_pTimer, SIGNAL(timeout()), this, SLOT(timeout()));
    m_pTimer->start(500);
}

void WDJKWaiting::setKeyWord(char *keyword)
{
    m_pKeyWord = keyword;
}

void *SearchThread(void *arg)
{
    WDJKWaiting *waiting = (WDJKWaiting *)arg;
    WDJKDictAnalyze dict(waiting->m_pDictPath);
    dict.GetSentences(waiting->m_pKeyWord);
    WDJKWaiting::threadStop = true;
    sem_post(&SemSearchStop);
    return 0;
}

void WDJKWaiting::exec()
{
    pthread_t thread;
    pthread_attr_t attr;
    threadStop = false;
    pthread_attr_init(&attr);
    pthread_attr_setscope(&attr, PTHREAD_SCOPE_SYSTEM);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pthread_create(&thread, &attr, SearchThread, this);
    QDialog::exec();
}

void WDJKWaiting::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape || e->key() == 0)
        WDJKDictAnalyze::ifCancel = true;
    else
        QDialog::keyPressEvent(e);
}

void WDJKWaiting::timeout()
{
    if (m_notFound) {
        m_pTimer->stop();
        close();
        return;
    }
    if (threadStop) {
        if (SentencePages.size() != 0) {
            m_pTimer->stop();
            close();
            return;
        }
        setBackgroundPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "Errorbackimage.png"));
        m_pLabel->setBackgroundPixmap(*m_pLabel->parentWidget()->backgroundPixmap());
        m_pLabel->setBackgroundOrigin(ParentOrigin);
        m_notFound = true;
        m_pLabel->setText(tr("没有找到句子"));
        m_pTimer->changeInterval(2000);
    }
}
