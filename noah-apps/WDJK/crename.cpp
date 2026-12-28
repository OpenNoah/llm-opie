#include <qpe/qpeapplication.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/vfs.h>
#include "sqlitedecl.h"
#include "jzsx.h"
#include "crename.h"
#include "wdjkglobal.h"

#define GBK(s) QTextCodec::codecForName("GBK")->toUnicode(s)

CReName::CReName(QString title, CListView *listView, int kind, QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, WType_TopLevel, TRUE)
{
    setCaption(tr("句子搜学"));
    setBackgroundPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "renameback.png"));
    SetCustomButtons(1);
    setFixedSize(320, 194);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    m_kind = kind;
    m_pListView = new CListView(this);          // lost with the next line but one (vendor)
    m_pListView->hide();
    m_pListView = listView;
    m_title = title;
    m_pLineEdit = new QLineEdit(this);
    if (title.length() == 0)
        m_pLineEdit->setText("");
    else
        m_pLineEdit->setText(title);
    m_pLineEdit->setGeometry(16, 39, 222, 28);
    m_pButton = new QPushButton(GBK("确定"), this);
    m_pButton->setGeometry(248, 42, 55, 23);
    if (kind != 0)
        connect(m_pButton, SIGNAL(clicked()), this, SLOT(clickMakeSure()));
    else
        connect(m_pButton, SIGNAL(clicked()), this, SLOT(clickMakeSurenew()));
}

CReName::~CReName()
{
}

int CReName::getNumber()
{
    return m_kind;
}

unsigned long CReName::GetDiskFreeSize(const char *path)
{
    struct statfs st;
#ifdef NOAH_HOST_PORT
    if (statfs(NOAH_PATH_C(path), &st) != 0)
#else
    sync();
    system("cat /proc/jz/ssfdc");
    if (statfs(path, &st) != 0)
#endif
        return 0;
#ifdef NOAH_HOST_PORT
    const unsigned long long size = (unsigned long long)st.f_bsize * st.f_bavail;
    return size > 0x7fffffff ? 0x7fffffff : size;
#else
    return st.f_bsize * st.f_bfree;
#endif
}

void CReName::keyPressEvent(QKeyEvent *e)
{
    int key = e->key();
    if (key == Key_Return || key == Key_Enter) {
        if (getNumber() != 0)
            clickMakeSure();
        else
            clickMakeSurenew();
    } else {
        QDialog::keyPressEvent(e);
    }
}

void CReName::clickMakeSurenew()
{
    if (GetDiskFreeSize("/mnt/UsrDisk") <= 0x100000) {
        QMessageBox::warning(this, GBK("提示"), GBK("存储空间不足！"), GBK("确定"));
        return;
    }
    int count = m_pListView->childCount();
    if (count != 0) {
        QListViewItemIterator it(m_pListView);
        if (m_pLineEdit->text().compare(it.current()->text(0)) == 0) {
            QMessageBox::warning(this, GBK("提示"), GBK("句库名字重复！"), GBK("确定"));
            return;
        }
        for (int i = 0; i < count - 1; i++) {
            it += 1;
            if (m_pLineEdit->text().compare(it.current()->text(0)) == 0) {
                QMessageBox::warning(this, GBK("提示"), GBK("句库名字重复！"), GBK("确定"));
                return;
            }
        }
    }
    if (m_pLineEdit->text().length() == 0) {
        QMessageBox::warning(this, GBK("提示"), GBK("输入不能为空！"), GBK("确定"));
        return;
    }
    if (sqlite3_open(JZSX_DB, &m_db) != 0)
        return;
    char *sql = sqlite3_mprintf("insert into %q values('%q','%q');", JZSX_TABLE,
                                (const char *)m_pLineEdit->text().utf8(), "");
    if (sqlite3_exec(m_db, sql, 0, 0, 0) != 0)
        QMessageBox::warning(this, GBK("添加"), GBK("添加错误！"), GBK("确定"));
    sqlite3_free(sql);
    sqlite3_close(m_db);
    QListViewItem *item = new QListViewItem(m_pListView);
    item->setText(0, m_pLineEdit->text());
    m_pListView->insertItem(item);
    close();
}

void CReName::clickMakeSure()
{
    if (GetDiskFreeSize("/mnt/UsrDisk") <= 0x100000) {
        QMessageBox::warning(this, GBK("提示"), GBK("存储空间不足！"), GBK("确定"));
    } else {
        QListViewItem *item = m_pListView->currentItem();
        int count = m_pListView->childCount();
        if (count != 0) {
            QListViewItemIterator it(m_pListView);
            if (m_pLineEdit->text().compare(it.current()->text(0)) == 0) {
                QMessageBox::warning(this, GBK("提示"), GBK("句库名字重复！"), GBK("确定"));
                return;
            }
            for (int i = 0; i < count - 1; i++) {
                it += 1;
                if (m_pLineEdit->text().compare(it.current()->text(0)) == 0) {
                    QMessageBox::warning(this, GBK("提示"), GBK("句库名字重复！"), GBK("确定"));
                    return;
                }
            }
        }
        if (sqlite3_open(JZSX_DB, &m_db) != 0)
            return;
        char *sql = sqlite3_mprintf("update %q set %q='%q' where rowid=%u", JZSX_TABLE, JZSX_TITLE,
                                    (const char *)m_pLineEdit->text().utf8(), item->text(2).toInt());
        if (sqlite3_exec(m_db, sql, 0, 0, 0) != 0)
            QMessageBox::warning(this, GBK("重命名"), GBK("重命名错误！"), GBK("确定"));
        sqlite3_free(sql);
        sqlite3_close(m_db);
    }
    m_pListView->currentItem()->setText(0, m_pLineEdit->text());
    close();
}
