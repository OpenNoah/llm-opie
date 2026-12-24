// The window of 秒表计时 (milclock). Reconstructed from the vendor's binary.
#include <qimage.h>
#include <qlabel.h>
#include <qlcdnumber.h>
#include <qlistbox.h>
#include <qmovie.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qtimer.h>
#include "global.h"
#include "milclock.h"

QString PicPath("/pics/np1000/mclock/");

static const int MAXNUM = 10;

MilClock::MilClock(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    setCaption(tr("秒表计时"));
    setName("mbhelp");
    clearWFlags(WStyle_Minimize);
    setWFlags(WStyle_ContextHelp);
    QPixmap background(g_Path + PicPath + "background_1.png");
    setBackgroundPixmap(background);
    m_count = 0;
    m_seconds = 0;
    m_recordNum = 0;
    m_continued = false;
    m_stateFlag = 0;

    m_pLcd = new QLCDNumber(this);
    m_pLcd->setNumDigits(11);
    m_pLcd->setGeometry(80, 154, 160, 22);
    m_pLcd->setFrameStyle(QFrame::NoFrame);
    m_pLcd->setBackgroundColor(QColor(background.convertToImage().pixel(80, 5)));
    QPalette lcdPal(m_pLcd->palette());
    lcdPal.setColor(QColorGroup::Light, foregroundColor());
    lcdPal.setColor(QColorGroup::Midlight, foregroundColor());
    lcdPal.setColor(QColorGroup::Dark, foregroundColor());
    m_pLcd->setPalette(lcdPal);
    setTimeText();

    m_timer = new QTimer(this);
    m_timer->stop();
    m_secTimer = new QTimer(this);
    m_secTimer->stop();

    m_pRecordList = new QListBox(this);
    m_pRecordList->setGeometry(50, 10, 210, 135);
    m_pRecordList->installEventFilter(this);
    m_pRecordList->setVScrollBarMode(QScrollView::AlwaysOn);
    m_pRecordList->hide();
    m_pRecordList->setFrameStyle(QFrame::Panel | QFrame::Plain);
    m_pRecordList->setLineWidth(2);
    QPalette pal(m_pRecordList->palette());
    pal.setColor(QColorGroup::Base, QColor(background.convertToImage().pixel(65, 37)));
    pal.setColor(QColorGroup::Foreground, QColor(167, 172, 176));
    pal.setColor(QColorGroup::Background, QColor(221, 225, 230));
    pal.setColor(QColorGroup::Highlight, QColor(167, 172, 176));
    m_pRecordList->setPalette(pal);
    m_pRecordList->setFont(QFont(font().family(), 16, QFont::DemiBold));

    m_pMovie = new QMovie(g_Path + PicPath + "background.gif");
    m_pMovieLabel = new QLabel(this);
    m_pMovieLabel->setAlignment(AlignCenter);
    m_pMovieLabel->setGeometry(50, 10, 210, 135);
    m_pMovieLabel->setBackgroundOrigin(ParentOrigin);
    m_pMovieLabel->setBackgroundPixmap(background);
    m_pMovieLabel->setMovie(*m_pMovie);
    m_pMovieLabel->setFrameStyle(QFrame::Panel | QFrame::Plain);
    m_pMovieLabel->setLineWidth(2);
    m_pMovieLabel->setPalette(pal);

    m_pStartBtn = new QPushButton(this);
    m_pStartBtn->setGeometry(63, 186, 54, 25);
    m_pStartBtn->setFocusPolicy(NoFocus);
    m_pStartBtn->setText(tr("开始"));
    m_pStartBtn->setBackgroundOrigin(ParentOrigin);
    m_pStartBtn->setBackgroundPixmap(background);
    m_pRecordBtn = new QPushButton(this);
    m_pRecordBtn->setGeometry(134, 186, 54, 25);
    m_pRecordBtn->setEnabled(false);
    m_pRecordBtn->setFocusPolicy(NoFocus);
    m_pRecordBtn->setText(tr("分别计"));
    m_pRecordBtn->setBackgroundOrigin(ParentOrigin);
    m_pRecordBtn->setBackgroundPixmap(background);
    m_pResetBtn = new QPushButton(this);
    m_pResetBtn->setGeometry(204, 186, 54, 25);
    m_pResetBtn->setEnabled(false);
    m_pResetBtn->setFocusPolicy(NoFocus);
    m_pResetBtn->setText(tr("复位"));
    m_pResetBtn->setBackgroundOrigin(ParentOrigin);
    m_pResetBtn->setBackgroundPixmap(background);

    connect(m_pStartBtn, SIGNAL(pressed()), this, SLOT(startSlot()));
    connect(m_pRecordBtn, SIGNAL(clicked()), this, SLOT(addRecordSlot()));
    connect(m_pResetBtn, SIGNAL(clicked()), this, SLOT(resetSlot()));
    connect(m_timer, SIGNAL(timeout()), this, SLOT(addCount()));
    connect(m_secTimer, SIGNAL(timeout()), this, SLOT(add1SCount()));
    showMaximized();
    setFixedSize(320, 214);
    setSizePolicy(QSizePolicy());
}

MilClock::~MilClock()
{
    if (m_pResetBtn) {
        delete m_pResetBtn;
        m_pResetBtn = 0;
    }
    if (m_pRecordBtn) {
        delete m_pRecordBtn;
        m_pRecordBtn = 0;
    }
    if (m_pStartBtn) {
        delete m_pStartBtn;
        m_pStartBtn = 0;
    }
    if (m_pRecordList) {
        delete m_pRecordList;
        m_pRecordList = 0;
    }
    if (m_pLcd) {
        delete m_pLcd;
        m_pLcd = 0;
    }
}

void MilClock::keyPressEvent(QKeyEvent *e)
{
    if (e) {
        if (e->key() == Key_Return || e->key() == Key_Enter) {
            if (!m_pRecordBtn->isEnabled())
                startSlot();
            else
                addRecordSlot();
        } else if (e->key() == Key_Escape)
            close();
        else
            QWidget::keyPressEvent(e);
    }
}

void MilClock::addRecordSlot()
{
    if (m_stateFlag == 1 && m_recordNum < MAXNUM) {
        QString str("   ");
        if (m_recordNum < 10)
            str += "0" + QString::number(m_recordNum) + "    " + readDispStr();
        else
            str += QString::number(m_recordNum) + "    " + readDispStr();
        m_recordNum++;
        m_pRecordList->insertItem(str);
        m_pRecordList->setCurrentItem(m_recordNum - 1);
        if (m_pRecordList->isHidden()) {
            m_pMovie->pause();
            m_pMovieLabel->hide();
            m_pRecordList->show();
            m_pRecordList->setFocus();
        }
        if (m_recordNum == MAXNUM)
            m_pRecordBtn->setEnabled(false);
    } else
        qDebug("not proceed status , or m_recordNum bigger than MAXNUM");
}

void MilClock::resetSlot()
{
    if (m_stateFlag == 2) {
        m_pStartBtn->setText(tr("开始"));
        m_pRecordBtn->setEnabled(false);
        m_pResetBtn->setEnabled(false);
        m_pRecordList->clear();
        m_pMovie->unpause();
        m_pMovieLabel->show();
        m_pRecordList->hide();
        setBackgroundPixmap(QPixmap(g_Path + PicPath + "background_1.png"));
        m_recordNum = 0;
        m_count = 0;
        m_seconds = 0;
        m_stateFlag = 0;
        setTimeText();
    } else
        qDebug("do not receive m_pResetBtn");
}

void MilClock::addCount()
{
    m_count++;
    if (m_count == 100) {
        if (m_continued) {
            // after a pause the second does not end with the 1 s timer: start that one again here
            m_secTimer->start(1000);
            m_continued = false;
            m_seconds++;
            m_count = 0;
        } else
            m_count = 99;
    }
    setTimeText();
}

void MilClock::setTimeText()
{
    QString str = readDispStr();
    m_pLcd->display(str);
}

QString MilClock::readDispStr()
{
    QString str("");
    int minute = m_seconds / 60;
    int second = m_seconds % 60;
    int count = m_count % 100;
    int hour = minute / 60;
    minute = minute % 60;
    if (hour < 10)
        str += "0" + QString::number(hour);
    else
        str += QString::number(hour);
    if (minute < 10)
        str += ":0" + QString::number(minute);
    else
        str += ":" + QString::number(minute);
    if (second < 10)
        str += ":0" + QString::number(second);
    else
        str += ":" + QString::number(second);
    if (count < 10)
        str += ".0" + QString::number(count);
    else
        str += "." + QString::number(count);
    return str;
}

void MilClock::startSlot()
{
    switch (m_stateFlag) {
    case 0:
        m_timer->start(10);
        m_secTimer->start(1000);
        m_stateFlag = 1;
        m_pStartBtn->setText(tr("暂停"));
        if (m_recordNum < MAXNUM)
            m_pRecordBtn->setEnabled(true);
        m_pResetBtn->setEnabled(false);
        break;
    case 1:
        m_timer->stop();
        m_secTimer->stop();
        m_stateFlag = 2;
        m_pStartBtn->setText(tr("继续"));
        m_pRecordBtn->setEnabled(false);
        m_pResetBtn->setEnabled(true);
        break;
    case 2:
        m_timer->start(10);
        m_continued = true;
        m_stateFlag = 1;
        m_pStartBtn->setText(tr("暂停"));
        if (m_recordNum < MAXNUM)
            m_pRecordBtn->setEnabled(true);
        m_pResetBtn->setEnabled(false);
        break;
    default:
        qDebug("m_stateFlag error value");
        break;
    }
}

bool MilClock::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::KeyPress) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Return || ke->key() == Key_Enter) {
            keyPressEvent((QKeyEvent *)e);
            return true;
        } else
            return QWidget::eventFilter(o, e);
    } else
        return QWidget::eventFilter(o, e);
}

void MilClock::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
}

void MilClock::add1SCount()
{
    m_seconds++;
    m_count = 0;
    if (m_seconds == 24 * 60 * 60)
        m_seconds = 0;
}
