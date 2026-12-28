#include "NK2BoKe.h"
#include <stdlib.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpixmap.h>
#include "NK2BKAMEdit.h"
#include "NK2BKSelSex.h"
#include "NK2MultiLineEditor.h"
#include "chinesecalendar.h"
#include "nkbbutton.h"
#include "pelineedit.h"
#include "pelineeditdate.h"
#include "petextedit.h"
#include "pewidget.h"

NK2BKAMEdit::NK2BKAMEdit(const QValueList<PimRecordCell> &record, QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    if (record.count() == 0)
        m_record = initRecordData();
    else
        m_record = record;
    m_title = new QLabel(this);
    m_title->setFixedHeight(21);
    m_title->setBackgroundPixmap(QPixmap(BOKE_PIC2 + "bg_2_2.png"));
    m_titleText = new QLabel(tr("我的个人资料"), m_title);
    m_titleText->setFixedHeight(19);
    m_saveBtn = new NKBButton(BOKE_PIC + "bt_1.png", BOKE_PIC + "bt_1_clk.png", BOKE_PIC + "bt_1.png",
                              tr("保存"), m_title);
    m_saveBtn->setFixedSize(45, 19);
    m_titleLayout = new QHBoxLayout(m_title);
    m_titleLayout->setAlignment(AlignLeft);
    m_titleLayout->addSpacing(8);
    m_titleLayout->addWidget(m_titleText);
    m_titleLayout->addSpacing(90);
    m_titleLayout->addWidget(m_saveBtn);
    createEditChildWidget();
    m_layout = new QVBoxLayout(this);
#ifdef NOAH_HOST_RESIZE
#else
    m_layout->setAlignment(AlignTop);
#endif
    m_layout->addWidget(m_title);
    m_layout->addWidget(m_widget);
    QPixmap pixmap(m_titleText->width(), m_titleText->height());
    pixmap.fill(m_title, m_titleText->x(), m_titleText->y());
    m_titleText->setBackgroundPixmap(pixmap);
    QPalette pal;
    pal.setColor(QColorGroup::Foreground, QColor(52, 99, 199));
    m_titleText->setPalette(pal);
    connect(m_saveBtn, SIGNAL(clicked()), this, SLOT(to_SavePimRecord()));
}

void NK2BKAMEdit::to_SavePimRecord()
{
    savePimRecord();
    emit aboutMeChanged();
}

void NK2BKAMEdit::savePimRecord()
{
    m_record[1] = PimRecordCell(m_record[1].getType(), m_record[1].getName(), m_name->text());
    m_name->setEdited(FALSE);
    int sex = m_sex->id(m_sex->selected());
    QString text;
    text = text.setNum(sex);
    m_record[2] = PimRecordCell(m_record[2].getType(), m_record[2].getName(), text);
    m_sex->setEdited(FALSE);
    m_record[3] = PimRecordCell(m_record[3].getType(), m_record[3].getName(), m_date->text());
    m_date->setEdited(FALSE);
    m_record[4] = PimRecordCell(m_record[4].getType(), m_record[4].getName(), m_attrib->text());
    m_record[5] = PimRecordCell(m_record[5].getType(), m_record[5].getName(), m_star->text());
    m_record[6] = PimRecordCell(m_record[6].getType(), m_record[6].getName(), m_text->text());
    m_text->setEdited(FALSE);
}

void NK2BKAMEdit::createEditChildWidget()
{
    m_widget = new PEWidget(this);
    m_grid = new QGridLayout(m_widget, 5, 4, 2, 2);
    m_grid->setAlignment(AlignTop);

    m_nameLabel = new QLabel(m_record[1].getName(), m_widget);
    m_grid->addWidget(m_nameLabel, 0, 0);
    m_name = new PELineEdit(m_widget);
    m_name->setDefInputMethods(0x381f, 8);
    m_name->setFixedHeight(21);
    m_name->setText(m_record[1].getValue());
    m_name->setEdited(FALSE);
    m_grid->addMultiCellWidget(m_name, 0, 0, 1, 3);
    connect(m_name, SIGNAL(PE_ReturnPress(INT32 )), this, SLOT(dealwithKeyPress(INT32 )));
    connect(m_name, SIGNAL(textChanged(const QString &)), this, SLOT(textLen(const QString &)));

    m_sexLabel = new QLabel(m_record[2].getName(), m_widget);
    m_grid->addWidget(m_sexLabel, 1, 0);
    m_sex = new NK2BKSelSex(m_widget);
    m_sex->setFixedHeight(24);
    m_sex->setButton(m_record[2].getValue().toInt());
    m_sex->setEdited(FALSE);
    m_grid->addMultiCellWidget(m_sex, 1, 1, 1, 2);
    connect(m_sex, SIGNAL(PE_ReturnPress(INT32 )), this, SLOT(dealwithKeyPress(INT32 )));

    m_dateLabel = new QLabel(m_record[3].getName(), m_widget);
    m_grid->addWidget(m_dateLabel, 2, 0);
    QString birthday = m_record[3].getValue();
    m_date = new PELineEditDate(birthday, m_widget);
    m_date->setFixedHeight(21);
    m_grid->addMultiCellWidget(m_date, 2, 2, 1, 3);
    connect(m_date, SIGNAL(PE_ReturnPress(INT32 )), this, SLOT(dealwithKeyPress(INT32 )));
    connect(m_date, SIGNAL(setupDate(MyDate &)), this, SLOT(dealwithSetupDate(MyDate &)));

    m_attribLabel = new QLabel(m_record[4].getName(), m_widget);
    m_grid->addWidget(m_attribLabel, 3, 0);
    m_attrib = new QLabel(m_record[4].getValue(), m_widget);
    m_attrib->setFixedHeight(21);
    m_attrib->setFrameStyle(QFrame::WinPanel | QFrame::Sunken);
    m_grid->addWidget(m_attrib, 3, 1);
    m_starLabel = new QLabel(m_record[5].getName(), m_widget);
    m_grid->addWidget(m_starLabel, 3, 2, AlignRight);
    m_star = new QLabel(m_record[5].getValue(), m_widget);
    m_star->setFixedHeight(21);
    m_star->setFrameStyle(QFrame::WinPanel | QFrame::Sunken);
    m_grid->addWidget(m_star, 3, 3);

    m_textLabel = new QLabel(m_record[6].getName(), m_widget);
    m_grid->addWidget(m_textLabel, 4, 0);
    m_text = new PETextEdit(m_widget);
    m_text->setWordWrap(QMultiLineEdit::WidgetWidth);
    m_text->setWrapPolicy(QMultiLineEdit::Anywhere);
    m_text->setText(m_record[6].getValue());
    m_text->setEdited(FALSE);
    m_text->setReadOnly(TRUE);
    m_text->setDefInputMethods(0x381f, 8);
    m_grid->addMultiCellWidget(m_text, 4, 4, 1, 3);
    connect(m_text, SIGNAL(PE_ReturnPress(INT32 )), this, SLOT(dealwithKeyPress(INT32 )));
    connect(m_text, SIGNAL(PE_ReturnPress(const QString & )), this, SLOT(to_MultiLineEdit(const QString & )));

    MyDate date;
    date = date.fromString(m_date->text(), MD_Hyphen);
    dealwithSetupDate(date);
}

QValueList<PimRecordCell> NK2BKAMEdit::initRecordData()
{
    QValueList<PimRecordCell> record;
    MyDate date(QDate::currentDate());
    int year = date.year();
    if (year < 1901)
        date.setYMD(1901, 1, 1);
    else if (year > 2100)
        date.setYMD(2100, 12, 31);
    QString today = date.toString(MD_Hyphen);
    QString pic = BOKE_PIC + "back03.png";
    record.append(PimRecordCell(PimName, tr(BKAMName[0].latin1()), pic));
    record.append(PimRecordCell(PimName, tr(BKAMName[1].latin1()), ""));
    record.append(PimRecordCell(PimRec, tr(BKAMName[2].latin1()), ""));
    record.append(PimRecordCell(PimDate, tr(BKAMName[3].latin1()), today));
    record.append(PimRecordCell(PimCombo, tr(BKAMName[4].latin1()), ""));
    record.append(PimRecordCell(PimCombo, tr(BKAMName[5].latin1()), ""));
    record.append(PimRecordCell(PimText, tr(BKAMName[6].latin1()), ""));
    return record;
}

NK2BKAMEdit::~NK2BKAMEdit()
{
}

void NK2BKAMEdit::to_MultiLineEdit(const QString &text)
{
    NK2MultiLineEditor dlg(text, this, 0, TRUE, 0, TRUE);
    dlg.setCaption(tr("个性签名"));
    dlg.showMaximized();
    dlg.exec(FALSE);
    if (dlg.result() == QDialog::Accepted) {
        m_text->setText(dlg.text());
        m_text->setEdited(TRUE);
    }
}

// Shows the animal of the year and the sign of the zodiac.
void NK2BKAMEdit::dealwithSetupDate(MyDate &date)
{
    qDebug("year = %d", date.year());
    qDebug("month = %d", date.month());
    qDebug("day = %d", date.day());
    int id = getAttribID(date);
    m_attrib->setText(tr(BKAttrib[id].latin1()));
    id = getStarID(date);
    m_star->setText(tr(BKStar[id].latin1()));
}

// The name is cut to 64 pixels.
void NK2BKAMEdit::textLen(const QString &text)
{
    QFont font;
    QFontMetrics fm(font);
    if (fm.width(text) <= 64)
        m_name->setText(text);
    else
        m_name->setText(text.left(text.length() - 1));
}

void NK2BKAMEdit::dealwithKeyPress(INT32 key)
{
    m_children = (QObjectList *)m_widget->children();
    switch (key) {
    case Key_Return:
    case Key_Right:
    case Key_Down:
        if ((QWidget *)m_children->at(12) != m_widget->focusWidget())
            m_widget->focusNextPrevChild(TRUE);
        break;
    case Key_Left:
    case Key_Up:
        if ((QWidget *)m_children->at(2) != m_widget->focusWidget())
            m_widget->focusNextPrevChild(FALSE);
        break;
    }
}

void NK2BKAMEdit::resizeEvent(QResizeEvent *e)
{
    if (!e)
        return;
    QWidget::resizeEvent(e);
    m_widget->setFixedWidth(width() - 6);
#ifdef NOAH_HOST_RESIZE
    m_grid->setColStretch(1, width() > 238);
    m_grid->setColStretch(3, width() > 238);
#endif
}

bool NK2BKAMEdit::pimEdited()
{
    if (m_name->edited() || m_sex->edited() || m_date->edited())
        return TRUE;
    return m_text->edited();
}

// Number of the animal of the Chinese year.
int NK2BKAMEdit::getAttribID(MyDate &date)
{
    ChineseCalendar calendar(date, this);
    long year = calendar.getChineseYear();
    long id = (year - 4597) % 12;
    qDebug("iyear = %ld", year);
    qDebug("id = %ld", id);
    return id;
}

int NK2BKAMEdit::getStarID(MyDate &date)
{
    int month = date.month();
    int day = date.day();
    switch (month) {
    case 1:
        return day < 21 ? 9 : 10;
    case 2:
        return day < 20 ? 10 : 11;
    case 3:
        return day < 21 ? 11 : 0;
    case 4:
        return day < 21 ? 0 : 1;
    case 5:
        return day < 22 ? 1 : 2;
    case 6:
        return day < 22 ? 2 : 3;
    case 7:
        return day < 24 ? 3 : 4;
    case 8:
        return day < 24 ? 4 : 5;
    case 9:
        return day < 24 ? 5 : 6;
    case 10:
        return day < 24 ? 6 : 7;
    case 11:
        return day < 23 ? 7 : 8;
    default:
        return day < 23 ? 8 : 9;
    }
}

QValueList<PimRecordCell> NK2BKAMEdit::get_PimRecord() const
{
    return m_record;
}
