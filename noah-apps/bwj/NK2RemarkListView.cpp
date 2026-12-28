#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include <iostream>
#include <unistd.h>
#include <qlabel.h>
#include <qmessagebox.h>
#include <qregexp.h>
#include <qtimer.h>
#include <nk2pimdo.h>
#include "NK2Remark.h"
#include "NK2RemarkEditor.h"
#include "NK2RemarkListView.h"
#include "NK2ScanRec.h"
#include <datesetup.h>          // not needed; with it the compiler makes the same code as the vendor's

NK2RemarkListView::NK2RemarkListView(QWidget *parent, const char *name)
    : QListView(parent, name)
{
    setAllColumnsShowFocus(TRUE);
    addColumn(tr("修改日期"));
    addColumn(tr("主题"));
    setShowSortIndicator(TRUE);
    setColumnWidthMode(0, Manual);
    setColumnWidthMode(1, Manual);
    setHScrollBarMode(AlwaysOff);
    setVScrollBarMode(AlwaysOn);
    setSorting(0, FALSE);
    connect(this, SIGNAL(clicked(QListViewItem *)), this, SLOT(NK2RemarkScanRec( QListViewItem *)));
    connect(this, SIGNAL(returnPressed(QListViewItem *)), this, SLOT(NK2RemarkScanRec( QListViewItem *)));
    m_deleting = new QLabel(tr(" 删除中..."), this);
    m_deleting->setFixedSize(80, 30);
    m_deleting->setFrameStyle(QFrame::WinPanel | QFrame::Raised);
    m_deleting->move(100, 60);
    m_deleting->hide();
}

NK2RemarkListView::~NK2RemarkListView()
{
}

void NK2RemarkListView::resizeEvent(QResizeEvent *e)
{
    if (!e)
        return;
    QListView::resizeEvent(e);
    int w = width() / 3;
    setColumnWidth(0, w);
    setColumnWidth(1, width() - w - 20);
}

void NK2RemarkListView::NK2RemarkListShow(const QValueList<int> &list)
{
    uint n = list.count();
    clear();
    if (n == 0)
        return;
    for (uint i = 0; i < n; i++)
        showOneRecordTitle(list[i]);
    setCurrentItem(firstChild());
}

void NK2RemarkListView::showOneRecordTitle(unsigned long id)
{
    QStringList data = getCurRecordData(id);
    QListViewItem *item = new QListViewItem(this);
    item->setText(0, data[0]);
    item->setText(1, data[1]);
    item->setText(2, QString::number(id));
}

// Date, subject and text of a record.
QStringList NK2RemarkListView::getCurRecordData(unsigned long id)
{
    QStringList list;
    char **table;
    int rows, columns;
    char *sql = sqlite3_mprintf("SELECT * FROM %q WHERE OID=%u;", REMARK_TABLE, (unsigned int)id);
    int r = sqlite3_get_table(ptDBHandle, sql, &table, &rows, &columns, 0);
#ifndef __mips__
    // vendor bug: without such a record the table ends before these entries
    if (r == SQLITE_OK && rows < 1) {
        list.append("");
        list.append("");
        list.append("");
    } else
#endif
    if (r == SQLITE_OK) {
        list.append(QString::fromUtf8(table[columns]));
        list.append(QString::fromUtf8(table[columns + 1]));
        list.append(QString::fromUtf8(table[columns + 2]));
    }
    sqlite3_free(sql);
    sqlite3_free_table(table);
    QString date = list[0];
    if (!date.isEmpty() || date.find('/') > 0) {
        date.replace(QRegExp("/"), "-");
        list[0] = date;
    }
    return list;
}

QValueList<PimRecordCell> NK2RemarkListView::initRecordData()
{
    QValueList<PimRecordCell> record;
    record.append(PimRecordCell(PimDate, tr("日期: "), ""));
    record.append(PimRecordCell(PimName, tr("主题: "), ""));
    record.append(PimRecordCell(PimText, tr("内容: "), ""));
    return record;
}

QValueList<PimRecordCell> NK2RemarkListView::ReadRecordData(unsigned long id)
{
    QValueList<PimRecordCell> record;
    QStringList data = getCurRecordData(id);
    record.append(PimRecordCell(PimDate, tr("日期: "), data[0]));
    record.append(PimRecordCell(PimName, tr("主题: "), data[1]));
    record.append(PimRecordCell(PimText, tr("内容: "), data[2]));
    return record;
}

// id < 0: a new record.
void NK2RemarkListView::SaveRemarkRecord(long id, QValueList<PimRecordCell> &record)
{
    if (!PimDiskIsFull()) {
        char *sql;
        if (id >= 0)
            sql = sqlite3_mprintf("UPDATE %q SET %q='%q',%q='%q',%q='%q' WHERE OID=%u", REMARK_TABLE,
                                  "日期", record[0].getValue().utf8().data(),
                                  "主题", record[1].getValue().utf8().data(),
                                  "内容", record[2].getValue().utf8().data(), (unsigned int)id);
        else
            sql = sqlite3_mprintf("INSERT INTO %q VALUES('%q','%q','%q');", REMARK_TABLE,
                                  record[0].getValue().utf8().data(),
                                  record[1].getValue().utf8().data(),
                                  record[2].getValue().utf8().data());
        int r = sqlite3_exec(ptDBHandle, sql, 0, 0, 0);
        sqlite3_free(sql);
        if (r != SQLITE_OK)
            showDBErrorMessage(r);
#ifndef NOAH_NO_SYNC
        else
            sync();
#endif
    } else {
        showDBErrorMessage(SQLITE_FULL);
    }
}

void NK2RemarkListView::NK2RemarkNewRecord()
{
    QValueList<PimRecordCell> record = initRecordData();
    NK2RemarkEditor dlg(record, parentWidget(), 0, TRUE);
    dlg.showMaximized();
    dlg.setCaption(tr("添加"));
    dlg.exec(FALSE);
    if (dlg.result() == QDialog::Accepted) {
        QValueList<PimRecordCell> edited = dlg.get_PimRecord();
        SaveRemarkRecord(-1, edited);
        emit DataBaseChaged();
    }
}

void NK2RemarkListView::NK2RemarkAmendCurRec()
{
    if (childCount() == 0)
        return;
    unsigned long id = currentItem()->text(2).toUInt();
    QValueList<PimRecordCell> record = ReadRecordData(id);
    NK2RemarkEditor dlg(record, parentWidget(), 0, TRUE);
    dlg.showMaximized();
    dlg.setCaption(tr("修改"));
    dlg.exec(FALSE);
    if (dlg.result() == QDialog::Accepted) {
        QValueList<PimRecordCell> edited = dlg.get_PimRecord();
        SaveRemarkRecord(id, edited);
        emit DataBaseChaged();
    }
}

void NK2RemarkListView::NK2RemarkDelCurRec()
{
    if (childCount() == 0)
        return;
#ifdef NOAH_HOST_PORT           // a second one within the second took the next note, or none: a crash
    if (!m_deleting->isHidden() || !currentItem())
        return;
    m_deleteId = currentItem()->text(2).toUInt();
#endif
    m_deleting->show();
    QTimer::singleShot(1000, this, SLOT(NK2PimDelRecForFull()));
}

// The record is deleted in a copy of the database, which also works on a full disk.
void NK2RemarkListView::NK2PimDelRecForFull()
{
#ifndef __mips__
    // vendor bug: a second deletion within a second finds an empty list
    if (!currentItem()) {
        m_deleting->hide();
        return;
    }
#endif
#ifdef NOAH_HOST_PORT           // the note chosen a second ago, not the one marked now
    unsigned long id = m_deleteId;
#else
    unsigned long id = currentItem()->text(2).toUInt();
#endif
    sqlite3_close(ptDBHandle);
    NK2PimDelRecInRam(REMARK_DB, REMARK_TABLE, id);
    sqlite3_open(NOAH_PATH_C(REMARK_DB), &ptDBHandle);
    if (m_deleting)
        m_deleting->hide();
    emit DataBaseChaged();
}

void NK2RemarkListView::NK2RemarkScanRec(QListViewItem *item)
{
    if (item) {
        unsigned long id = item->text(2).toUInt();
        QStringList data = getCurRecordData(id);
        NK2ScanRec dlg(data, parentWidget(), 0, TRUE);
        dlg.showMaximized();
        dlg.setCaption(tr("浏览备忘"));
        connect(&dlg, SIGNAL(NK2ScanRecKey(int)), this, SLOT(DealWithScanRecKey(int)));
        dlg.exec(FALSE);
    }
}

void NK2RemarkListView::DealWithScanRecKey(int key)
{
    switch (key) {
    case NK2ScanRec::New:
        NK2RemarkNewRecord();
        break;
    case NK2ScanRec::Amend:
        NK2RemarkAmendCurRec();
        break;
    case NK2ScanRec::Delete:
        NK2RemarkDelCurRec();
        break;
    }
}

void NK2RemarkListView::showDBErrorMessage(long error)
{
    QString text = NK2Remark::getDBErrorMessage(error);
    if (!text.isEmpty()) {
        QMessageBox box(tr("提示"), text, QMessageBox::Information, QMessageBox::Default, 0, 0, this);
        box.move(60, 60);
        QTimer::singleShot(3000, &box, SLOT(close()));
        box.exec();
    }
}
