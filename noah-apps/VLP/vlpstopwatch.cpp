/* vlpstopwatch.cpp -- VLPStopwatch (vendor 0x4E97A0..0x4EB700). */

#include "vlpstopwatch.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <stdlib.h>
#include "nk2pub.h"


int         VLPStopwatch::s_iNum = 0;
QImage*     VLPStopwatch::s_pImgBase = 0;
QPointArray VLPStopwatch::s_pntArrayBig;
QPointArray VLPStopwatch::s_pntArrayBig2;
QPointArray VLPStopwatch::s_pntArraySmall;

/* The buttons, the axes of the hands and the times of a turn (names ours;
 * the vendor does not use the 0.2 s). */
static QRect  s_rectStart(61, 3, 17, 18);
static QRect  s_rectReset(26, 20, 12, 13);
static QPoint s_pntBig(69, 85);
static QPoint s_pntSmall(68, 59);
static int    s_iTick = (int)(TIME_UNIT * 0.2);
static int    s_iBigTurn = 30 * TIME_UNIT;
static int    s_iSmallTurn = 15 * 60 * TIME_UNIT;

void VLPStopwatch::startOrStop()
{
    qDebug("[%s:%d]%s", "utensil/vlpstopwatch.cpp", 208, "startOrStop");
    if (m_status == SS_STOPPED)
        m_status = SS_RUNNING;
    else
        m_status = SS_STOPPED;
}

void VLPStopwatch::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    if (s_pImgBase) {
        delete s_pImgBase;
        s_pImgBase = 0;
    }
}

VLPStopwatch::~VLPStopwatch()
{
    s_iNum--;
    freeOriginImages();
}

long VLPStopwatch::selectPart(int x, int y)
{
    if (x >= s_rectStart.left() && x <= s_rectStart.right()
        && y >= s_rectStart.top() && y <= s_rectStart.bottom()) {
        m_part = SP_START;
        return 1;
    }
    if (x >= s_rectReset.left() && x <= s_rectReset.right()
        && y >= s_rectReset.top() && y <= s_rectReset.bottom()) {
        m_part = SP_RESET;
        return 1;
    }
    m_part = SP_NONE;
    return 0;
}

/* The points of an ellipse start at 3 o'clock and go against the clock. */
void VLPStopwatch::redraw()
{
    QPixmap pix(s_pImgBase->size());
    QPainter p(&pix);
    p.setBrush(Qt::NoBrush);

    int n = s_pntArraySmall.size();
    int i = n - (int)((double)(m_lTime % s_iSmallTurn) / s_iSmallTurn * n);
    i = (i + n / 4) % n;
    p.setPen(Qt::black);
    p.drawLine(s_pntSmall, s_pntArraySmall[i]);

    n = s_pntArrayBig.size();
    i = n - (int)((double)(m_lTime % s_iBigTurn) / s_iBigTurn * n);
    i = (i + n / 4) % n;
    p.setPen(Qt::blue);
    p.drawLine(s_pntBig, s_pntArrayBig[i]);
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(TRUE);
    paintTransImage(*s_pImgBase, *m_pImage, 1, 0, 0, -1, -1);
}

void VLPStopwatch::reset()
{
    qDebug("[%s:%d]%s", "utensil/vlpstopwatch.cpp", 222, "reset");
    m_lTime = 0;
    m_lShown = 0;
    redraw();
}

/* A button is let go. */
void VLPStopwatch::endMoveSelectedPart(int, int)
{
    if (m_part == SP_START)
        startOrStop();
    else if (m_part == SP_RESET)
        reset();
}

void VLPStopwatch::timeChanged(long ms)
{
    if (m_status != SS_RUNNING)
        return;
    m_lTime += ms;
    if (m_lTime >= s_iSmallTurn)
        reset();
    m_lShown = m_lTime;
    redraw();
}

void VLPStopwatch::loadOriginImages()
{
    if (!s_pImgBase) {
        s_pImgBase = new QImage;
        loadResImg(*s_pImgBase, "tingbiao", 1);
        s_pntArrayBig.makeEllipse(s_pntBig.x() - 58, s_pntBig.y() - 58, 116, 116);
        s_pntArrayBig2.makeEllipse(s_pntBig.x() - 29, s_pntBig.y() - 29, 58, 58);
        s_pntArraySmall.makeEllipse(s_pntSmall.x() - 18, s_pntSmall.y() - 18, 36, 36);
    }
}

VLPStopwatch::VLPStopwatch(int x, int y)
    : VLPUtensil(UT_STOPWATCH, x, y)
{
    s_iNum++;
    loadOriginImages();
    m_part = SP_NONE;
    m_status = SS_STOPPED;
    reset();
    redraw();
    mainImageChanged();
}

void VLPStopwatch::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_status = (STOPWATCH_STATUS)list[n++].toInt();
    m_lTime = list[n++].toLong();
    redraw();
}

void VLPStopwatch::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_status));
    list.append(QString::number(m_lTime));
}
