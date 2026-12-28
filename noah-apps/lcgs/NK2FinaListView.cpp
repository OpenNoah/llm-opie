#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include <qlabel.h>
#include <nk2pimdo.h>
#include "NK2ScanRec.h"
#include <qregexp.h>
#include "NK2Fina.h"
#include <qheader.h>
#include <qtimer.h>
#include "NK2FinaEditor.h"
#include <unistd.h>
#include <qmessagebox.h>
#include <iostream>
#include "NK2FinaListView.h"

NK2FinaListView::NK2FinaListView(QWidget *parent, const char *name)
    : QListView(parent, name)
{
    m_ascending = TRUE;
    setAllColumnsShowFocus(TRUE);
    addColumn(tr("日期"));
    addColumn(tr("类型"));
    addColumn(tr("金额"));
    addColumn("");
    setShowSortIndicator(TRUE);
    setColumnWidthMode(0, Manual);
    setColumnWidthMode(1, Manual);
    setColumnWidthMode(2, Manual);
    setColumnWidthMode(3, Manual);
    setColumnAlignment(1, AlignCenter);
    setHScrollBarMode(AlwaysOff);
    setVScrollBarMode(AlwaysOn);
    setSorting(0, FALSE);
    m_header = header();
    connect(m_header, SIGNAL(clicked(int )), this, SLOT(toSort(int )));
    connect(this, SIGNAL(clicked(QListViewItem *)), this, SLOT(NK2FinaScanRec(QListViewItem *)));
    connect(this, SIGNAL(returnPressed(QListViewItem *)), this, SLOT(NK2FinaScanRec(QListViewItem *)));
    m_deleting = new QLabel(tr(" 删除中..."), this);
    m_deleting->setFixedSize(80, 30);
    m_deleting->setFrameStyle(QFrame::WinPanel | QFrame::Raised);
    m_deleting->move(100, 60);
    m_deleting->hide();
}

NK2FinaListView::~NK2FinaListView()
{
}

// Kind, date, sum and text of a record.
QStringList NK2FinaListView::getCurRecordData(unsigned long id)
{
    QStringList list;
    char **table;
    int rows, columns;
    char *sql = sqlite3_mprintf("SELECT * FROM %q WHERE OID=%u;", FINA_TABLE, (unsigned int)id);
    int r = sqlite3_get_table(ptDBHandle, sql, &table, &rows, &columns, 0);
#ifndef __mips__
    // vendor bug: without such a record the table ends before these entries
    if (r == SQLITE_OK && rows < 1) {
        for (int i = 0; i < 4; i++)
            list.append("");
    } else
#endif
    if (r == SQLITE_OK) {
        for (int i = 0; i < 4; i++)
            list.append(QString::fromUtf8(table[columns + i]));
    }
    sqlite3_free(sql);
    sqlite3_free_table(table);
    QString date = list[1];
    if (!date.isEmpty() || date.find('/') > 0) {
        date.replace(QRegExp("/"), "-");
        list[1] = date;
    }
    return list;
}

// The record is deleted in a copy of the database, which also works on a full disk.
void NK2FinaListView::NK2PimDelRecForFull()
{
#ifndef __mips__
    // vendor bug: a second deletion within a second finds an empty list
    if (!currentItem()) {
        m_deleting->hide();
        return;
    }
#endif
#ifdef NOAH_HOST_PORT           // the record chosen a second ago, not the one marked now
    unsigned long id = m_deleteId;
#else
    unsigned long id = currentItem()->text(4).toUInt();
#endif
    sqlite3_close(ptDBHandle);
    NK2PimDelRecInRam(FINA_DB, FINA_TABLE, id);
    sqlite3_open(NOAH_PATH_C(FINA_DB), &ptDBHandle);
    if (m_deleting)
        m_deleting->hide();
    emit DataBaseChaged();
}

void NK2FinaListView::NK2FinaScanRec(QListViewItem *item)
{
    if (item) {
        unsigned long id = item->text(4).toUInt();
        QStringList data = getCurRecordData(id);
        NK2ScanRec dlg(data, parentWidget(), 0, TRUE);
        dlg.showMaximized();
        dlg.setCaption(tr("浏览理财"));
        connect(&dlg, SIGNAL(NK2ScanRecKey(int)), this, SLOT(DealWithScanRecKey(int)));
        dlg.exec(FALSE);
    }
}

// The sum with zeros in front: 12 characters.
QString NK2FinaListView::formatSumStringForSort(QString sum)
{
    QString text("");
    QString number;
    bool ok = FALSE;
    double value = sum.toDouble(&ok);
    if (ok) {
        number = QString::number(value, 'f', 2);
        QString zeros("");
#ifdef NOAH_HOST_PORT           // 12 digits, a point and two more can be typed: such sums came out of order
        int missing = 15 - number.length();
        if (missing > 0)
#else
        int missing = 12 - number.length();
        if (missing != 0)
#endif
            zeros.fill('0', missing);
        text = zeros + number;
    }
    return text;
}

void NK2FinaListView::showDBErrorMessage(long error)
{
    QString text = NK2Fina::getDBErrorMessage(error);
    if (!text.isEmpty()) {
        QMessageBox box(tr("提示"), text, QMessageBox::Information, QMessageBox::Default, 0, 0, this);
        box.move(60, 60);
        QTimer::singleShot(3000, &box, SLOT(close()));
        box.exec();
    }
}

void NK2FinaListView::NK2FinaDelCurRec()
{
    if (childCount() == 0)
        return;
#ifdef NOAH_HOST_PORT           // a second one within the second took the next record, or none: a crash
    if (!m_deleting->isHidden() || !currentItem())
        return;
    m_deleteId = currentItem()->text(4).toUInt();
#endif
    m_deleting->show();
    QTimer::singleShot(1000, this, SLOT(NK2PimDelRecForFull()));
}

// A click on the head of the sums: they are sorted by the hidden column.
void NK2FinaListView::toSort(int section)
{
    if (section == 2) {
        if (m_ascending)
            m_ascending = FALSE;
        else
            m_ascending = TRUE;
        setSorting(3, m_ascending);
        m_header->setSortIndicator(2, m_ascending);
    }
}

void NK2FinaListView::DealWithScanRecKey(int key)
{
    switch (key) {
    case NK2ScanRec::New:
        NK2FinaNewRecord();
        break;
    case NK2ScanRec::Amend:
        NK2FinaAmendCurRec();
        break;
    case NK2ScanRec::Delete:
        NK2FinaDelCurRec();
        break;
    }
}

void NK2FinaListView::NK2FinaAmendCurRec()
{
    if (childCount() == 0)
        return;
    unsigned long id = currentItem()->text(4).toUInt();
    QValueList<PimRecordCell> record = ReadRecordData(id);
    NK2FinaEditor dlg(record, parentWidget(), 0, TRUE);
    dlg.showMaximized();
    dlg.setCaption(tr("修改"));
    dlg.exec(FALSE);
    if (dlg.result() == QDialog::Accepted) {
        QValueList<PimRecordCell> edited = dlg.get_PimRecord();
        SaveFinaRecord(id, edited);
        emit DataBaseChaged();
    }
}

// id < 0: a new record.
void NK2FinaListView::SaveFinaRecord(long id, QValueList<PimRecordCell> &record)
{
    if (!PimDiskIsFull()) {
        char *sql;
        if (id >= 0)
            sql = sqlite3_mprintf("UPDATE %q SET %q='%q',%q='%q',%q='%q',%q='%q' WHERE OID=%u;", FINA_TABLE,
                                  "类型", record[0].getValue().utf8().data(),
                                  "日期", record[1].getValue().utf8().data(),
                                  "金额", record[2].getValue().utf8().data(),
                                  "描述", record[3].getValue().utf8().data(), (unsigned int)id);
        else
            sql = sqlite3_mprintf("INSERT INTO %q VALUES('%q','%q','%q','%q');", FINA_TABLE,
                                  record[0].getValue().utf8().data(),
                                  record[1].getValue().utf8().data(),
                                  record[2].getValue().utf8().data(),
                                  record[3].getValue().utf8().data());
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

void NK2FinaListView::NK2FinaListShow(const QValueList<int> list)
{
    uint n = list.count();
    clear();
    if (n == 0)
        return;
    for (uint i = 0; i < n; i++)
        showOneRecordTitle(list[i]);
    setCurrentItem(firstChild());
}

void NK2FinaListView::resizeEvent(QResizeEvent *e)
{
    if (!e)
        return;
    QListView::resizeEvent(e);
    int w = width() / 4;
    setColumnWidth(0, w);
    setColumnWidth(1, w);
    setColumnWidth(2, width() - w * 2 - 20);
    setColumnWidth(3, 0);
}

QValueList<PimRecordCell> NK2FinaListView::initRecordData()
{
    QValueList<PimRecordCell> record;
    QStringList kinds;
    kinds << tr("收入") << tr("支出");
    QString kind = kinds[0];
    record.append(PimRecordCell(PimCombo, tr("类型: "), kind, kinds));
    record.append(PimRecordCell(PimDate, tr("日期: "), ""));
    record.append(PimRecordCell(PimSum, tr("金额: "), ""));
    record.append(PimRecordCell(PimText, tr("描述: "), ""));
    return record;
}

void NK2FinaListView::NK2FinaNewRecord()
{
    QValueList<PimRecordCell> record = initRecordData();
    NK2FinaEditor dlg(record, parentWidget(), 0, TRUE);
    dlg.showMaximized();
    dlg.setCaption(tr("添加"));
    dlg.exec(FALSE);
    if (dlg.result() == QDialog::Accepted) {
        QValueList<PimRecordCell> edited = dlg.get_PimRecord();
        SaveFinaRecord(-1, edited);
        emit DataBaseChaged();
    }
}

QValueList<PimRecordCell> NK2FinaListView::ReadRecordData(unsigned long id)
{
    QValueList<PimRecordCell> record;
    QStringList data = getCurRecordData(id);
    QStringList kinds;
    kinds << tr("收入") << tr("支出");
    record.append(PimRecordCell(PimCombo, tr("类型: "), data[0], kinds));
    record.append(PimRecordCell(PimDate, tr("日期: "), data[1]));
    record.append(PimRecordCell(PimSum, tr("金额: "), data[2]));
    record.append(PimRecordCell(PimText, tr("描述: "), data[3]));
    return record;
}

void NK2FinaListView::showOneRecordTitle(unsigned long id)
{
    QStringList data = getCurRecordData(id);
    QListViewItem *item = new QListViewItem(this);
    item->setText(1, data[0]);
    item->setText(0, data[1]);
    item->setText(2, data[2]);
    QString sum = formatSumStringForSort(data[2]);
    item->setText(3, sum);
    item->setText(4, QString::number(id));
}
