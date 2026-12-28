#include <unistd.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qregexp.h>
#include <qtimer.h>
#include <nk2pimdo.h>
#include "NK2BKAMEdit.h"
#include "NK2BKAMPic.h"
#include "NK2BKAboutMe.h"
#include "NK2BoKe.h"
#include "petextedit.h"

NK2BKAboutMe::NK2BKAboutMe(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    QValueList<PimRecordCell> record = ReadRecordData();
    QString pic = record[0].getValue();
    m_pic = new NK2BKAMPic(pic, this);
    m_pic->setFixedWidth(82);
    m_edit = new NK2BKAMEdit(record, this);
#ifdef NOAH_HOST_RESIZE
    m_edit->setMinimumWidth(236);
#else
    m_edit->setFixedWidth(236);
#endif
    m_line = new QLabel(this);
    m_line->setFixedWidth(2);
    m_layout = new QHBoxLayout(0, 0, 0);
#ifdef NOAH_HOST_RESIZE
#else
    m_layout->setAlignment(AlignLeft);
#endif
    m_layout->addWidget(m_pic);
    m_layout->addWidget(m_line);
    m_layout->addWidget(m_edit);
    m_mainLayout = new QVBoxLayout(this, 0, 0);
    m_mainLayout->addLayout(m_layout);
    connect(m_edit, SIGNAL(aboutMeChanged()), this, SLOT(saveAboutMe()));
    m_saved = new QMessageBox(tr("提示"), tr("保存成功"), QMessageBox::Information,
                              QMessageBox::Yes | QMessageBox::Default, 0, 0, this);
    m_saved->setButtonText(QMessageBox::Yes, tr("确定"));
    m_saved->hide();
}

void NK2BKAboutMe::toDealwithAboutMe()
{
    if (m_pic->edited() || m_edit->pimEdited()) {
        m_pic->setEdited(FALSE);
        m_edit->savePimRecord();
        QMessageBox box(tr("提示"), tr("'关于我'已更改,是否保存?"), QMessageBox::Information,
                        QMessageBox::Yes | QMessageBox::Default, QMessageBox::No | QMessageBox::Escape, 0, this);
        box.setButtonText(QMessageBox::Yes, tr("是"));
        box.setButtonText(QMessageBox::No, tr("否"));
        if (box.exec() == QMessageBox::Yes)
            saveAboutMe();
    }
}

void NK2BKAboutMe::saveAboutMe()
{
    m_pic->setEdited(FALSE);
    QValueList<PimRecordCell> record = m_edit->get_PimRecord();
    QString pic = m_pic->getAMPicDir();
    record[0] = PimRecordCell(record[0].getType(), record[0].getName(), pic);
    QValueList<int> list = getRecordNoList();
    bool ok;
    if (list.count() == 0)
        ok = SaveBKAMRecord(-1, record);
    else
        ok = SaveBKAMRecord(list[0], record);
    m_ImageAM.save(tr(BOKE_HEAD), "BMP");
    if (ok) {
        m_saved->show();
        QTimer::singleShot(1500, this, SLOT(NK2BKsavePic()));
        m_saved->exec();
    }
}

QValueList<PimRecordCell> NK2BKAboutMe::ReadRecordData()
{
    QValueList<PimRecordCell> record;
    QValueList<int> list = getRecordNoList();
    if (list.count() == 0)
        record = NK2BKAMEdit::initRecordData();
    else {
        QStringList data = getCurRecordData(list[0]);
        record.append(PimRecordCell(PimName, tr(BKAMName[0].latin1()), data[0]));
        record.append(PimRecordCell(PimName, tr(BKAMName[1].latin1()), data[1]));
        record.append(PimRecordCell(PimRec, tr(BKAMName[2].latin1()), data[2]));
        record.append(PimRecordCell(PimDate, tr(BKAMName[3].latin1()), data[3]));
        record.append(PimRecordCell(PimCombo, tr(BKAMName[4].latin1()), data[4]));
        record.append(PimRecordCell(PimCombo, tr(BKAMName[5].latin1()), data[5]));
        record.append(PimRecordCell(PimText, tr(BKAMName[6].latin1()), data[6]));
    }
    return record;
}

QStringList NK2BKAboutMe::getCurRecordData(unsigned long id)
{
    QStringList list;
    char **table;
    int rows, columns;
    char *sql = sqlite3_mprintf("SELECT * FROM %q WHERE OID=%u;", BKAM_TABLE, (unsigned int)id);
    int r = sqlite3_get_table(ptDBHandle, sql, &table, &rows, &columns, 0);
#ifndef __mips__
    // vendor bug: without such a record the table ends before these entries
    if (r == SQLITE_OK && rows < 1) {
        for (int i = 0; i < 7; i++)
            list.append("");
    } else
#endif
    if (r == SQLITE_OK) {
        for (int i = 0; i < 7; i++)
            list << QString::fromUtf8(table[columns + i]);
    }
    sqlite3_free(sql);
    sqlite3_free_table(table);
    QString date = list[3];
    if (!date.isEmpty() || date.find('/') > 0) {
        date.replace(QRegExp("/"), "-");
        list[3] = date;
    }
    return list;
}

QValueList<int> NK2BKAboutMe::getRecordNoList()
{
    QValueList<int> list;
    char **table;
    int rows, columns;
    char *sql = sqlite3_mprintf("SELECT OID FROM %q;", BKAM_TABLE);
    int r = sqlite3_get_table(ptDBHandle, sql, &table, &rows, &columns, 0);
    if (r != SQLITE_OK)
        QMessageBox::information(0, tr("read"), tr("read error !"), QMessageBox::Yes);
    else {
        for (int i = 1; i <= rows; i++)
            list.append(QString::fromUtf8(table[i]).toInt());
    }
    sqlite3_free(sql);
    sqlite3_free_table(table);
    return list;
}

// id < 0: a new record.
bool NK2BKAboutMe::SaveBKAMRecord(long id, QValueList<PimRecordCell> &record)
{
    if (PimDiskIsFull()) {
#ifdef __mips__
        // vendor bug: VACUUM takes no table (3.3 ignores the name, 3.15 and later refuse it)
        char *sql = sqlite3_mprintf("VACUUM %q;", BKAM_TABLE);
#else
        char *sql = sqlite3_mprintf("VACUUM;");
#endif
        int r = sqlite3_exec(ptDBHandle, sql, 0, 0, 0);
        sqlite3_free(sql);
        if (r != SQLITE_OK) {
            showDBErrorMessage(r);
            return FALSE;
        }
#ifndef NOAH_NO_SYNC
        sync();
#endif
        if (PimDiskIsFull()) {
            showDBErrorMessage(SQLITE_FULL);
            return FALSE;
        }
    }
    char *sql;
    if (id >= 0)
        sql = sqlite3_mprintf("UPDATE %q SET %q='%q',%q='%q',%q='%q',%q='%q',%q='%q',%q='%q',%q='%q' WHERE OID=%u;",
                              BKAM_TABLE,
                              "AMFD1", record[0].getValue().utf8().data(), "AMFD2", record[1].getValue().utf8().data(),
                              "AMFD3", record[2].getValue().utf8().data(), "AMFD4", record[3].getValue().utf8().data(),
                              "AMFD5", record[4].getValue().utf8().data(), "AMFD6", record[5].getValue().utf8().data(),
                              "AMFD7", record[6].getValue().utf8().data(), (unsigned int)id);
    else
        sql = sqlite3_mprintf("INSERT INTO %q VALUES('%q','%q','%q','%q','%q','%q','%q');", BKAM_TABLE,
                              record[0].getValue().utf8().data(), record[1].getValue().utf8().data(),
                              record[2].getValue().utf8().data(), record[3].getValue().utf8().data(),
                              record[4].getValue().utf8().data(), record[5].getValue().utf8().data(),
                              record[6].getValue().utf8().data());
    int r = sqlite3_exec(ptDBHandle, sql, 0, 0, 0);
    sqlite3_free(sql);
    if (r != SQLITE_OK) {
        showDBErrorMessage(r);
        return FALSE;
    }
#ifndef NOAH_NO_SYNC
    sync();
#endif
    return TRUE;
}

void NK2BKAboutMe::showDBErrorMessage(long error)
{
    QString text = NK2BoKe::getDBErrorMessage(error);
    if (!text.isEmpty()) {
        QMessageBox box(tr("提示"), text, QMessageBox::Information, QMessageBox::Default, 0, 0, this);
        box.move(60, 60);
        QTimer::singleShot(3000, &box, SLOT(close()));
        box.exec();
    }
}

NK2BKAboutMe::~NK2BKAboutMe()
{
    if (m_layout) {
        delete m_layout;
        m_layout = 0;
    }
}

void NK2BKAboutMe::NK2BKsavePic()
{
    m_ImageFP = m_ImageAM;
    emit aboutMeChanged();
    m_saved->hide();
}
