#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include <qpopupmenu.h>
#include <stdlib.h>
#include <qfile.h>
#include <qheader.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlistview.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qregexp.h>
#include <qtimer.h>
#include <nk2pimdo.h>
#include "NK2BKDiary.h"
#include "NK2BoKe.h"
#include "NK2BoKeEditor.h"
#include "nkbbutton.h"
void NK2BKDiary::toNK2BoKeDealWithRecord(QListViewItem *item, const QPoint &, int column)
{
    qDebug("to NK2BoKeDealWithRecord");
    qDebug("i_Col = %d", column);
    if (!item)
        return;
    if (column == 0)
        toNK2BoKeScanRecord(item);
    else if (column == 2)
        to_DelRecord(item);
}

void NK2BKDiary::toNK2BoKeScanRecord(QListViewItem *item)
{
    if (item)
        NK2BoKeAmendRecord(item);
}

void NK2BKDiary::NK2BoKeAmendRecord(QListViewItem *item)
{
    if (item) {
        unsigned long id = item->text(3).toUInt();
        QValueList<PimRecordCell> record = ReadRecordData(id);
        NK2BoKeEditor dlg(record, this, 0, TRUE, 0, TRUE);
        dlg.move(0, 0);
        dlg.showMaximized();
        dlg.exec(FALSE);
        if (dlg.result() == QDialog::Accepted) {
            QValueList<PimRecordCell> edited = dlg.get_PimRecord();
            dlg.SaveBoKeRecord(id, edited);
            emit DataBaseChaged();
            m_list->setFocus();
        }
    }
}

void NK2BKDiary::toNK2BoKeNewRecord()
{
    QValueList<PimRecordCell> record;
    NK2BoKeEditor dlg(record, this, 0, TRUE, 0, TRUE);
    dlg.move(0, 0);
    dlg.showMaximized();
    dlg.exec(FALSE);
    if (dlg.result() == QDialog::Accepted) {
        QValueList<PimRecordCell> edited = dlg.get_PimRecord();
        dlg.SaveBoKeRecord(-1, edited);
        emit DataBaseChaged();
        m_list->setFocus();
    }
}

// The record is deleted in a copy of the database, which also works on a full disk.
void NK2BKDiary::NK2PimDelRecForFull()
{
#ifndef __mips__
    // vendor bug: a second deletion within a second finds an item that is gone
#ifndef NOAH_HOST_PORT
    if (!m_delItem)
        return;
#endif
#endif
#ifdef NOAH_HOST_PORT
    const unsigned long id = m_deleteId;
#else
    unsigned long id = m_delItem->text(3).toUInt();
#endif
    QStringList data = getCurRecordData(id);
    QString record = data[4];
    if (!record.isEmpty())
        QFile::remove(record);
    sqlite3_close(ptDBHandle);
    NK2PimDelRecInRam(BOKE_DB, BOKE_TABLE, id);
    sqlite3_open(NOAH_PATH_C(BOKE_DB), &ptDBHandle);
#ifndef __mips__
    m_delItem = 0;
#endif
    if (m_deleting)
        m_deleting->hide();
    emit DataBaseChaged();
    m_list->setFocus();
}

QValueList<PimRecordCell> NK2BKDiary::ReadRecordData(unsigned long id)
{
    QValueList<PimRecordCell> record;
    QStringList data = getCurRecordData(id);
    record.append(PimRecordCell(BKDirayField[0], tr(BKDirayName[0].latin1()), data[0]));
    QStringList weather;
    weather << tr("晴天") << tr("阴天") << tr("雨天") << tr("雪天") << tr("大风");
    record.append(PimRecordCell(BKDirayField[1], tr(BKDirayName[1].latin1()), data[1], weather));
    record.append(PimRecordCell(BKDirayField[2], tr(BKDirayName[2].latin1()), data[2]));
    record.append(PimRecordCell(BKDirayField[3], tr(BKDirayName[3].latin1()), data[3]));
    record.append(PimRecordCell(BKDirayField[4], tr(BKDirayName[4].latin1()), data[4]));
    return record;
}


NK2BKDiary::NK2BKDiary(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    creatChildWidget();
    listAllRecord();
    connect(m_writeBtn, SIGNAL(clicked()), this, SLOT(toNK2BoKeNewRecord()));
    connect(m_list, SIGNAL(returnPressed( QListViewItem * )), this, SLOT(toNK2BoKeScanRecord(QListViewItem *)));
    connect(m_list, SIGNAL(clicked(QListViewItem *, const QPoint &, int)),
            this, SLOT(toNK2BoKeDealWithRecord(QListViewItem *, const QPoint &, int )));
    connect(this, SIGNAL(DataBaseChaged()), this, SLOT(listAllRecord()));
    m_deleting = new QLabel(tr(" 删除中..."), this);
    m_deleting->setFixedSize(80, 30);
    m_deleting->setFrameStyle(QFrame::WinPanel | QFrame::Raised);
    m_deleting->move(100, 60);
    m_deleting->hide();
}

void NK2BKDiary::listAllRecord()
{
    QValueList<int> list = getRecordNoList();
    m_list->clear();
    if (list.count() != 0) {
        NK2BoKeListShow(list);
        m_list->setCurrentItem(m_list->firstChild());
        m_list->setSelected(m_list->firstChild(), TRUE);
    }
    update();
}

void NK2BKDiary::NK2BoKeListShow(const QValueList<int> &list)
{
    uint n = list.count();
    m_list->clear();
    if (n == 0)
        return;
    for (uint i = 0; i < n; i++)
        showOneRecordTitle(list[i]);
    m_list->setCurrentItem(m_list->firstChild());
}

void NK2BKDiary::showOneRecordTitle(unsigned long id)
{
    QStringList data = getCurRecordData(id);
    QListViewItem *item = new QListViewItem(m_list);
    item->setText(0, data[2]);
    item->setText(1, data[0]);
    item->setPixmap(2, QPixmap(BOKE_PIC + "delete.png"));
    item->setText(2, tr("删除"));
    item->setText(3, QString::number(id));
}

// Date, weather, title, text and recording of a page.
QStringList NK2BKDiary::getCurRecordData(unsigned long id)
{
    QStringList list;
    char **table;
    int rows, columns;
    char *sql = sqlite3_mprintf("SELECT * FROM %q WHERE OID=%u;", BOKE_TABLE, (unsigned int)id);
    int r = sqlite3_get_table(ptDBHandle, sql, &table, &rows, &columns, 0);
#ifndef __mips__
    // vendor bug: without such a record the table ends before these entries
    if (r == SQLITE_OK && rows < 1) {
        for (int i = 0; i < 5; i++)
            list.append("");
    } else
#endif
    if (r == SQLITE_OK) {
        for (int i = 0; i < 5; i++)
            list << QString::fromUtf8(table[columns + i]);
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

void NK2BKDiary::creatChildWidget()
{
    m_title = new QLabel(" " + tr("日志列表"), this);
    m_title->setFixedHeight(21);
    m_title->setBackgroundPixmap(QPixmap(BOKE_PIC2 + "bg_2_2.png"));
    m_writeBtn = new NKBButton(BOKE_PIC + "wrting.png", BOKE_PIC + "wrting_clk.png", BOKE_PIC + "wrting.png",
                               "   " + tr("写日志"), m_title);
    m_writeBtn->setFocusPolicy(NoFocus);
    m_writeBtn->setFixedSize(71, 19);
    m_writeBtn->setBackgroundPixmap(*m_title->backgroundPixmap());
    m_writeBtn->setBackgroundOrigin(ParentOrigin);
    m_writeBtn->setTextColor(QColor(52, 97, 197));
    m_titleLayout = new QHBoxLayout(m_title);
    m_titleLayout->setAlignment(AlignRight);
    m_titleLayout->addWidget(m_writeBtn);

    m_list = new QListView(this);
    m_list->addColumn(tr("标题"));
    m_list->addColumn(tr("发布日期"));
    m_list->addColumn("");
    m_list->setShowSortIndicator(TRUE);
    m_list->setColumnWidthMode(0, QListView::Manual);
    m_list->setColumnWidthMode(1, QListView::Manual);
    m_list->setColumnWidthMode(2, QListView::Manual);
    m_list->setColumnAlignment(1, AlignCenter);
    m_list->setColumnAlignment(2, AlignCenter);
    m_list->setHScrollBarMode(QScrollView::AlwaysOff);
    m_list->setVScrollBarMode(QScrollView::AlwaysOn);
    m_list->setSorting(1, FALSE);
    m_header = m_list->header();
    m_header->setClickEnabled(FALSE, 2);
    m_layout = new QVBoxLayout(this, 0, 0);
#ifdef NOAH_HOST_RESIZE
#else
    m_layout->setAlignment(AlignTop);
#endif
    m_layout->addWidget(m_title);
    m_layout->addWidget(m_list);
    QPalette pal;
    pal.setColor(QColorGroup::Foreground, QColor(52, 99, 199));
    m_title->setPalette(pal);
}

void NK2BKDiary::to_DelRecord(QListViewItem *item)
{
    if (item) {
        QMessageBox box(tr("删除"), tr("要删除记录吗？"), QMessageBox::Warning, QMessageBox::Yes,
                        QMessageBox::No | QMessageBox::Default | QMessageBox::Escape, 0, this);
        box.setButtonText(QMessageBox::Yes, tr("是"));
        box.setButtonText(QMessageBox::No, tr("否"));
        if (box.exec() == QMessageBox::Yes)
            NK2DelRecord(item);
    }
}

QValueList<int> NK2BKDiary::getRecordNoList()
{
    QValueList<int> list;
    char **table;
    int rows, columns;
    char *sql = sqlite3_mprintf("SELECT OID FROM %q;", BOKE_TABLE);
    int r = sqlite3_get_table(ptDBHandle, sql, &table, &rows, &columns, 0);
    if (r != SQLITE_OK) {
        QString text = NK2BoKe::getDBErrorMessage(r);
        if (!text.isEmpty()) {
            QMessageBox box(tr("提示"), text, QMessageBox::Information, QMessageBox::Default, 0, 0);
            box.move(60, 60);
            QTimer::singleShot(3000, &box, SLOT(close()));
            box.exec();
        }
    } else {
        for (int i = 1; i <= rows; i++)
            list.append(QString::fromUtf8(table[i]).toInt());
    }
    sqlite3_free(sql);
    sqlite3_free_table(table);
    return list;
}

NK2BKDiary::~NK2BKDiary()
{
}

void NK2BKDiary::resizeEvent(QResizeEvent *e)
{
    if (!e)
        return;
    QWidget::resizeEvent(e);
    int w = m_list->width() - 20;
    int w1 = w / 4 + 10;
    int w2 = w / 6;
    m_list->setColumnWidth(0, w - w1 - w2);
    m_list->setColumnWidth(1, w1);
    m_list->setColumnWidth(2, w2);
#ifdef NOAH_HOST_RESIZE
    m_deleting->move((width() - 120) / 2, 60);
#endif
}

void NK2BKDiary::NK2DelRecord(QListViewItem *item)
{
    if (m_list->childCount() == 0)
        return;
#ifdef NOAH_HOST_PORT           // one at a time, and by its number: the list may be made anew meanwhile
    if (!m_deleting->isHidden())
        return;
    m_deleteId = item->text(3).toUInt();
#endif
    m_deleting->show();
    m_delItem = item;
    QTimer::singleShot(1000, this, SLOT(NK2PimDelRecForFull()));
}

// Not called.
void NK2BKDiary::showDBErrorMessage(long error)
{
    QString text = NK2BoKe::getDBErrorMessage(error);
    if (!text.isEmpty()) {
        QMessageBox box(tr("提示"), text, QMessageBox::Information, QMessageBox::Default, 0, 0, this);
        box.move(60, 60);
        QTimer::singleShot(3000, &box, SLOT(close()));
        box.exec();
    }
}
