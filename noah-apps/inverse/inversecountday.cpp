// The window of 倒数计日 (inverse). Reconstructed from the vendor's binary.
// The event is kept in /Settings/inverse/inversecountday.ini: a QDate and a QString of a QDataStream.
#include <unistd.h>
#include <qfile.h>
#include <qdir.h>
#include <qdatastream.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qpalette.h>
#include <qlabel.h>
#include <qlcdnumber.h>
#include "global.h"
#include "inversecountday.h"
#include "mylineedit.h"
#include "myspinbox.h"

QString PicPath("/pics/np1000/inverse/");
static QString s_settingPath("/Settings/inverse/");

InverseCountDay::InverseCountDay(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    setCaption(tr("倒数计日"));
    setName("djrhelp");
    clearWFlags(WStyle_Minimize);
    setWFlags(WStyle_ContextHelp);
    QPixmap background(g_pPath + PicPath + "background1.png");
    setBackgroundPixmap(background);
    startTimer(1000);
    initProperty();

    m_daysLcd = new QLCDNumber(this);
    m_daysLcd->setGeometry(55, 95, 60, 55);
    m_daysLcd->setNumDigits(5);
    m_daysLcd->setFrameStyle(QFrame::Panel | QFrame::Plain);
    m_daysLcd->setLineWidth(2);
    QPalette pal(m_daysLcd->palette());
    pal.setColor(QColorGroup::Light, QColor(Qt::black));
    pal.setColor(QColorGroup::Midlight, QColor(Qt::black));
    pal.setColor(QColorGroup::Dark, QColor(Qt::black));
    pal.setColor(QColorGroup::Foreground, QColor(167, 172, 176));
    pal.setColor(QColorGroup::Background, QColor(221, 225, 230));
    m_daysLcd->setPalette(pal);

    m_todayLabel = new QLabel(tr("今"), this);
    m_todayLabel->setAlignment(AlignCenter);
    m_todayLabel->setGeometry(55, 95, 60, 55);
    m_todayLabel->setFont(QFont("noah", 16, QFont::DemiBold));
    m_todayLabel->setFrameStyle(QFrame::Panel | QFrame::Plain);
    m_todayLabel->setLineWidth(2);
    pal.setColor(QColorGroup::Foreground, QColor(Qt::black));
    m_todayLabel->setPalette(pal);
    m_todayLabel->hide();

    m_nameEdit = new MyLineEdit(this);
    m_nameEdit->setAlignment(AlignCenter);
    m_nameEdit->setMaxLength(20);
    m_nameEdit->setGeometry(82, 23, 215, 20);
    m_nameEdit->setFrame(false);
    m_nameEdit->setText(m_name);
    QPalette editPal(m_nameEdit->palette());
    editPal.setColor(QColorGroup::Base, QColor(background.convertToImage().pixel(70, 21)));
    m_nameEdit->setPalette(editPal);

    m_yearSpin = new MySpinBox(1900, 2100, 1, this);
    m_yearSpin->setGeometry(150, 70, 110, 26);
    m_yearSpin->setValue(m_date.year());
    m_monthSpin = new MySpinBox(1, 12, 1, this);
    m_monthSpin->setGeometry(150, 110, 110, 26);
    m_monthSpin->setValue(m_date.month());
    m_daySpin = new MySpinBox(1, m_date.daysInMonth(), 1, this);
    m_daySpin->setGeometry(150, 150, 110, 26);
    m_daySpin->setValue(m_date.day());

    m_nameLabel = new QLabel(tr("距离:"), this);
    m_nameLabel->setAlignment(AlignCenter);
    m_nameLabel->setGeometry(20, 20, 40, 20);
    m_yearLabel = new QLabel(tr("年"), this);
    m_yearLabel->setAlignment(AlignCenter);
    m_yearLabel->setGeometry(270, 70, 20, 20);
    m_monthLabel = new QLabel(tr("月"), this);
    m_monthLabel->setAlignment(AlignCenter);
    m_monthLabel->setGeometry(270, 110, 20, 20);
    m_dayLabel = new QLabel(tr("日"), this);
    m_dayLabel->setAlignment(AlignCenter);
    m_dayLabel->setGeometry(270, 150, 20, 20);
    m_stateLabel = new QLabel(this);
    m_stateLabel->setGeometry(55, 70, 60, 20);
    m_stateLabel->setAlignment(AlignCenter);
    m_unitLabel = new QLabel(tr("天"), this);
    m_unitLabel->setAlignment(AlignCenter);
    m_unitLabel->setGeometry(55, 155, 60, 20);
    updateDisplay();
    showMaximized();

    connect(m_yearSpin, SIGNAL(valueChanged(int )), this, SLOT(yearChanged(int )));
    connect(m_monthSpin, SIGNAL(valueChanged(int )), this, SLOT(monthChanged(int )));
    connect(m_daySpin, SIGNAL(valueChanged(int)), this, SLOT(dayChanged(int )));
}

InverseCountDay::~InverseCountDay()
{
    if (m_unitLabel) {
        delete m_unitLabel;
        m_unitLabel = 0;
    }
    if (m_stateLabel) {
        delete m_stateLabel;
        m_stateLabel = 0;
    }
    if (m_dayLabel) {
        delete m_dayLabel;
        m_dayLabel = 0;
    }
    if (m_monthLabel) {
        delete m_monthLabel;
        m_monthLabel = 0;
    }
    if (m_yearLabel) {
        delete m_yearLabel;
        m_yearLabel = 0;
    }
    if (m_nameLabel) {
        delete m_nameLabel;
        m_nameLabel = 0;
    }
    if (m_daySpin) {
        delete m_daySpin;
        m_daySpin = 0;
    }
    if (m_monthSpin) {
        delete m_monthSpin;
        m_monthSpin = 0;
    }
    if (m_yearSpin) {
        delete m_yearSpin;
        m_yearSpin = 0;
    }
    if (m_todayLabel) {
        delete m_todayLabel;
        m_todayLabel = 0;
    }
    if (m_nameEdit) {
        delete m_nameEdit;
        m_nameEdit = 0;
    }
}

void InverseCountDay::timerEvent(QTimerEvent *e)
{
    if (e) {
        if (m_today != QDate::currentDate()) {
            m_today = QDate::currentDate();
            updateDisplay();
        }
    }
}

void InverseCountDay::yearChanged(int year)
{
    while (!QDate::isValid(year, m_date.month(), m_date.day()))
        m_date = m_date.addDays(-1);
    m_date.setYMD(year, m_date.month(), m_date.day());
    m_monthSpin->setValue(m_date.month());
    m_daySpin->setValue(m_date.day());
    m_daySpin->setMaxValue(m_date.daysInMonth());
    updateDisplay();
}

void InverseCountDay::monthChanged(int month)
{
    while (!QDate::isValid(m_date.year(), month, m_date.day()))
        m_date = m_date.addDays(-1);
    m_date.setYMD(m_date.year(), month, m_date.day());
    m_daySpin->setValue(m_date.day());
    m_daySpin->setMaxValue(m_date.daysInMonth());
    updateDisplay();
}

void InverseCountDay::dayChanged(int day)
{
    m_date.setYMD(m_date.year(), m_date.month(), day);
    updateDisplay();
}

void InverseCountDay::updateDisplay()
{
    switch (getDispState()) {
    case 0:
        m_stateLabel->setText(tr("已过"));
        m_todayLabel->hide();
        m_daysLcd->show();
        m_daysLcd->display(getDispStr2());
        break;
    case 1:
        m_stateLabel->setText(tr("还有"));
        m_todayLabel->hide();
        m_daysLcd->show();
        m_daysLcd->display(getDispStr2());
        break;
    case 2:
        m_daysLcd->hide();
        m_todayLabel->show();
        m_stateLabel->setText(tr("就是"));
        break;
    }
}

void InverseCountDay::closeEvent(QCloseEvent *e)
{
    if (e) {
        qDebug("acess closeEvent");
        m_name = m_nameEdit->text();
        saveProperty();
        e->accept();
    }
}

void InverseCountDay::saveProperty()
{
    QDir dir(s_settingPath);
    if (!dir.exists())
        dir.mkdir(s_settingPath);
    QFile file(s_settingPath + "inversecountday.ini");
    if (file.open(IO_WriteOnly)) {
        QDataStream s(&file);
        s << m_date;
        s << m_name;
        file.close();
        sync();
        return;
    }
    qDebug("write file fail");
}

void InverseCountDay::initProperty()
{
    m_today = QDate::currentDate();
    QFile file(s_settingPath + "inversecountday.ini");
    if (!file.exists()) {
        QDate today = QDate::currentDate();
        m_date.setYMD(today.year() + 1, 1, 1);
        m_name = tr("新年");
    } else {
        if (file.open(IO_ReadOnly)) {
            QDataStream s(&file);
            s >> m_date;
            s >> m_name;
            file.close();
            return;
        }
        QDate today = QDate::currentDate();
        m_date.setYMD(today.year() + 1, 1, 1);
        m_name = tr("新年");
        qDebug("open file fail");
    }
}

// The number of days, moved to the middle of the five digits.
QString InverseCountDay::getDispStr2()
{
    int days = QDate::currentDate().daysTo(m_date);
    if (days < 0)
        days = -days;
    QString str = QString::number(days);
    if (str.length() == 1)
        str += "  ";
    else if (str.length() == 2)
        str += "  ";
    else if (str.length() == 3)
        str += " ";
    return str;
}

// 0: the date is past, 1: to come, 2: today
int InverseCountDay::getDispState()
{
    int days = QDate::currentDate().daysTo(m_date);
    if (days < 0)
        return 0;
    else if (days > 0)
        return 1;
    else
        return 2;
}

void InverseCountDay::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() == Key_Prior)
        focusNextPrevChild(false);
    else if (e->key() == Key_Next)
        focusNextPrevChild(true);
    else if (e->key() == Key_Escape)
        close();
    else
        QWidget::keyPressEvent(e);
}

void InverseCountDay::paintEvent(QPaintEvent *e)
{
    if (e)
        QWidget::paintEvent(e);
}
