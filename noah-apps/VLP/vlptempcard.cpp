/* vlptempcard.cpp -- VLPTempCard (vendor 0x514850..0x516720). */

#include "vlptempcard.h"
#include "vlpthermometer.h"
#include <stdlib.h>
#include "nk2pub.h"


#define MINUTE   60000000   /* microseconds */
#define AXIS_X   15         /* the axes' origin in the picture */
#define AXIS_Y   144
#define Y_SCALE  1.34       /* pixels per degree */

int     VLPTempCard::s_iNum = 0;
QImage* VLPTempCard::s_pImgOrigin = 0;

/* The buttons (names ours). */
static QRect s_rectStart(QPoint(79, 1), QPoint(98, 10));
static QRect s_rectStop(QPoint(105, 1), QPoint(125, 10));
static QRect s_rectClear(QPoint(131, 1), QPoint(152, 10));

int VLPTempCard::recordTime()
{
    return m_lRecordTime / MINUTE;
}

void VLPTempCard::start()
{
    m_bRunning = 1;
}

void VLPTempCard::stop()
{
    m_bRunning = 0;
}

void VLPTempCard::drawDot(int x, int y, const QColor& c)
{
    if (x < 0 || y < 0 || x >= m_pImage->width() || y >= m_pImage->height())
        return;
    uchar* p = m_pImage->scanLine(y) + x * 4;
    p[0] = c.blue();
    p[1] = c.green();
    p[2] = c.red();
}

void VLPTempCard::clear()
{
    m_iLastX = 0;
    m_lTime = 0;
    *m_pImage = s_pImgOrigin->copy();
}

/* A button is let go. */
void VLPTempCard::endMoveSelectedPart(int, int)
{
    switch (m_button) {
    case TCB_START:
        start();
        break;
    case TCB_STOP:
        stop();
        break;
    case TCB_CLEAR:
        clear();
        break;
    default:
        break;
    }
}

void VLPTempCard::setRecordTime(int minutes)
{
    m_lRecordTime = minutes * MINUTE;
    m_dbScale = (double)(s_pImgOrigin->width() - AXIS_X) / m_lRecordTime;
    clear();
}

void VLPTempCard::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    if (s_pImgOrigin) {
        delete s_pImgOrigin;
        s_pImgOrigin = 0;
    }
}

/* A dot for each thermometer, joined to the last one by an upright line. */
void VLPTempCard::timeChanged(long us)
{
    if (!m_bRunning || m_lTime >= m_lRecordTime)
        return;
    m_lTime += us;
    int x = (int)(m_lTime * m_dbScale) + AXIS_X;
    if (x <= m_iLastX)
        return;
    m_iLastX = x;
    QColor c;
    for (VLPUtensil* u = g_utensilList.first(); u; u = g_utensilList.next()) {
        if (u->getType() != UT_THERMOMETER)
            continue;
        VLPThermometer* t = (VLPThermometer*)u;
        int y = AXIS_Y - (int)(t->getValue() * Y_SCALE);
        double prev = t->prevValue();
        c = t->getTextColor();
        drawDot(x, y, c);
        if (x == AXIS_X)
            continue;
        int y1 = AXIS_Y - (int)(prev * Y_SCALE);
        int from = y1 + 1;
        if (y < y1)
            from = y + 1;
        int to = y;
        if (y < y1)
            to = y1;
        for (int i = from; i < to; i++)
            drawDot(x - 1, i, c);
    }
}

VLPTempCard::~VLPTempCard()
{
    s_iNum--;
    freeOriginImages();
}

QRect VLPTempCard::selectedPartRect()
{
    switch (m_button) {
    case TCB_START:
        return s_rectStart;
    case TCB_STOP:
        return s_rectStop;
    case TCB_CLEAR:
        return s_rectClear;
    default:
        return QRect();
    }
}

long VLPTempCard::selectPart(int x, int y)
{
    m_button = TCB_NONE;
    if (x >= s_rectStart.left() && x <= s_rectStart.right() && y >= s_rectStart.top() && y <= s_rectStart.bottom())
        m_button = TCB_START;
    else if (x >= s_rectStop.left() && x <= s_rectStop.right() && y >= s_rectStop.top() && y <= s_rectStop.bottom())
        m_button = TCB_STOP;
    else if (x >= s_rectClear.left() && x <= s_rectClear.right() && y >= s_rectClear.top()
             && y <= s_rectClear.bottom())
        m_button = TCB_CLEAR;
    return m_button != TCB_NONE;
}

void VLPTempCard::loadOriginImages()
{
    if (!s_pImgOrigin) {
        s_pImgOrigin = new QImage;
        loadResImg(*s_pImgOrigin, "wenduka", 0);
    }
}

VLPTempCard::VLPTempCard(int x, int y)
    : VLPUtensil(UT_TEMP_CARD, x, y)
{
    s_iNum++;
    loadOriginImages();
    m_lTime = 0;
    m_bRunning = 0;
    m_dbScale = 0;
    m_iLastX = 0;
    m_lRecordTime = 0;
    m_button = TCB_NONE;
    setRecordTime(2);
    *m_pImage = s_pImgOrigin->copy();
    mainImageChanged();
}

void VLPTempCard::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_lRecordTime));
    list.append(QString::number(m_bRunning));
}

void VLPTempCard::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_lRecordTime = list[n++].toULong();
    m_bRunning = list[n++].toInt();
}
