#include <iostream>
#include <stdlib.h>
#include <qfont.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include "NK2Remark.h"
#include "NK2RemarkFind.h"
#include "NK2RemarkFResult.h"
#include "NK2RemarkListView.h"

#define PICTURE(name) (QString(getenv("OPIEDIR")) + "/pics/np1000/pimimages/" + name)

NK2RemarkFind::NK2RemarkFind(QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    clearWFlags(WStyle_Minimize);
    setFont(QFont("noah", 16));
    qt_vendor_reserved = TRUE;
    setName("NK2RemarkFind");
    SetCustomButtons(1);
    setBackgroundPixmap(QPixmap(PICTURE("findpic.png")));
    m_label = new QLabel(this);
    m_label->setGeometry(62, 44, 213, 24);
    m_label->setAlignment(AlignLeft);
    m_label->setText(tr("请输入关键字："));
    m_label->setBackgroundOrigin(ParentOrigin);
    m_label->setBackgroundPixmap(QPixmap(PICTURE("findpic.png")));
    m_edit = new QLineEdit(this);
    m_edit->setMaxLength(50);
    m_edit->setDefInputMethods(0x3fff, 8);
    m_edit->setGeometry(62, 74, 213, 24);
    m_edit->setFrame(FALSE);
    m_edit->setFocus();
    creat_Connect();
}

NK2RemarkFind::~NK2RemarkFind()
{
}

void NK2RemarkFind::creat_Connect()
{
    connect(m_edit, SIGNAL(returnPressed()), this, SLOT(to_FindRecord()));
}

void NK2RemarkFind::slots_DataBaseChaged()
{
    emit DataBaseChaged();
}

QString NK2RemarkFind::getRecordAllData(long id)
{
    QString s;
    QStringList data;
    data = NK2RemarkListView::getCurRecordData(id);
    QString date = tr("日期: ") + data[0];
    QString subject = tr("主题: ") + data[1];
    QString text = tr("内容: ") + data[2];
    return s = date + subject + text;
}

// Goes through the numbers 1..count, not through the numbers in the table: once a note
// has been deleted, others are not found, and the missing ones are looked at instead.
void NK2RemarkFind::to_FindRecord()
{
    QString key = m_edit->text();
    if (!key.isEmpty()) {
        char **table;
        int rows, columns;
        char *sql = sqlite3_mprintf("SELECT OID FROM %q;", REMARK_TABLE);
        int r = sqlite3_get_table(ptDBHandle, sql, &table, &rows, &columns, 0);
        if (r != SQLITE_OK) {
            QString text = NK2Remark::getDBErrorMessage(r);
            if (!text.isEmpty()) {
                QMessageBox box(tr("提示"), text, QMessageBox::Information, QMessageBox::Default, 0, 0, this);
                box.setFixedSize(120, 80);
                box.move(100, 40);
                QTimer::singleShot(3000, &box, SLOT(close()));
                box.exec();
            }
        }
#ifdef NOAH_HOST_PORT
        QValueList<int> ids;    // the notes' own numbers: 1..rows misses some after a deletion
        for (int row = 1; r == SQLITE_OK && row <= rows; row++)
            ids.append(QString(table[row]).toInt());
#endif
        sqlite3_free(sql);
        sqlite3_free_table(table);
        QValueList<int> list;
#ifdef NOAH_HOST_PORT
        for (QValueList<int>::Iterator it = ids.begin(); it != ids.end(); ++it) {
            const long i = *it;
#else
        for (long i = 1; i <= rows; i++) {
#endif
            QString s = getRecordAllData(i);
            if (s.find(key) != -1)
                list.append(i);
        }
        if (list.count() != 0) {
            NK2RemarkFResult dlg(list, this, 0, TRUE);
            dlg.setCaption(tr("搜索结果"));
            dlg.showMaximized();
            connect(&dlg, SIGNAL(DataBaseChaged()), this, SLOT(slots_DataBaseChaged()));
            dlg.exec(FALSE);
        } else {
            m_notFound = new QPushButton(tr("没找到！"), this);
            m_notFound->adjustSize();
            m_notFound->move(102, 74);
            m_notFound->show();
            QTimer::singleShot(1000, this, SLOT(to_Close()));
        }
    }
}

void NK2RemarkFind::to_Close()
{
#ifndef __mips__
    // vendor bug: two searches within a second start two timers, the second one finds no button
    if (!m_notFound)
        return;
#endif
    m_notFound->close();
    if (m_notFound) {
        delete m_notFound;
        m_notFound = 0;
    }
    m_edit->setFocus();
}

void NK2RemarkFind::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        to_FindRecord();
        break;
    }
}

QString NK2RemarkFind::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("搜索");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

#define ICON(name) (QString(getenv("OPIEDIR")) + "/pics/np1000/pimimages/titleicon/" + name)

QImage NK2RemarkFind::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QImage image;
    bool pressed = (state & 1) && (state & 2);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        image = QImage(pressed ? ICON("search_clk.png") : ICON("search.png"));
        break;
    }
    return image;
}
