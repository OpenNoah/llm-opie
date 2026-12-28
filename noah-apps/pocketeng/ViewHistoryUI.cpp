#include "ViewHistoryUI.h"

#include <VIcon2Button.h>
#include <qapplication.h>
#include <qlabel.h>
#include <qpainter.h>
#include <stdlib.h>

#include "PLCommon.h"
#include "ViewHistoryControl.h"

int isLeapYear(int year)
{
    int leap = year % 100 != 0 && year % 4 == 0;
    if (year % 400 == 0)
        leap = 1;
    return leap;
}

int daysInMonth(int year, int month)
{
    int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int n = days[month - 1];
    if (month == 2 && isLeapYear(year))
        n++;
    return n;
}

// RE: not used
int daysOfYear(int year, int month, int day)
{
    int days = 0;
    for (int i = 1; i < month + 1; i++)
        days += daysInMonth(year, i);
    return days + day;
}

int GetWeek(int year, int month, int day)
{
    static const int table[] = { 0, 0, 3, 3, 6, 1, 4, 6, 2, 5, 0, 3, 5 };
    int y = year % 400;
    int leap = 6;
    if ((y == 0 || (y % 4 == 0 && y % 100 != 0)) && month < 3)
        leap = 5;
    return (leap + (y + y / 4 - y / 100) + (day + table[month])) % 7;
}

ViewHistoryUI::ViewHistoryUI(ViewHistoryControl *control, unsigned char stamp)
    : NMFullscreenDialog(), m_control(control), m_stamp(stamp)
{
    setBackgroundColor(QColor(192, 192, 192));
    setBackgroundPixmap(QPixmap(PL_PIC "pl_winbg.png"));
    m_home = getenv("OPIEDIR");
    QPixmap bg(m_home + "/pics/np1000/pocketlistening/" + "pl_history_bg.png");
    setBackgroundPixmap(bg);
    m_back = new VIcon2Button(m_home + "/pics/np1000/pocketlistening/" + "pl_button_back.png",
                              m_home + "/pics/np1000/pocketlistening/" + "pl_button_back_on.png", this);
    m_back->move(1, 6);
    connect(m_back, SIGNAL(clicked()), this, SLOT(procClickedOnBtnBack()));
    m_left = new VIcon2Button(m_home + "/pics/np1000/pocketlistening/" + "pl_history_button_prev.png",
                              m_home + "/pics/np1000/pocketlistening/" + "pl_history_button_prev_on.png", this);
    m_left->move(158, 16);
    connect(m_left, SIGNAL(clicked()), this, SLOT(procClickedOnBtnLeft()));
    m_left->installEventFilter(this);
    m_right = new VIcon2Button(m_home + "/pics/np1000/pocketlistening/" + "pl_history_button_next.png",
                               m_home + "/pics/np1000/pocketlistening/" + "pl_history_button_next_on.png", this);
    m_right->move(278, 16);
    connect(m_right, SIGNAL(clicked()), this, SLOT(procClickedOnBtnRight()));
    m_right->installEventFilter(this);
    m_titlePix = QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_history_deco_title.png");
    m_title = new QLabel(this);
    m_title->setGeometry(188, 16, m_titlePix.width(), m_titlePix.height());
    m_title->setBackgroundColor(QColor(192, 192, 192));
    m_title->setPixmap(m_titlePix);
    m_dayPix = QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_history_day_bg.png");
    m_day = new QLabel(this);
    m_day->setGeometry(16, 55, m_dayPix.width(), m_dayPix.height());
    m_day->setBackgroundColor(QColor(192, 192, 192));
    m_day->setPixmap(m_dayPix);
    m_day->installEventFilter(this);
    QDate today = QDate::currentDate();
    m_year = today.year();
    m_month = today.month();
    m_date = today.day();
    m_stamps.setAutoDelete(TRUE);
    m_x = 0;
    m_y = 0;
    m_w = 0;
    m_h = 0;
    connect(&m_winkTimer, SIGNAL(timeout()), this, SLOT(StampWink()));
    connect(&m_leftTimer, SIGNAL(timeout()), this, SLOT(procClickedOnBtnLeft()));
    connect(&m_rightTimer, SIGNAL(timeout()), this, SLOT(procClickedOnBtnRight()));
}

ViewHistoryUI::~ViewHistoryUI()
{
    m_stamps.clear();
}

void ViewHistoryUI::SetDateStruct(QDate date)
{
    m_year = date.year();
    m_month = date.month();
    m_date = date.day();
}

void ViewHistoryUI::SetPressStampArray(List<StampHistory> *stamps)
{
    m_stamps.clear();
    if (stamps == 0)
        return;
    for (StampHistory *s = stamps->list->first(); s; s = stamps->list->next()) {
        QDate date = s->getDate();
        m_stamps.append(new QDate(date.year(), date.month(), date.day()));
    }
}

void ViewHistoryUI::ShowView()
{
    QDate date(m_year, m_month, m_date);
    m_x = 0;
    m_y = 0;
    m_w = 0;
    m_h = 0;
    SetCurDateTime(date);
    SetCurEveryDay(date);
    exec(false);
}

void ViewHistoryUI::InitCurDate()
{
    QDate date = QDate::currentDate();
    SetCurDateTime(date);
    SetCurEveryDay(date);
}

void ViewHistoryUI::SetCurDateTime(QDate date)
{
    QPixmap pix;
    QString year;
    QString month;
    QString text;
    unsigned int y = date.year();
    unsigned int m = date.month();
    pix = QPixmap(m_titlePix);
    QPainter p(&pix);
    p.setFont(QFont("lucida", 22, QFont::Bold, TRUE));
    p.setPen(Qt::black);
    year.sprintf("%d", y);
    month.sprintf("%02d", m);
    text = year + "." + month;
    p.drawText(0, 5, 87, 16, Qt::AlignCenter, text);
    m_title->setPixmap(pix);
}

void ViewHistoryUI::SetCurEveryDay(QDate date)
{
    QPixmap pix;
    QString s1;
    QString s2;
    QString text;
    QString s3;
    m_winkTimer.stop();
    m_x = 0;
    m_y = 0;
    m_w = 0;
    m_h = 0;
    QDate today = QDate::currentDate();
    int week = GetWeek(date.year(), date.month(), 1);
    int first = week == 0 ? 0 : week - 1;
    unsigned int days = date.daysInMonth();
    pix = QPixmap(m_dayPix);
    QPainter p(&pix);
    p.setFont(QFont("Helvetica", 16, QFont::Normal));
    p.setPen(Qt::black);
    for (unsigned int i = 0; i < days; i++) {
        unsigned int col = (first + i) % 7;
        unsigned int row = (first + i) / 7;
        if (today.year() == date.year() && today.month() == date.month() && i + 1 == (unsigned int)today.day()) {
            m_x = col * 41 + 2;
            m_y = row * 24 + 23;
            m_w = 39;
            m_h = 22;
            if (m_stamp) {
                m_winkTimer.start(100);
            } else {
                text.sprintf("%d", i + 1);
                p.drawText(col * 41 + 1, row * 24 + 22, 41, 24, Qt::AlignCenter, text);
            }
        } else {
            text.sprintf("%d", i + 1);
            p.drawText(col * 41 + 1, row * 24 + 22, 41, 24, Qt::AlignCenter, text);
        }
    }
    for (QDate *s = m_stamps.first(); s; s = m_stamps.next()) {
        QDate stamp(s->year(), s->month(), s->day());
        PressStamp(stamp, pix);
    }
    m_day->setPixmap(pix);
}

void ViewHistoryUI::PressStamp(QDate date, QPixmap &pix)
{
    QPixmap stamp(m_home + "/pics/np1000/pocketlistening/" + "pl_history_stamp.png");
    QString s1;
    QString s2;
    QString text;
    QString s3;
    int year = date.year();
    int month = date.month();
    unsigned int day = date.day();
    int week = GetWeek(year, month, 1);
    int first = week == 0 ? 0 : week - 1;
    if (day > (unsigned int)date.daysInMonth())
        return;
    QPainter p(&pix);
    int d = day - 1;
    unsigned int n = first + d;
    unsigned int x = n % 7 * 41 + 1;
    unsigned int y = n / 7 * 24 + 22;
    p.fillRect(x, y, 39, 22, QBrush(QColor(0, 255, 0)));
    text.sprintf("%d", day);
    p.drawText(x, y, 41, 24, Qt::AlignCenter, text);
    p.drawPixmap(x - stamp.width() + 41, y, stamp);
}

void ViewHistoryUI::SetPressState(unsigned char on)
{
    QString text;
    QPixmap pix(m_w, m_h);
    QPainter p(&pix, m_day);
    QDate today = QDate::currentDate();
    if (on)
        p.fillRect(0, 0, m_w, m_h, QBrush(QColor(0, 255, 0)));
    else
        p.fillRect(0, 0, m_w, m_h, QBrush(QColor(255, 255, 255)));
    text.sprintf("%d", today.day());
    p.drawText(0, 0, m_w, m_h, Qt::AlignCenter, text);
    QPainter p2(m_day);
    p2.drawPixmap(m_x, m_y, pix);
}

void ViewHistoryUI::StampWink()
{
    static unsigned char on = 1;
    static unsigned int count = 0;
    SetPressState(on);
    if (on)
        on = 0;
    else
        on = 1;
    if (++count < 6)
        return;
    count = 0;
    m_winkTimer.stop();
    SetPressState(1);
    QPixmap stamp(m_home + "/pics/np1000/pocketlistening/" + "pl_history_stamp.png");
    QPainter p(m_day);
    p.drawPixmap(m_x - stamp.width() + 41, m_y, stamp);
    procClickedOnBtnStamp();
}

void ViewHistoryUI::procClickedOnBtnStamp()
{
    if (m_stamp)
        m_control->stamp();
    QTimer::singleShot(2000, this, SLOT(close()));
}

void ViewHistoryUI::procClickedOnBtnBack()
{
    close();
}

void ViewHistoryUI::procClickedOnBtnLeft()
{
    m_control->prevMonth();
}

void ViewHistoryUI::procClickedOnBtnRight()
{
    m_control->nextMonth();
}

void ViewHistoryUI::closeEvent(QCloseEvent *e)
{
    m_leftTimer.stop();
    m_rightTimer.stop();
    m_winkTimer.stop();
    QDialog::closeEvent(e);
}

void ViewHistoryUI::paintEvent(QPaintEvent *)
{
}

bool ViewHistoryUI::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
    } else if (e->type() == QEvent::WindowActivate) {
        update();
        qApp->processEvents();
    }
    return NMQDialog::event(e);
}

bool ViewHistoryUI::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::MouseButtonPress && o == m_left) {
        m_winkTimer.stop();
        m_leftTimer.start(100);
    }
    if (e->type() == QEvent::MouseButtonRelease && o == m_left)
        m_leftTimer.stop();
    if (e->type() == QEvent::MouseButtonPress && o == m_right) {
        m_winkTimer.stop();
        m_rightTimer.start(100);
    }
    if (e->type() == QEvent::MouseButtonRelease && o == m_right)
        m_rightTimer.stop();
    return FALSE;
}
