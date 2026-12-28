#include <qpainter.h>
#include <datesetup.h>
#include "pelineeditdate.h"

PELineEditDate::PELineEditDate(QWidget *parent, const char *name, WFlags f)
    : QLabel(parent, name, f)
{
    setTextDefault();
    initSet();
}

PELineEditDate::PELineEditDate(const QString &date, QWidget *parent, const char *name, WFlags f)
    : QLabel(date, parent, name, f)
{
    // "2008-01-31"
    if (date.isEmpty() || date.length() != 10 || date.at(4) != date.at(7))
        setTextDefault();
    else
        setText(date);
    initSet();
}

PELineEditDate::~PELineEditDate()
{
}

void PELineEditDate::initSet()
{
    setFrameStyle(WinPanel | Sunken);
    setFocusPolicy(StrongFocus);
    setEdited(FALSE);
    m_focus = FALSE;
}

// Today, kept between 1901 and 2100.
void PELineEditDate::setTextDefault()
{
    clear();
    MyDate date(QDate::currentDate());
    int year = date.year();
    if (year < 1901)
        date.setYMD(1901, 1, 1);
    else if (year > 2100)
        date.setYMD(2100, 12, 31);
    setText(date.toString(MD_Hyphen));
}

void PELineEditDate::setEdited(bool edited)
{
    m_edited = edited;
}

bool PELineEditDate::edited() const
{
    return m_edited;
}

void PELineEditDate::paintEvent(QPaintEvent *e)
{
    QLabel::paintEvent(e);
    QPainter p;
    p.begin(this);
    if (m_focus)
        p.setPen(cyan);
    else
        p.setPen(QColor(83, 130, 238));
    p.drawRect(frameRect());
    p.end();
}

void PELineEditDate::focusInEvent(QFocusEvent *e)
{
    m_focus = TRUE;
    QLabel::focusInEvent(e);
}

void PELineEditDate::focusOutEvent(QFocusEvent *e)
{
    m_focus = FALSE;
    QLabel::focusOutEvent(e);
}

void PELineEditDate::mousePressEvent(QMouseEvent *e)
{
    QLabel::mousePressEvent(e);
#ifndef NOAH_HOST_PORT
    toSetupDate();
#endif
}

#ifdef NOAH_HOST_PORT           // a window opened by the press loses its first click
void PELineEditDate::mouseReleaseEvent(QMouseEvent *e)
{
    QLabel::mouseReleaseEvent(e);
    if (rect().contains(e->pos()))
        toSetupDate();
}
#endif

void PELineEditDate::keyPressEvent(QKeyEvent *e)
{
    qDebug("PELineEditDate Key = %d", e->key());
    if (!e)
        return;
    switch (e->key()) {
    case Key_Return:
    case Key_Enter:
        toSetupDate();
        break;
    case Key_Escape:
    case Key_Left:
    case Key_Up:
    case Key_Right:
    case Key_Down:
        emit PE_ReturnPress(e->key());
        break;
    }
    QLabel::keyPressEvent(e);
}

void PELineEditDate::toSetupDate()
{
    QString text = DateSetup::exec(this->text(), this);
    if (!text.isEmpty()) {
        MyDate date;
        date = date.fromString(text, MD_Hyphen);
        int year = date.year();
        if (year < 1901)
            date.setYMD(1901, 1, 1);
        else if (year > 2100)
            date.setYMD(2100, 12, 31);
        text = date.toString(MD_Hyphen);
        setText(text);
        setEdited(TRUE);
        emit setupDate(date);
    }
}
