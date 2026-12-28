// CRubricListWindow: the lists of the favourite and of the wrongly answered questions (libqview.so).
#include "crubriclistwindow.h"

#include <stdio.h>

#include <qaccel.h>
#include <qapplication.h>
#include <qfile.h>
#include <qheader.h>
#include <qlayout.h>
#include <qlist.h>
#include <qmessagebox.h>
#include <qregexp.h>
#include <sqlite3.h>

#include <config.h>
#include <global.h>
#include <qcopenvelope_qws.h>
#include <qpeapplication.h>

#include "../libprecise/precise.h"
#include "clistview.h"
#include "clistviewitem.h"
#include "cmsgwindow.h"
#include "creviewrubricwindow.h"
#include "qview.h"
#include "qvreadzip.h"
#include "qvwaitdialog.h"

#define TITLE_VIEW      ((WindowDecorationInterface::Button)4)
#define TITLE_DELETE    ((WindowDecorationInterface::Button)5)
#define TITLE_DELETEALL ((WindowDecorationInterface::Button)6)

// A pack in the list of packs
struct CPackage
{
    QString file;
    TPackageInfoCfg cfg;        // 4
};

void CRubricListWindow::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_VIEW:
        slot_view();
        break;
    case TITLE_DELETE:
        slot_delete();
        break;
    case TITLE_DELETEALL:
        slot_deleteall();
        break;
    default:
        break;
    }
}

void CRubricListWindow::slot_delete()
{
    CListViewItem *item = (CListViewItem *)list->firstChild();
    if (!item) {
        CMsgWindow w(QObject::tr("无任何记录可删除"), 2000, this);
        w.show();
        w.exec();
        return;
    }
    QVWaitDialog *wait = NULL;
    bool asked = false;
    int count = 0;
    while (item) {
        if (item->isOn()) {
            if (!asked) {
                QMessageBox box(tr("删除确认"), tr("确定要删除所选择的记录吗？"), QMessageBox::Warning,
                                QMessageBox::Yes, QMessageBox::No | QMessageBox::Default | QMessageBox::Escape, 0);
                if (box.exec() != QMessageBox::Yes)
                    return;
                wait = new QVWaitDialog("", this, "WaitDlg");
                wait->start();
                qApp->processEvents();
                asked = true;
            }
            sqlite3 *db;
            int r = sqlite3_open((QV_DATAPATH + "favorite.dat").local8Bit(), &db);
            count++;
            if (r == 0) {
                char **result;
                int rows, cols;
                char *error;
                QString sql = "delete from " + table + QString(" where pkgid = \"%1\" and qid = %2 ;").arg(item->item.packId).arg(item->item.id);
                if (sqlite3_get_table(db, sql.latin1(), &result, &rows, &cols, &error) == 0) {
#ifndef __mips__
                    sqlite3_free_table(result);
                    sqlite3_close(db);
#endif
                    // RE: vendor: here the table of the result is not freed and the data base stays open
                    CListViewItem *next = (CListViewItem *)item->nextSibling();
                    list->takeItem(item);
                    item = next;
                    continue;
                }
                sqlite3_free(error);
                sqlite3_free_table(result);
                sqlite3_close(db);
            }
        }
        item = (CListViewItem *)item->nextSibling();
    }
    if (wait) {
        wait->stop();
        delete wait;
    }
    if (count == 0) {
        CMsgWindow w(QObject::tr("未选择任何记录"), 2000, this);
        w.show();
        w.exec();
    }
}

CRubricListWindow::CRubricListWindow(QString t, QWidget *parent, const char *name)
    : VMQDialog(parent, name), table(t)
{
    QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
    Global::hideInputMethod();
    clearWFlags(WStyle_Minimize);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    initUI();
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Escape), this, SLOT(close()));
}

void CRubricListWindow::initUI()
{
    SetCustomButtons(3);
    createDataBase();
    list = new CListView(this);
    list->setGeometry(0, 0, 320, 240);
    list->header()->setMovingEnabled(false);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(list);
    list->setItemMargin(4);
    connect(list, SIGNAL(signal_EnterPress(QListViewItem *)), this, SLOT(slot_view()));
    connect(list, SIGNAL(signal_DelPress(QListViewItem *)), this, SLOT(slot_delete()));
    list->addColumn(tr("科目"));
    list->addColumn(tr("年级"));
    list->addColumn(tr("日期"));
    list->addColumn(tr("内容"));
    list->setAllColumnsShowFocus(true);
    list->setHScrollBarMode(QScrollView::AlwaysOff);
    list->setColumnWidth(0, 70);
    list->setColumnWidth(1, 70);
    list->setColumnWidth(2, 72);
    list->setColumnWidthMode(0, QListView::Manual);
    list->setColumnWidthMode(1, QListView::Manual);
    list->setColumnWidthMode(2, QListView::Manual);
}

void CRubricListWindow::createDataBase()
{
    if (QFile::exists(QV_DATAPATH + "favorite.dat"))
        return;
    unsigned long space = GetDiskFreeSize("/mnt/UsrDisk/");
    if (space < 1024 * 1024 || space == (unsigned long)-1) {
        CMsgWindow w(tr("磁盘剩余空间不足"), 2000);
        w.show();
        w.exec();
        return;
    }
    sqlite3 *db;
    if (sqlite3_open((QV_DATAPATH + "favorite.dat").local8Bit(), &db) == 0) {
        char **result;
        int rows, cols;
        char *error;
        QString sql = "create table favorite(pkgid text, qid text, savedate text, subname text, grade text, content text);";
        if (sqlite3_get_table(db, sql.latin1(), &result, &rows, &cols, &error) != 0)
            sqlite3_free(error);
        sql = "create table review(pkgid text, qid text,  savedate text, subname text, grade text, content text);";
        if (sqlite3_get_table(db, sql.latin1(), &result, &rows, &cols, &error) != 0)
            sqlite3_free(error);
        sqlite3_free_table(result);
    }
    sqlite3_close(db);
}

void CRubricListWindow::slot_deleteall()
{
    if (!list->firstChild()) {
        CMsgWindow w(QObject::tr("无任何记录可删除"), 2000, this);
        w.show();
        w.exec();
        return;
    }
    QMessageBox box(tr("清空确认"), tr("确定要删除所有的记录吗？"), QMessageBox::Warning,
                    QMessageBox::Yes, QMessageBox::No | QMessageBox::Default | QMessageBox::Escape, 0);
    if (box.exec() != QMessageBox::Yes)
        return;
    QVWaitDialog *wait = new QVWaitDialog("", this, "WaitDlg");
    wait->start();
    qApp->processEvents();
    sqlite3 *db;
    if (sqlite3_open((QV_DATAPATH + "favorite.dat").local8Bit(), &db) == 0) {
        char **result;
        int rows, cols;
        char *error;
        QString sql = "delete from " + table + ";";
        if (sqlite3_get_table(db, sql.latin1(), &result, &rows, &cols, &error) != 0)
            sqlite3_free(error);
        else
            list->clear();
        sqlite3_free_table(result);
    }
    sqlite3_close(db);
    wait->stop();
    delete wait;
}

int CRubricListWindow::loadData(const char *sql)
{
    sqlite3 *db;
    if (sqlite3_open((QV_DATAPATH + "favorite.dat").local8Bit(), &db) == 0) {
        char **result;
        int rows, cols;
        char *error;
        if (sqlite3_get_table(db, sql, &result, &rows, &cols, &error) == 0) {
            for (int i = 1; i <= rows; i++) {
                CRubricReviary r(result[i * cols], result[i * cols + 1], result[i * cols + 2], result[i * cols + 3],
                                 result[i * cols + 4], result[i * cols + 5]);
                new CListViewItem(r, list);
            }
        } else
            sqlite3_free(error);
        sqlite3_free_table(result);
    }
    sqlite3_close(db);
    return 0;
}

void CRubricListWindow::slot_view()
{
    QList<CPackage> packages;
    packages.setAutoDelete(true);
    int rows = 0;
    sqlite3 *db;
    int r;
    if (qv_g_QuoterType == 0)
        r = sqlite3_open("/Settings/eask/qpkg.db", &db);
    else
        r = sqlite3_open("/Settings/sdzs/qpkg.db", &db);
    if ( r == 0 ) {
        {
        char **result;
        int cols;
        if (sqlite3_get_table(db, "select name from package;", &result, &rows, &cols, 0) == 0) {
            for (int i = 0; i < rows; i++) {
                CPackage *p = new CPackage;
                p->file = QString::fromUtf8(result[cols + i * cols]);
                CReadZip pack(p->file.local8Bit());
                if (pack.isValid()) {
                    int offset = pack.m_info[0];
                    int size = pack.m_info[1];
                    FILE *f = fopen(p->file.local8Bit(), "rb");
                    if (f) {
                        char buf[2048 + 1];
                        fseek(f, offset, SEEK_SET);
                        int n = fread(buf, 1, size > 2048 ? 2048 : size, f);
                        buf[n] = 0;
                        fclose(f);
                        parseInfoCfg(&p->cfg, buf, n);
                        packages.append(p);
                    } else
                        delete p;
                } else
                    delete p;
            }
        }
        sqlite3_free_table(result);
        sqlite3_close(db);
        }

        QList<CReviewItem> items;
        items.setAutoDelete(true);
        items.clear();
        CListViewItem *item = (CListViewItem *)list->firstChild();
        if (!item) {
            CMsgWindow w(QObject::tr("无任何记录可浏览"), 2000, this);
            w.show();
            w.exec();
            return;
        }
        QString id = QString::null;
        QString file = QString::null;
        while (item) {
            if (item->isOn()) {
                if (id != item->item.packId) {
                    id = item->item.packId;
                    file = QString::null;
                    for (uint i = 0; i < packages.count(); i++) {
                        if (packages.at(i)->cfg.id == item->item.packId) {
                            file = packages.at(i)->file.local8Bit();
                            break;
                        }
                    }
                }
                CReviewItem *q = new CReviewItem;
                q->file = file;
                q->id = item->item.id;
                items.append(q);
            }
            item = (CListViewItem *)item->nextSibling();
        }
        if (items.count() > 0) {
            CReviewRubricWindow w(&items, 0, false, this, "libqview_reviewrubricwindow");
            w.showMaximized();
            w.exec();
            return;
        } else {
            CMsgWindow w(QObject::tr("未选择任何记录"), 2000, this);
            w.show();
            w.exec();
        }
    }
}

QImage CRubricListWindow::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    switch (b) {
    case TITLE_VIEW:
        if ((state & 1) && (state & 2))
            return QImage(nk2_qembed_findData("VIEW_CLK.png"));
        else
            return QImage(nk2_qembed_findData("VIEW_NOR.png"));
    case TITLE_DELETE:
        if ((state & 1) && (state & 2))
            return QImage(nk2_qembed_findData("DELETE_CLK.png"));
        else
            return QImage(nk2_qembed_findData("DELETE_NOR.png"));
    case TITLE_DELETEALL:
        if ((state & 1) && (state & 2))
            return QImage(nk2_qembed_findData("DELETEALL_CLK.png"));
        else
            return QImage(nk2_qembed_findData("DELETEALL_NOR.png"));
    default:
        return NMTitleButtonsInterface::GetButtonImage(b, state);
    }
}

CListViewItem::CListViewItem(CRubricReviary &r, QListView *parent)
    : QCheckListItem(parent, QString::null, CheckBox)
{
    item = r;
    setText(0, QString::fromLocal8Bit(item.subject.latin1()));
    setText(1, QString::fromLocal8Bit(item.grade.latin1()));
    setText(2, QString::fromLocal8Bit(item.date.latin1()));
    setText(3, QString::fromLocal8Bit(item.text.latin1()));
}

QString CListViewItem::convertToPlainText(QString &text, int max)
{
    QString plain;
    uint i = 0;
    int depth = 0;
    for (; (max == -1 || plain.length() < max) && i < text.length(); i++) {
        if (text.at(i) == '<')
            depth++;
        else if (text.at(i) == '>')
            depth--;
        else if (depth == 0)
            plain.append(text.at(i));
    }
    plain.replace(QRegExp("&lt;"), "<");
    plain.replace(QRegExp("&#60;"), "<");
    plain.replace(QRegExp("&gt;"), ">");
    plain.replace(QRegExp("&#62;"), ">");
    plain.replace(QRegExp("&quot;"), "\"");
    plain.replace(QRegExp("&nbsp;"), "");
    plain.replace(QRegExp("&apos;"), "'");
    plain.replace(QRegExp("&#8217;"), "'");
    plain.replace(QRegExp("&#8230;"), "...");
    plain.replace(QRegExp("&amp;"), "&");
    plain.replace(QRegExp("\n"), "");
    return plain;
}

QString qv_formatDate(QString &date)
{
    int year = 0, month = 0, day = 0;
    divideDate(date, year, month, day);
    return qv_formatDate(year, month, day);
}

// The date as the time settings want it
QString qv_formatDate(int year, int month, int day)
{
    QString s;
    Config config("myTimeSetting");
    config.setGroup("formatsetting");
    switch (config.readNumEntry("dateFormat", 0)) {
    case 1:
        s = QString("%1/%2/%3").arg(day).arg(month).arg(year);
        break;
    case 2:
        s = QString("%1/%2/%3").arg(month).arg(day).arg(year);
        break;
    default:
        s = QString("%1/%2/%3").arg(year).arg(month).arg(day);
        break;
    }
    return s;
}

void CRubricListWindow::timerEvent(QTimerEvent *e)
{
    killTimers();
    QVWaitDialog *wait = new QVWaitDialog("", this, "WaitDlg");
    wait->start();
    qApp->processEvents();
    loadData(("select pkgid,qid,savedate,subname,grade,content from " + table + " order by pkgid;").latin1());
    wait->stop();
    delete wait;
    QWidget::timerEvent(e);
}

// "2008-1-31": its numbers
void divideDate(QString &date, int &year, int &month, int &day)
{
    year = 0;
    month = 0;
    day = 0;
    QString s = date;
    int i = s.find('-');
    if (i != -1) {
        year = s.left(i).toInt();
        s = s.right(s.length() - i - 1);
        i = s.find('-');
        if (i != -1) {
            month = s.left(i).toInt();
            day = s.right(s.length() - i - 1).toInt();
        }
    }
}

void CRubricListWindow::showEvent(QShowEvent *e)
{
    startTimer(0);
    QWidget::showEvent(e);
}

void CRubricListWindow::execSQL(sqlite3 *db, const char *sql)
{
    char **result;
    int rows, cols;
    char *error;
    if (sqlite3_get_table(db, sql, &result, &rows, &cols, &error) != 0)
        sqlite3_free(error);
    sqlite3_free_table(result);
}

int CRubricListWindow::GetButtonWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_DELETE:
    case TITLE_DELETEALL:
    case TITLE_VIEW:
        return NMTitleButtonsInterface::GetButtonWidth(b);
    default:
        return NMTitleButtonsInterface::GetButtonWidth(b);
    }
}

int CRubricListWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_DELETE:
    case TITLE_DELETEALL:
    case TITLE_VIEW:
        return 2;
    default:
        return NMTitleButtonsInterface::GetButtonIntervalWidth(b);
    }
}

QString CRubricListWindow::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_VIEW:
        return tr("浏览");
    case TITLE_DELETE:
        return tr("删除");
    case TITLE_DELETEALL:
        return tr("清空");
    default:
        return NMTitleButtonsInterface::GetButtonTip(b);
    }
}
