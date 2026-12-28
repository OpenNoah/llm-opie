#include <qpainter.h>
#include <qpe/resource.h>
#include <datesetup.h>
#include "pelineeditdate.h"

PELineEditDate::PELineEditDate(QWidget *parent, const char *name, WFlags f)
    : NMPushButton(parent, name, f)
{
    setTextDefault();
    initSet();
}

PELineEditDate::PELineEditDate(const QString &date, QWidget *parent, const char *name, WFlags f)
    : NMPushButton(date, parent, name, f)       // f ends up as the type of the button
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
    setFocusPolicy(StrongFocus);
    m_focus = FALSE;
    m_busy = FALSE;
#ifndef __mips__
    m_edited = FALSE;       // vendor bug: never set, the editor may ask to save an unchanged record
#endif
}

// Today, kept between 1901 and 2100.
void PELineEditDate::setTextDefault()
{
    setText(QString::null);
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

// Sets the colour of a frame, but draws none.
void PELineEditDate::paintEvent(QPaintEvent *e)
{
    NMPushButton::paintEvent(e);
    QPainter p;
    p.begin(this);
    if (m_focus)
        p.setPen(gray);
    else
        p.setPen(lightGray);
    p.end();
}

void PELineEditDate::focusInEvent(QFocusEvent *e)
{
    m_focus = TRUE;
    setBackgroundPixmap(Resource::loadPixmap("np1000/pimimages/datebtn_sel"));
    QPushButton::focusInEvent(e);
}

void PELineEditDate::focusOutEvent(QFocusEvent *e)
{
    m_focus = FALSE;
    setBackgroundPixmap(Resource::loadPixmap("np1000/pimimages/datebtn"));
    QPushButton::focusOutEvent(e);
}

void PELineEditDate::mousePressEvent(QMouseEvent *e)
{
    QPushButton::mousePressEvent(e);
#ifndef NOAH_HOST_PORT
    toSetupDate();
#endif
}

#ifdef NOAH_HOST_PORT           // a window opened by the press loses its first click
void PELineEditDate::mouseReleaseEvent(QMouseEvent *e)
{
    QPushButton::mouseReleaseEvent(e);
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
    QPushButton::keyPressEvent(e);
}

void PELineEditDate::toSetupDate()
{
    if (m_busy)
        return;
    m_busy = TRUE;
    QString text = DateSetup::exec(this->text(), this);
    m_busy = FALSE;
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
