#include <qpe/qpeapplication.h>
#include <qfile.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <stdio.h>
#include <stdlib.h>
#include "sqlitedecl.h"
#include "jzsx.h"
#include "clistmainview.h"
#include "clistviewopen.h"
#include "cmsgforcreatesentence.h"
#include "crename.h"
#include "sentencesave.h"
#include "wdjkglobal.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif

#define GBK(s) QTextCodec::codecForName("GBK")->toUnicode(s)

const char *DBPATH = "/mnt/UsrDisk/搜学/英语搜学/句子搜学/";

CListMainView::CListMainView(QString sentences, QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, WType_TopLevel)
{
    setCaption(tr("收藏夹"));
    m_sentences = sentences;
    SetCustomButtons(5);
    setFixedSize(320, 214);
    QVBoxLayout *layout = new QVBoxLayout(this, 0);
    layout->setResizeMode(QLayout::FreeResize);
    m_listView = 0;
    m_statusBar = 0;
    m_listView = new CListView(this);
    m_statusBar = new QFrame(this);
    m_statusBar->setBackgroundPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "status_bar.png"));
    m_statusBar->setFixedHeight(20);
    layout->addWidget(m_listView);
    layout->addWidget(m_statusBar);
    m_rename = 0;
    m_listViewOpen = 0;
    connect(m_listView, SIGNAL(clickTwo()), this, SLOT(clickOpen()));

#ifdef NOAH_HOST_PORT
    noahMakeDirs(GBK(DBPATH));
#else
    char cmd[128];
    sprintf(cmd, "mkdir -p %s", DBPATH);
    system(cmd);
#endif
    QFile *file = new QFile;
    if (file == 0)
        printf("file constuct Failed!~~~");
    file->setName(QTextCodec::codecForName("gb2312")->toUnicode(
        "/mnt/UsrDisk/搜学/英语搜学/句子搜学/句子搜学.db"));
    m_exists = file->exists();
    if (!m_exists) {
        CMsgForCreateSentence msg(this);
        msg.exec();
    }
    initialRecord();
}

CListMainView::~CListMainView()
{
    if (m_listViewOpen) {
        delete m_listViewOpen;
        m_listViewOpen = 0;
    }
    if (m_statusBar) {
        delete m_statusBar;
        m_statusBar = 0;
    }
    if (m_listView) {
        delete m_listView;
        m_listView = 0;
    }
}

void CListMainView::initialRecord()
{
    if (sqlite3_open(JZSX_DB, &m_db) == 0) {
        switch (createDataBase()) {
        case -1:
            printf("打开表有问题！");
            break;
        case -2:
            printf("创建数据库有问题！");
            break;
        case -3:
            printf("添加初始3个收藏夹有问题！");
            break;
        case -4:
            printf("File构造有问题！");
            break;
        default:
            break;
        }
        m_listView->listRecord(0, 0);
        m_listView->setCurrentItem(m_listView->firstChild());
    } else {
        QMessageBox::warning(parentWidget(), GBK("提示"), GBK("初始化错误"), GBK("确定"));
        parentWidget()->close();
    }
}

// The table, and three empty favourites when the database is new.
int CListMainView::createDataBase()
{
    // RE: one variable for all statements: of the three inserted rows only the last text is freed.
    char *sql = sqlite3_mprintf("create table if not exists Jzsx(%q %q,%q %q)", JZSX_TITLE, JZSX_TITLE_TYPE,
                                JZSX_SENTENCES, JZSX_SENTENCES_TYPE);
    int ret = sqlite3_exec(m_db, sql, 0, 0, 0);
    if (ret != 0) {
        QMessageBox::warning(this, GBK("提示"), GBK("磁盘空间已满!"), GBK("确定"));
        return -2;
    }
    if (!m_exists) {
#ifdef NOAH_HOST_PORT
        // it is open; the vendor's opens it once more and leaves this one so
#else
        if (sqlite3_open(JZSX_DB, &m_db) != 0)
            return -1;
#endif
        for (int i = 0; i < 3; i++) {
            sql = sqlite3_mprintf("insert into %q values('%q','%q');", "Jzsx",
                                     (const char *)GBK("收藏句库%1").arg(i + 1).utf8(), "");
            if (sqlite3_exec(m_db, sql, 0, 0, 0) != 0) {
                QMessageBox::warning(this, GBK("添加"), GBK("添加错误！"), GBK("确定"));
                return -3;
            }
        }
    }
    sqlite3_free(sql);
    sqlite3_close(m_db);
    return ret;
}

void CListMainView::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Enter || e->key() == Key_Return) {
        printf("keypress\n");
        clickOpen();
    } else {
        QDialog::keyPressEvent(e);
    }
}

void CListMainView::clickOpen()
{
    if (m_listView->childCount() == 0) {
        QMessageBox::warning(this, GBK("提示"), GBK("请先创建句库后再打开"), GBK("确定"));
        return;
    }
    QString text = "";
    text = m_listView->currentItem()->text(1);
    text = text.stripWhiteSpace();
    text = text.simplifyWhiteSpace();
    text = text.replace(QRegExp(" "), "");
    if (text.length() == 0) {
        QMessageBox::warning(this, GBK("提示"), GBK("请先添加句子"), GBK("确定"));
        return;
    }
    if (m_listViewOpen) {
        printf("come to (delete m_listViewOpen)\n");
        delete m_listViewOpen;
        m_listViewOpen = 0;
    }
    m_listViewOpen = new CListViewOpen("", m_listView, this, "favour");
    if (m_listViewOpen == 0)
        printf("listViewOpen constructed Failed~~~\n");
    m_listViewOpen->showMaximized();
    m_listViewOpen->exec(FALSE);
}

// Both: sentences, each ended by "<br>". false: one of the new ones is already there.
bool CListMainView::compareSentence(QString &news, QString &old)
{
    QString sentence = "";
    int len = news.length();
    int pos = 0;
    bool found = false;
    int start = 0;
    do {
        pos = news.find("<br>", pos) + 4;
        if (pos != 1) {
            if (start == 0)
                sentence = news.mid(0, pos);
            else
                sentence = news.mid(start, pos - start);
            start = pos;
        }
        if (old.find(sentence) != -1)
            found = true;
    } while (pos < len);
    return !found;
}

QImage CListMainView::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    bool pressed = (state & 1) && (state & 2);
    switch (button) {
    case 4:
        if (pressed)
            return QImage(DATAPATH + "/pics/np1000/wdjk/" + "delete_clk.png");
        else
            return QImage(DATAPATH + "/pics/np1000/wdjk/" + "delete.png");
    case 5:
        if (pressed)
            return QImage(DATAPATH + "/pics/np1000/wdjk/" + "rename_clk.png");
        else
            return QImage(DATAPATH + "/pics/np1000/wdjk/" + "rename.png");
    case 6:
        if (pressed)
            return QImage(DATAPATH + "/pics/np1000/wdjk/" + "add_clk.png");
        else
            return QImage(DATAPATH + "/pics/np1000/wdjk/" + "add.png");
    case 7:
        if (pressed)
            return QImage(DATAPATH + "/pics/np1000/wdjk/" + "open_clk.png");
        else
            return QImage(DATAPATH + "/pics/np1000/wdjk/" + "open.png");
    case 8:
        if (pressed)
            return QImage(DATAPATH + "/pics/np1000/wdjk/" + "save_clk.png");
        else
            return QImage(DATAPATH + "/pics/np1000/wdjk/" + "save.png");
    default:
        return QImage();
    }
}

QString CListMainView::GetButtonTip(WindowDecorationInterface::Button button)
{
    QString tip = "";
    switch (button) {
    case 4:
        tip = tr("删除指定收藏句库");
        break;
    case 5:
        tip = tr("重命名收藏句库");
        break;
    case 6:
        tip = tr("添加收藏句库");
        break;
    case 7:
        tip = tr("打开指定收藏句库");
        break;
    case 8:
        tip = tr("保存所选句子到指定收藏句库");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(button);
        break;
    }
    return tip;
}

void CListMainView::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 4: {
        if (m_listView->childCount() == 0) {
            QMessageBox::warning(this, GBK("提示"), GBK("请先指定删除的句库"), GBK("确定"));
            return;
        }
        QListViewItem *item = m_listView->currentItem();
        if (item) {
            if (QMessageBox::warning(this, GBK("删除"), GBK("删除该句库？"), GBK("确定"), GBK("取消")) == 0) {
                int row = m_listView->itemPos(item) / 22;
                m_listView->deleteOneRecord(item);
                m_listView->listRecord(0, 0);
                if (row == m_listView->childCount())
                    row--;
                if (row < 0)
                    return;
                QListViewItemIterator it(m_listView);
                it += row;
                m_listView->setCurrentItem(it.current());
            }
        }
        break;
    }
    case 5: {
        if (m_listView->childCount() == 0) {
            QMessageBox::warning(this, GBK("提示"), GBK("请先创建句库后再重命名"), GBK("确定"));
            return;
        }
        CReName rename(m_listView->currentItem()->text(0), m_listView, 1, this, "renamefavour");
        rename.showMaximized();
        rename.exec(TRUE);
        QListViewItem *item = m_listView->currentItem();
        int row = m_listView->itemPos(item) / 22;
        m_listView->listRecord(0, 0);
        QListViewItemIterator it(m_listView);
        it += row;
        m_listView->setCurrentItem(it.current());
        break;
    }
    case 6: {
        QListViewItem *item = m_listView->currentItem();
        int row = m_listView->itemPos(item) / 22;
        CReName rename("", m_listView, 0, this, "newfavour");
        rename.showMaximized();
        rename.exec(TRUE);
        m_listView->listRecord(0, 0);
        QListViewItemIterator it(m_listView);
        it += row;
        m_listView->setCurrentItem(it.current());
        break;
    }
    case 7:
        clickOpen();
        break;
    case 8: {
        if (m_listView->childCount() == 0) {
            QMessageBox::warning(this, GBK("提示"), GBK("请先指定保存的句库"), GBK("确定"));
            return;
        }
        if (m_sentences.length() == 0) {
            QMessageBox::warning(this, GBK("提示"), GBK("请选择所要保存的句子！"), GBK("确定"));
        } else {
            QString old = m_listView->currentItem()->text(1);
            if (compareSentence(m_sentences, old)) {
                m_rename = new CReName(m_sentences, m_listView, 1, this);
                if (m_rename == 0)
                    printf("m_rename constructed Failed!~~\n");
                if (m_rename->GetDiskFreeSize("/mnt/UsrDisk") <= 0x100000) {
                    QMessageBox::warning(this, GBK("提示"), GBK("存储空间不足！"), GBK("确定"));
                } else {
                    SentenceSave *save = new SentenceSave(m_sentences, m_listView, this, "sentencesave");
                    save->exec();
                }
            } else {
                QMessageBox::warning(this, GBK("提示"), GBK("句子请不要重复保存！"), GBK("确定"));
            }
        }
        break;
    }
    default:
        break;
    }
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}
