#include <qlabel.h>
#include <qlcdnumber.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qpe/qpeapplication.h>
#include "global.h"
#include "cityname.h"
#include "maintimewidget.h"
#include "mycombobox.h"
void MainTimeWidget::setTimeRegion(int region)
{
    m_region = region;
    m_city->setText(tr(s_cityName[region].latin1()));
}

void MainTimeWidget::setDateTimeLab(const QDateTime &dt)
{
    QDate date = dt.date();
    QTime time = dt.time();
    int week = date.dayOfWeek();
    QString str;
    if (m_dateTime.date() != date) {
        qDebug("date is %s", m_dateTime.toString().latin1());
        qDebug("===========init Date==========");
        str = QString::number(date.year()) + "-" + QString::number(date.month()) + "-"
              + QString::number(date.day()) + " (" + s_weekName[week - 1] + ") ";
        m_dateLabel->setText(tr(str.latin1()));
    }
    m_timeLcd->display(time.toString());
    m_dateTime = dt;
}


MainTimeWidget::MainTimeWidget(int id, int region, const QDateTime &dt, QString pic, QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    QPixmap background(pic);    // not used
    m_id = id;
    m_city = new MyComboBox(this);
    m_city->setGeometry(10, 6, 270, 24);
    m_frame = new QLabel(this);
    m_frame->setGeometry(10, 35, 270, 24);
    m_frame->setFrameStyle(QFrame::Box | QFrame::Plain);
    QPalette pal(m_frame->palette());
    pal.setColor(QColorGroup::Foreground, QColor(143, 154, 166));
    m_frame->setPalette(pal);
    setTimeRegion(region);
    m_dateLabel = new QLabel(this);
    m_dateLabel->setGeometry(30, 37, 110, 20);
    m_timeLcd = new QLCDNumber(this);
    m_timeLcd->setGeometry(175, 37, 80, 20);
    m_timeLcd->setNumDigits(8);
    m_timeLcd->setFrameStyle(QFrame::NoFrame);
    QPalette lcdPal(m_timeLcd->palette());
    lcdPal.setColor(QColorGroup::Light, foregroundColor());
    lcdPal.setColor(QColorGroup::Midlight, foregroundColor());
    lcdPal.setColor(QColorGroup::Dark, foregroundColor());
    m_timeLcd->setPalette(lcdPal);
    initDateTimeLab(dt);
    connect(m_city, SIGNAL(sigDispList()), this, SLOT(dispCityNameList()));
}

void MainTimeWidget::initDateTimeLab(const QDateTime &dt)
{
    m_dateTime = dt;
    QDate date = m_dateTime.date();
    QTime time = m_dateTime.time();
    int week = date.dayOfWeek();
    QString str;
    str = QString::number(date.year()) + "-" + QString::number(date.month()) + "-"
          + QString::number(date.day()) + " (" + s_weekName[week - 1] + ") ";
    m_dateLabel->setText(tr(str.latin1()));
    m_timeLcd->display(time.toString());
}

void MainTimeWidget::keyPressEvent(QKeyEvent *e)
{
    if (e) {
        int region;
        if (e->key() == Key_Down) {
            region = m_region + 1;
            if (region == CITYNUM)
                region = 0;
            emit sigKeyPress(m_id, region);
        } else if (e->key() == Key_Up) {
            region = m_region - 1;
            if (m_region == 0)
                region = CITYNUM - 1;
            emit sigKeyPress(m_id, region);
        } else
            QWidget::keyPressEvent(e);
    }
}

MainTimeWidget::~MainTimeWidget()
{
    if (m_timeLcd) {
        delete m_timeLcd;
        m_timeLcd = 0;
    }
    if (m_frame) {
        delete m_frame;
        m_frame = 0;
    }
    if (m_city) {
        delete m_city;
        m_city = 0;
    }
}

void MainTimeWidget::dispCityNameList()
{
    emit sigDispCityNameList(m_id);
}

void MainTimeWidget::mousePressEvent(QMouseEvent *e)
{
    if (e)
        emit sigMousePress();
}

bool MainTimeWidget::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::MouseButtonPress) {
        mousePressEvent((QMouseEvent *)e);
        return true;
    }
    return QWidget::eventFilter(o, e);
}

void MainTimeWidget::setSubFocus()
{
    m_city->setFocus();
}

void MainTimeWidget::resizeEvent(QResizeEvent *)
{
}
