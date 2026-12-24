#include <stdlib.h>
#include <qimage.h>
#include <qlabel.h>
#include <qcombobox.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include "NK2Card.h"
#include <qpushbutton.h>
#include <qstringlist.h>
#include <qtimer.h>
#include <qfont.h>
#include <qpe/qpeapplication.h>
#include "NK2CardFResult.h"
#include "NK2CardFind.h"

#define PICTURE(name) (QString(getenv("OPIEDIR")) + "/pics/np1000/pimimages/" + name)
NK2CardFind::~NK2CardFind()
{
}

void NK2CardFind::creat_Connect()
{
    connect(m_edit, SIGNAL(returnPressed()), this, SLOT(to_FindRecord()));
}

#define ICON(name) (QString(getenv("OPIEDIR")) + "/pics/np1000/pimimages/titleicon/" + name)

QImage NK2CardFind::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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

NK2CardFind::NK2CardFind(QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    clearWFlags(WStyle_Minimize);
    qt_vendor_reserved = TRUE;
    setName("NK2CardFind");
    SetCustomButtons(1);
    setBackgroundPixmap(QPixmap(PICTURE("findpic.png")));

    m_label = new QLabel(this);
    m_label->setFont(QFont("noah", 16, QFont::Bold));
    m_label->setText(QObject::tr("请输入"));
    m_label->setGeometry(61, 22, 50, 22);
    m_label->setBackgroundOrigin(ParentOrigin);
    m_label->setBackgroundPixmap(*backgroundPixmap());

    m_combo = new QComboBox(FALSE, this);
    QStringList list;
    for (int i = 0; i < CARD_KEYS; i++)
        list.append(qApp->translate(CARD_TABLE, cardKeys[i]));
    m_combo->insertStringList(list);
    m_combo->setGeometry(111, 22, 66, 22);

    m_label2 = new QLabel(this);
    m_label2->setFont(QFont("noah", 16, QFont::Bold));
    m_label2->setText(QObject::tr("关键字："));
    m_label2->setGeometry(179, 22, 64, 22);
    m_label2->setBackgroundOrigin(ParentOrigin);
    m_label2->setBackgroundPixmap(*backgroundPixmap());

    m_edit = new QLineEdit(this);
    m_edit->setBackgroundOrigin(ParentOrigin);
    m_edit->setBackgroundPixmap(*backgroundPixmap());
    m_edit->setDefInputMethods(0x381f, 8);
    m_edit->setMaxLength(100);
    m_edit->setGeometry(61, 73, 214, 25);
    m_edit->setFocus();
    m_notFound = 0;
    creat_Connect();
}

QString NK2CardFind::GetButtonTip(WindowDecorationInterface::Button b)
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

void NK2CardFind::to_FindRecord()
{
    if (m_notFound)
        return;
    QString key = m_edit->text();
    if (key.isEmpty())
        return;
    QValueList<int> list = getFindRecNoList();
    if (list.count() != 0) {
        NK2CardFResult dlg(list, this, 0, TRUE);
        dlg.setCaption(tr("搜索结果"));
        dlg.move(0, 0);
        dlg.showMaximized();
        connect(&dlg, SIGNAL(DataBaseChaged()), this, SLOT(slots_DataBaseChaged()));
        dlg.exec(FALSE);
    } else {
        m_notFound = new QPushButton(tr("没搜到！"), this);
        m_notFound->adjustSize();
        m_notFound->move(101, 73);
        m_notFound->show();
        QTimer::singleShot(1000, this, SLOT(to_Close()));
    }
}

void NK2CardFind::slots_DataBaseChaged()
{
    close();
    emit DataBaseChaged();
}

void NK2CardFind::to_Close()
{
    m_notFound->close();
    if (m_notFound) {
        delete m_notFound;
        m_notFound = 0;
    }
    m_edit->setFocus();
}

// The numbers of the records with the word in the chosen column, or in any.
QValueList<int> NK2CardFind::getFindRecNoList()
{
    QString text = m_edit->text();
    QString key = QString("%") + text + QString("%");
    char *sql;
    char **table;
    int rows, columns;
    int index = m_combo->currentItem();
    if (index == 0)
        sql = sqlite3_mprintf("SELECT OID FROM %q WHERE \t\t\t\t\t%q LIKE '%q' OR %q LIKE '%q' OR %q LIKE '%q' OR %q LIKE '%q' OR \t\t\t\t\t%q LIKE '%q' OR %q LIKE '%q' OR %q LIKE '%q' OR %q LIKE '%q' OR \t\t\t\t\t%q LIKE '%q' OR %q LIKE '%q' OR %q LIKE '%q' OR %q LIKE '%q';",
                              CARD_TABLE,
                              COL_KIND, key.utf8().data(),
                              COL_NAME, key.utf8().data(),
                              COL_MOBILE, key.utf8().data(),
                              COL_HOMETEL, key.utf8().data(),
                              COL_QQ, key.utf8().data(),
                              COL_EMAIL, key.utf8().data(),
                              COL_PICTURE, key.utf8().data(),
                              COL_BLOG, key.utf8().data(),
                              COL_MSN, key.utf8().data(),
                              COL_BIRTHDAY, key.utf8().data(),
                              COL_ADDRESS, key.utf8().data(),
                              COL_REMARK, key.utf8().data());
    else
        sql = sqlite3_mprintf("SELECT OID FROM %q WHERE %q LIKE '%q';", CARD_TABLE, cardKeyColumns[index],
                              key.utf8().data());
    int r = sqlite3_get_table(ptDBHandle, sql, &table, &rows, &columns, 0);
    if (r != SQLITE_OK) {
        QString error = NK2Card::getDBErrorMessage(r);
        if (!error.isEmpty()) {
            QMessageBox box(tr("提示"), error, QMessageBox::Information, QMessageBox::Default, 0, 0, this);
            box.move(60, 60);
            QTimer::singleShot(3000, &box, SLOT(close()));
            box.exec();
        }
    }
    QValueList<int> list;
    for (int i = 1; i <= rows; i++)
        list.append(QString::fromUtf8(table[i]).toInt());
    sqlite3_free(sql);
    sqlite3_free_table(table);
    return list;
}

void NK2CardFind::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        to_FindRecord();
        break;
    }
}
