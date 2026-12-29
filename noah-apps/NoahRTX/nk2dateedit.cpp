#include "nk2dateedit.h"

#include <datesetup.h>
#include <stdio.h>

NK2DateEdit::NK2DateEdit(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    initUI();
}

// Nothing calls it
NK2DateEdit::NK2DateEdit(QString date, QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    initUI();
    setDate(date);
}

NK2DateEdit::~NK2DateEdit()
{
}

void NK2DateEdit::initUI()
{
    m_edit = new QLineEdit(m_date, this);
    connect(m_edit, SIGNAL(textChanged(const QString &)), this, SIGNAL(dateChanged(const QString &)));
    m_edit->setReadOnly(TRUE);
    m_button = new QPushButton(tr("..."), this);
    connect(m_button, SIGNAL(clicked()), this, SLOT(procSelectDate()));
    setDate("2008-08-08");
}

static inline bool isLeapYear(int year)
{
    return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
}

void NK2DateEdit::setDate(int year, int month, int day)
{
    if (year < 1900)
        m_year = 1900;
    else if (year > 9999)
        m_year = 9999;
    else
        m_year = year;
    if (month < 1)
        m_month = 1;
    else if (month > 12)
        m_month = 12;
    else
        m_month = month;
    if (day < 1) {
        m_day = 1;
    } else if ((m_month == 1 || m_month == 3 || m_month == 5 || m_month == 7 || m_month == 8
                || m_month == 10 || m_month == 12) && day > 31) {
        // Vendor bug: m_day keeps its old value here and for the short months
#ifdef __mips__
        day = 31;
#else
        m_day = 31;
#endif
    } else if ((m_month == 4 || m_month == 6 || m_month == 9 || m_month == 11) && day > 30) {
#ifdef __mips__
        day = 30;
#else
        m_day = 30;
#endif
    } else if (m_month == 2 && isLeapYear(m_year) && day > 29) {
        m_day = 29;
    } else if (m_month == 2 && !isLeapYear(m_year) && day > 28) {
        m_day = 28;
    } else {
        m_day = day;
    }
    char buf[16];
    sprintf(buf, "%04d-%02d-%02d", m_year, m_month, m_day);
    m_date = buf;
    m_edit->setText(m_date);
}

void NK2DateEdit::setDate(QString date)
{
    int year, month, day;
    int pos = date.find('-');
    if (pos != -1) {
        year = date.left(pos).toInt();
        date = date.right(date.length() - pos - 1);
        pos = date.find('-');
        if (pos != -1) {
            month = date.left(pos).toInt();
            day = date.right(date.length() - pos - 1).toInt();
        } else {
            month = 1;
            day = 1;
        }
    } else {
        year = 1900;
        month = 1;
        day = 1;
    }
    setDate(year, month, day);
}

int NK2DateEdit::year()
{
    return m_year;
}

int NK2DateEdit::month()
{
    return m_month;
}

int NK2DateEdit::day()
{
    return m_day;
}

void NK2DateEdit::setFrame(bool on)
{
    m_edit->setFrame(on);
}

void NK2DateEdit::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    m_edit->move(0, 0);
    m_edit->resize(e->size().width(), e->size().height());
    if (m_edit->frame()) {
        m_button->move(e->size().width() - e->size().height() - 2, 2);
        m_button->resize(e->size().height(), e->size().height() - 4);
    } else {
        m_button->move(e->size().width() - e->size().height(), 0);
        m_button->resize(e->size().height(), e->size().height());
    }
}

void NK2DateEdit::procSelectDate()
{
    QString date = DateSetup::exec(m_date, this);
    if (date != "")
        setDate(date);
}
