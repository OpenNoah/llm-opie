#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include <qregexp.h>
#include <qheader.h>
#include <qpe/qpeapplication.h>
#include <nk2pimdo.h>
#include <qimage.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <string>               // not needed; with it the compiler makes the same code as the vendor's
#include "NK2Card.h"
#include <qdialog.h>            // not needed; with it the compiler makes the same code as the vendor's
#include "NK2CardListView.h"
#include <qfileinfo.h>
#include <stdlib.h>
#include "NK2CardEditor.h"
#include "NK2CardScanRec.h"
#include <qlabel.h>
#include <qmessagebox.h>

NK2CardListView::NK2CardListView(QWidget *parent, const char *name)
    : QListView(parent, name)
{
    setAllColumnsShowFocus(TRUE);
    addColumn(tr("姓名"));
    addColumn(qApp->translate(CARD_TABLE, cardNumbers[i_SaveSetup]));
    addColumn(tr("头像预览"));
    setShowSortIndicator(TRUE);
    setColumnWidthMode(0, Manual);
    setColumnWidthMode(1, Manual);
    setColumnWidthMode(2, Manual);
    setItemMargin(2);
    setHScrollBarMode(AlwaysOff);
    setVScrollBarMode(AlwaysOn);
    m_header = header();
    m_header->setClickEnabled(FALSE, 2);
    connect(this, SIGNAL(clicked(QListViewItem *)), this, SLOT(ToNK2CardScanRecord(QListViewItem *)));
    connect(this, SIGNAL(returnPressed(QListViewItem *)), this, SLOT(ToNK2CardScanRecord(QListViewItem *)));
    m_deleting = new QLabel(tr(" 删除中..."), this);
    m_deleting->setFixedSize(80, 30);
    m_deleting->setFrameStyle(QFrame::WinPanel | QFrame::Raised);
    m_deleting->move(100, 60);
    m_deleting->hide();
}

// The record is deleted in a copy of the database, which also works on a full disk.
void NK2CardListView::NK2PimDelRecForFull()
{
#ifndef __mips__
    // vendor bug: a second deletion within a second finds an empty list
    if (!currentItem()) {
        m_deleting->hide();
        return;
    }
#endif
#ifdef NOAH_HOST_PORT           // the card chosen a second ago, not the one marked now
    unsigned long id = m_deleteId;
#else
    unsigned long id = currentItem()->text(3).toUInt();
#endif
    sqlite3_close(ptDBHandle);
    NK2PimDelRecInRam(CARD_DB, CARD_TABLE, id);
    sqlite3_open(NOAH_PATH_C(CARD_DB), &ptDBHandle);
    if (m_deleting)
        m_deleting->hide();
    emit DataBaseChaged();
}

void NK2CardListView::NK2CardDelCurRec()
{
    if (childCount() == 0)
        return;
#ifdef NOAH_HOST_PORT           // a second one within the second took the next card, or none: a crash
    if (!m_deleting->isHidden() || !currentItem())
        return;
    m_deleteId = currentItem()->text(3).toUInt();
#endif
    m_deleting->show();
    QTimer::singleShot(1000, this, SLOT(NK2PimDelRecForFull()));
}

void NK2CardListView::clickCardScanRecord()
{
    ToNK2CardScanRecord(currentItem());
}

// The field that belongs to each of cardNumbers.
static const int numberFields[CARD_NUMBERS] = { 2, 3, 4, 5, 6, 7 };
void NK2CardListView::DealWithScanRecKey(int key)
{
    switch (key) {
    case NK2CardScanRec::New:
        NK2CardNewRecord();
        break;
    case NK2CardScanRec::Amend:
        NK2CardAmendCurRec();
        break;
    case NK2CardScanRec::Delete:
        NK2CardDelCurRec();
        break;
    }
}

NK2CardListView::~NK2CardListView()
{
}

QValueList<PimRecordCell> NK2CardListView::initRecordData()
{
    QValueList<PimRecordCell> record;
    QStringList kinds;
    for (int i = 1; i < CARD_KINDS; i++)
        kinds.append(qApp->translate(CARD_TABLE, cardKinds[i]));
    QString kind = kinds[0];
    record.append(PimRecordCell(PimCombo, cardIcons[0], kind, kinds));
    record.append(PimRecordCell(PimName, cardIcons[1], ""));
    record.append(PimRecordCell(PimMobile, cardIcons[2], ""));
    record.append(PimRecordCell(PimHomeTel, cardIcons[3], ""));
    record.append(PimRecordCell(PimQQ, cardIcons[4], ""));
    record.append(PimRecordCell(PimEmail, cardIcons[5], ""));
    record.append(PimRecordCell(PimBlog, cardIcons[6], ""));
    record.append(PimRecordCell(PimMSN, cardIcons[7], ""));
    record.append(PimRecordCell(PimDate, cardIcons[8], ""));
    record.append(PimRecordCell(PimPicture, cardIcons[9], ""));
    record.append(PimRecordCell(PimAddress, cardIcons[10], ""));
    record.append(PimRecordCell(PimRemark, cardIcons[11], ""));
    return record;
}

void NK2CardListView::showOneRecordTitle(unsigned long id)
{
    QStringList data = getCurRecordData(id);
    QListViewItem *item = new QListViewItem(this);
    item->setText(0, data[1]);
    item->setText(1, data[numberFields[i_SaveSetup]]);
    if (!data[9].isEmpty()) {
        QFileInfo info(data[9]);
        if (!info.exists()) {
            item->setText(2, " ");
        } else {
            QImage image(data[9]);
            image = image.smoothScale(32, 24);
            QPixmap pixmap(32, 24);
            pixmap.convertFromImage(image);
            item->setPixmap(2, pixmap);
        }
    }
    item->setText(3, QString::number(id));
}

void NK2CardListView::NK2CardNewRecord()
{
    QValueList<PimRecordCell> record = initRecordData();
    NK2CardEditor dlg(record, parentWidget(), 0, TRUE);
    dlg.showMaximized();
    dlg.setCaption(tr("添加"));
    dlg.exec(FALSE);
    if (dlg.result() == QDialog::Accepted) {
        QValueList<PimRecordCell> edited = dlg.get_PimRecord();
        SaveCardRecord(-1, edited);
        emit DataBaseChaged();
    }
}

void NK2CardListView::NK2CardListShow(const QValueList<int> &list)
{
    uint n = list.count();
    clear();
    if (n == 0)
        return;
    for (uint i = 0; i < n; i++)
        showOneRecordTitle(list[i]);
    setCurrentItem(firstChild());
}

// The twelve columns of a record.
QStringList NK2CardListView::getCurRecordData(unsigned long id)
{
    QStringList list;
    char **table;
    int rows, columns;
    char *sql = sqlite3_mprintf("SELECT * FROM %q WHERE OID=%u;", CARD_TABLE, (unsigned int)id);
    int r = sqlite3_get_table(ptDBHandle, sql, &table, &rows, &columns, 0);
#ifndef __mips__
    // vendor bug: without such a record the table ends before these entries
    if (r == SQLITE_OK && rows < 1) {
        for (int i = 0; i < CARD_FIELDS; i++)
            list.append("");
    } else
#endif
    if (r == SQLITE_OK) {
        for (int i = 0; i < CARD_FIELDS; i++)
            list.append(QString::fromUtf8(table[columns + i]));
    }
    sqlite3_free(sql);
    sqlite3_free_table(table);
    QString date = list[8];
    if (!date.isEmpty() || date.find('/') > 0) {
        date.replace(QRegExp("/"), "-");
        list[8] = date;
    }
    return list;
}

void NK2CardListView::ToNK2CardScanRecord(QListViewItem *item)
{
    if (item) {
        unsigned long id = item->text(3).toUInt();
        QStringList data = getCurRecordData(id);
        NK2CardScanRec dlg(data, parentWidget(), 0, TRUE);
        dlg.showMaximized();
        dlg.setCaption(tr("浏览名片"));
        connect(&dlg, SIGNAL(NK2CardScanRecKey(int)), this, SLOT(DealWithScanRecKey(int)));
        dlg.exec(FALSE);
    }
}

// id < 0: a new record.
void NK2CardListView::SaveCardRecord(long id, QValueList<PimRecordCell> &record)
{
    if (!PimDiskIsFull()) {
        char *sql;
        if (id >= 0)
            sql = sqlite3_mprintf("UPDATE %q SET %q='%q',%q='%q',%q='%q',%q='%q',\t\t\t\t\t\t%q='%q',%q='%q',%q='%q',%q='%q',\t\t\t\t\t\t%q='%q',%q='%q',%q='%q',%q='%q' WHERE OID=%u;",
                                  CARD_TABLE,
                                  COL_KIND, record[0].getValue().utf8().data(),
                                  COL_NAME, record[1].getValue().utf8().data(),
                                  COL_MOBILE, record[2].getValue().utf8().data(),
                                  COL_HOMETEL, record[3].getValue().utf8().data(),
                                  COL_QQ, record[4].getValue().utf8().data(),
                                  COL_EMAIL, record[5].getValue().utf8().data(),
                                  COL_BLOG, record[6].getValue().utf8().data(),
                                  COL_MSN, record[7].getValue().utf8().data(),
                                  COL_BIRTHDAY, record[8].getValue().utf8().data(),
                                  COL_PICTURE, record[9].getValue().utf8().data(),
                                  COL_ADDRESS, record[10].getValue().utf8().data(),
                                  COL_REMARK, record[11].getValue().utf8().data(), (unsigned int)id);
        else
            sql = sqlite3_mprintf("INSERT INTO %q VALUES('%q','%q','%q','%q',\t\t\t\t\t\t\t\t\t'%q','%q','%q','%q',\t\t\t\t\t\t\t\t\t'%q','%q','%q','%q');",
                                  CARD_TABLE,
                                  record[0].getValue().utf8().data(),
                                  record[1].getValue().utf8().data(),
                                  record[2].getValue().utf8().data(),
                                  record[3].getValue().utf8().data(),
                                  record[4].getValue().utf8().data(),
                                  record[5].getValue().utf8().data(),
                                  record[6].getValue().utf8().data(),
                                  record[7].getValue().utf8().data(),
                                  record[8].getValue().utf8().data(),
                                  record[9].getValue().utf8().data(),
                                  record[10].getValue().utf8().data(),
                                  record[11].getValue().utf8().data());
        int r = sqlite3_exec(ptDBHandle, sql, 0, 0, 0);
        sqlite3_free(sql);
        if (r != SQLITE_OK)
            showDBErrorMessage(r);
#ifndef NOAH_HOST_PORT          // sqlite has written it
        else
            system(" cat /proc/jz/ssfdc ");     // makes the driver write its buffers
#endif
    } else {
        showDBErrorMessage(SQLITE_FULL);
    }
}

void NK2CardListView::NK2CardAmendCurRec()
{
    if (childCount() == 0)
        return;
    unsigned long id = currentItem()->text(3).toUInt();
    QValueList<PimRecordCell> record = ReadRecordData(id);
    NK2CardEditor dlg(record, parentWidget(), 0, TRUE);
    dlg.showMaximized();
    dlg.setCaption(tr("修改"));
    dlg.exec(FALSE);
    if (dlg.result() == QDialog::Accepted) {
        QValueList<PimRecordCell> edited = dlg.get_PimRecord();
        SaveCardRecord(id, edited);
        emit DataBaseChaged();
    }
}

QValueList<PimRecordCell> NK2CardListView::ReadRecordData(unsigned long id)
{
    QValueList<PimRecordCell> record;
    QStringList data = getCurRecordData(id);
    QStringList kinds;
    for (int i = 1; i < CARD_KINDS; i++)
        kinds.append(qApp->translate(CARD_TABLE, cardKinds[i]));
    record.append(PimRecordCell(PimCombo, cardIcons[0], data[0], kinds));
    record.append(PimRecordCell(PimName, cardIcons[1], data[1]));
    record.append(PimRecordCell(PimMobile, cardIcons[2], data[2]));
    record.append(PimRecordCell(PimHomeTel, cardIcons[3], data[3]));
    record.append(PimRecordCell(PimQQ, cardIcons[4], data[4]));
    record.append(PimRecordCell(PimEmail, cardIcons[5], data[5]));
    record.append(PimRecordCell(PimBlog, cardIcons[6], data[6]));
    record.append(PimRecordCell(PimMSN, cardIcons[7], data[7]));
    record.append(PimRecordCell(PimDate, cardIcons[8], data[8]));
    record.append(PimRecordCell(PimPicture, cardIcons[9], data[9]));
    record.append(PimRecordCell(PimAddress, cardIcons[10], data[10]));
    record.append(PimRecordCell(PimRemark, cardIcons[11], data[11]));
    return record;
}

void NK2CardListView::showDBErrorMessage(long error)
{
    QString text = NK2Card::getDBErrorMessage(error);
    if (!text.isEmpty()) {
        QMessageBox box(tr("提示"), text, QMessageBox::Information, QMessageBox::Default, 0, 0, this);
        box.move(60, 60);
        QTimer::singleShot(3000, &box, SLOT(close()));
        box.exec();
    }
}

void NK2CardListView::resizeEvent(QResizeEvent *e)
{
    if (!e)
        return;
    QListView::resizeEvent(e);
    int w = width() - 164;
    setColumnWidth(0, 72);
    setColumnWidth(1, w);
    setColumnWidth(2, 72);
}
