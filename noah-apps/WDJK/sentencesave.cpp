#include <qlayout.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include "sqlitedecl.h"
#include "jzsx.h"
#include "crename.h"
#include "sentencesave.h"
#include "wdjkglobal.h"

#define GBK(s) QTextCodec::codecForName("GBK")->toUnicode(s)

bool SentenceSave::threadStop = false;

SentenceSave::SentenceSave(QString sentences, CListView *listView, QWidget *parent, const char *name)
    : QDialog(parent, name, TRUE, WType_TopLevel | WStyle_Customize | WStyle_NoBorderEx)
{
    QPalette pal(palette());
    pal.setColor(QColorGroup::Foreground, white);
    setPalette(pal);
    m_pListView = listView;
    m_pRename = new CReName(m_sentences, m_pListView, 1, this);     // never shown (vendor)
    m_close = false;
    m_sentences = listView->currentItem()->text(1);
    m_sentences = m_sentences + sentences;
    initUI();
}

SentenceSave::~SentenceSave()
{
}

void SentenceSave::initUI()
{
    threadStop = false;
    setFixedHeight(56);
    setFixedWidth(192);
    setBackgroundPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "Infobackimage.png"));
    QVBoxLayout *layout = new QVBoxLayout(this, 0);
    m_pLabel = new QLabel(tr("已添加到指定的句库......"), this);
    m_pLabel->setAlignment(AlignCenter);
    m_pLabel->setBackgroundPixmap(*m_pLabel->parentWidget()->backgroundPixmap());
    m_pLabel->setBackgroundOrigin(ParentOrigin);
    layout->addWidget(m_pLabel);
    m_pTimer = new QTimer(this);
    connect(m_pTimer, SIGNAL(timeout()), this, SLOT(timeout()));
    m_pTimer->start(500);
}

CListView *SentenceSave::getPlistView()
{
    return m_pListView;
}

QString SentenceSave::getString()
{
    return m_sentences;
}

void *SaveThread(void *arg)
{
    SentenceSave *save = (SentenceSave *)arg;
    sqlite3 *db;
    if (sqlite3_open(JZSX_DB, &db) != 0)
        return 0;
    QListViewItem *item = save->getPlistView()->currentItem();
    int row = save->getPlistView()->itemPos(item) / 22;
    char *sql = sqlite3_mprintf("update %q set %q='%q' where rowid=%u", JZSX_TABLE, JZSX_SENTENCES,
                                (const char *)save->getString().utf8(), item->text(2).toInt());
    if (sqlite3_exec(db, sql, 0, 0, 0) != 0) {
        QMessageBox::warning(0, GBK("保存"), GBK("保存数据错误！"), GBK("确定"));
    } else {
        sql = sqlite3_mprintf("VACUUM %q;", JZSX_TABLE);
        sqlite3_exec(db, sql, 0, 0, 0);
    }
    sqlite3_free(sql);
    sqlite3_close(db);
    save->getPlistView()->listRecord(0, 0);
    QListViewItemIterator it(save->getPlistView());
    it += row;
    save->getPlistView()->setCurrentItem(it.current());
    SentenceSave::threadStop = true;
    sem_post(&SemSearchStop);
    return 0;
}

void SentenceSave::exec()
{
    pthread_t thread;
    pthread_attr_t attr;
    threadStop = false;
    pthread_attr_init(&attr);
    pthread_attr_setscope(&attr, PTHREAD_SCOPE_SYSTEM);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
#ifdef NOAH_HOST_PORT
    SaveThread(this);           // widgets are the main thread's
#else
    pthread_create(&thread, &attr, SaveThread, this);
#endif
    QDialog::exec();
}

void SentenceSave::keyPressEvent(QKeyEvent *e)
{
    QDialog::keyPressEvent(e);
}

void SentenceSave::timeout()
{
    if (m_close) {
        m_pTimer->stop();
        close();
        return;
    }
    if (threadStop) {
        m_pTimer->stop();
        close();
    }
}
