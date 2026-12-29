// The area that several inequalities describe.

#include "dmscolors.h"
#include "dmscolortable.h"
#include "dmsnames.h"
#include <iostream>     // vendor: not used

#include <math.h>
#include <stdlib.h>

#include <qbrush.h>
#include <qcanvas.h>
#include <qcstring.h>
#include <qpainter.h>
#include <qpen.h>
#include <qpointarray.h>
#include <qpushbutton.h>
#include <qtimer.h>

#include "dmathview.h"
#include "dmsbaseattribute.h"
#include "dmsgeometry.h"
#include "dmsgiacfunction.h"
#include "dmsglobals.h"
#include "dmsinequalarea.h"
#include "dmsline.h"
#include "dmspanelpushbutton.h"
#include "dmspoint.h"
#include "dmstext.h"
#include "dmstypes.h"
#include "dmszline.h"
#include "dmshostinit.h"

void DMSInequalArea::drawregion()
{
    double a = m_508->m_0;
    double b = m_508->m_16;
    m_576 = QString(m_508->m_8) + "*x+";
    m_576 += QString(m_508->m_24) + "*y+";
    m_576 += QString(m_508->m_40);
    for (int i = 0; i < (int)m_388.count(); i++) {
        DMSCoffList *coff = m_388.at(i);
        double a = coff->m_0;
        double b = coff->m_16;
        double c = coff->m_32;
        int type;
        double x1, y1, x2, y2;
        if (a == 0) {
            if (b == 0)
                break;
            type = coff->m_44;
            y2 = c / b;
            y1 = y2;
            x1 = -1;
            x2 = 1;
        } else {
            type = coff->m_44;
            if (b == 0) {
                x2 = c / a;
                x1 = x2;
                y1 = -1;
                y2 = 1;
            } else {
                x1 = 1;
                y1 = (c - a) / b;
                x2 = -1;
                y2 = (c + a) / b;
            }
        }
        DMSPoint *p1 = new DMSPoint(canvas());
        p1->setDmsHide(false);
        p1->m_412 = 0;
        m_452.append(p1);
        p1->setXY(XtoScreenX(x1), YtoScreenY(y1), true);
        DMSPoint *p2 = new DMSPoint(canvas());
        p2->setDmsHide(false);
        p2->m_412 = 0;
        m_452.append(p2);
        p2->setXY(XtoScreenX(x2), YtoScreenY(y2), true);
        DMSZLine *line = new DMSZLine(canvas());
        m_356.append(line);
        line->setStartPoint(p1);
        line->setEndPoint(p2);
        line->setDmsHide(true);
        ((DMSBaseAttribute *)line)->m_80 = 0;
        switch (type) {
        case 1:
            line->setDmsNameStr(QString(coff->m_8) + "*x+" + QString(coff->m_24) + "*y≥" + QString(coff->m_40));
            break;
        case -1:
            line->setDmsNameStr(QString(coff->m_8) + "*x+" + QString(coff->m_24) + "*y≤" + QString(coff->m_40));
            break;
        default:
            line->setDmsNameStr(QString(coff->m_8) + "*x+" + QString(coff->m_24) + "*y＝" + QString(coff->m_40));
            break;
        }
    }
    m_504 = new DMSText(canvas());
    m_504->setDmsHide(false);
    tag_CDMSPOINT *maxPoint = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
    tag_CDMSPOINT *minPoint = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
    if (fabs(a) < 1e-10 && fabs(b) < 1e-10) {
        m_504->setText(tr("目标函数为：") + m_576 + "\n" + tr("目标函数最大值为：") + QString(m_508->m_40) + "\n"
            + tr("目标函数最小值为：") + QString(m_508->m_40));
        m_528->AddToRel(this);
        setModified(true);
        return;
    }
    QString str("[");
    for (int i = 0; i < (int)m_388.count(); i++) {
        DMSCoffList *coff = m_388.at(i);
        str += "[" + QString(coff->m_8) + "," + QString(coff->m_24) + "," + QString::number(coff->m_44) + ","
            + QString(coff->m_40) + "],";
    }
    str.replace(str.length() - 1, 1, "]");
    str += ",[" + QString(m_508->m_8) + "," + QString(m_508->m_24) + "," + QString(m_508->m_40) + "],";
    QString maxStr = str + "1";
    QString minStr = str + "0";
    double maxValue, minValue;
    std::string minText, maxText;
    m_568 = DMSGiacFunction::LinearPlanningCAS(maxPoint, minPoint, &maxValue, &minValue, maxStr.latin1(), minStr.latin1(),
        &maxText, &minText);
    switch (m_568) {
    case 1:
        m_512 = new DMSPoint(canvas());
        m_512->m_412 = 0;
        m_512->setDmsColor(Qt::darkBlue);
        m_512->setXY(XtoScreenX(maxPoint->x), YtoScreenY(maxPoint->y), true);
        m_516 = new DMSPoint(canvas());
        m_516->m_412 = 0;
        m_516->setDmsColor(Qt::darkCyan);
        m_516->setXY(XtoScreenX(minPoint->x), YtoScreenY(minPoint->y), true);
        m_516->setDmsHide(false);
        m_512->setDmsHide(false);
        m_512->setDmsNameStr("最大值点");
        m_516->setDmsNameStr("最小值点");
        m_512->setDmsHideName(false);
        m_516->setDmsHideName(false);
        m_504->setText(tr("目标函数为：") + m_576 + "\n" + tr("目标函数最大值为：") + maxText.c_str() + "\n"
            + tr("目标函数最小值为：") + minText.c_str());
        break;
    case 2:
        m_512 = 0;
        m_516 = new DMSPoint(canvas());
        m_516->m_412 = 0;
        m_516->setDmsColor(Qt::darkCyan);
        m_516->setXY(XtoScreenX(minPoint->x), YtoScreenY(minPoint->y), true);
        m_516->setDmsHide(false);
        m_516->setDmsNameStr("最小值点");
        m_516->setDmsHideName(false);
        m_504->setText(tr("目标函数为：") + m_576 + "\n" + tr("目标函数没有最大值!") + "\n"
            + tr("目标函数最小值为：") + minText.c_str());
        break;
    case 3:
        m_516 = 0;
        m_512 = new DMSPoint(canvas());
        m_512->setDmsColor(Qt::darkBlue);
        m_512->m_412 = 0;
        m_512->setXY(XtoScreenX(maxPoint->x), YtoScreenY(maxPoint->y), true);
        m_512->setDmsHide(false);
        m_512->setDmsNameStr("最大值点");
        m_512->setDmsHideName(false);
        m_504->setText(tr("目标函数为：") + m_576 + "\n" + tr("目标函数最大值为：") + maxText.c_str() + "\n"
            + tr("目标函数无最小值"));
        break;
    case 4:
        m_512 = 0;
        m_516 = 0;
        m_504->setText(tr("目标函数为：") + m_576 + "\n" + tr("目标函数无解!"));
        break;
    }
    m_520 = new DMSZLine(canvas());
    m_520->m_80 = 0;
    a = m_508->m_0;
    b = m_508->m_16;
    double c = m_508->m_32;
    double x1, y1, x2, y2;
    if (a == 0) {
        y2 = c / b;
        y1 = y2;
        x1 = -1;
        x2 = 1;
    } else if (b != 0) {
        x1 = 1;
        y1 = (c - a) / b;
        x2 = -1;
        y2 = (c + a) / b;
    } else {
        x2 = c / a;
        x1 = x2;
        y1 = -1;
        y2 = 1;
    }
    DMSPoint *p1 = new DMSPoint(canvas());
    p1->setDmsHide(false);
    p1->setXY(XtoScreenX(x1), YtoScreenY(y1), true);
    m_452.append(p1);
    DMSPoint *p2 = new DMSPoint(canvas());
    p2->setDmsHide(false);
    m_452.append(p2);
    p2->setXY(XtoScreenX(x2), YtoScreenY(y2), true);
    m_564 = 0;
    m_520->setStartPoint(p1);
    m_520->setEndPoint(p2);
    m_520->setDmsHide(false);
    m_520->m_80 = 0;
    m_520->setDmsPen(QPen(Qt::blue, 1));
    m_520->setDmsNameStr(m_576);
    m_520->setDmsHideName(false);
    free(maxPoint);
    free(minPoint);
    m_528->AddToList(this);
    setModified(true);
}

void DMSInequalArea::drawShape(QPainter &painter)
{
    if (m_584 == 1)
        painter.drawPolyline(m_488);
    else
        painter.drawPolygon(m_488);
    if (m_572) {
        double k = m_520->getLinek();
        qDebug("slopek is=%f ", k);
        if (m_512) {
            double x, y;
            if (k != 1e+100) {
                double d = ScreenYtoY(m_512->m_376) - k * ScreenXtoX(m_512->m_368);
                x = ScreenXtoX(m_512->m_368 + 10);
                y = k * x + d;
            } else {
                x = ScreenXtoX(m_512->m_368);
                y = ScreenYtoY(m_512->m_376 + 10);
            }
            Tag_CDMSLine line;
            line.x1 = XtoScreenX(x);
            line.y1 = YtoScreenY(y);
            line.x2 = m_512->m_368;
            line.y2 = m_512->m_376;
            tag_CDMSPOINT p1;
            tag_CDMSPOINT p2;
            p1.x = 0;
            p1.y = 0;
            p2.x = 0;
            p2.y = 0;
            Line_two(line, &p1, &p2);
            painter.drawLine(dmsPix(p1.x), dmsPix(p1.y), dmsPix(p2.x), dmsPix(p2.y));
            qDebug("--->>sx is=%f ,sy=%f ,ex=%f.ey=%f", p1.x, p1.y, p2.x, p2.y);
        }
        if (m_516) {
            double x, y;
            if (k != 1e+100) {
                double d = ScreenYtoY(m_516->m_376) - k * ScreenXtoX(m_516->m_368);
                x = ScreenXtoX(m_516->m_368 + 10);
                y = k * x + d;
            } else {
                x = ScreenXtoX(m_516->m_368);
                y = ScreenYtoY(m_516->m_376 + 10);
            }
            Tag_CDMSLine line;
            line.x1 = XtoScreenX(x);
            line.y1 = YtoScreenY(y);
            line.x2 = m_516->m_368;
            line.y2 = m_516->m_376;
            tag_CDMSPOINT p1;
            tag_CDMSPOINT p2;
            p1.x = 0;
            p1.y = 0;
            p2.x = 0;
            p2.y = 0;
            Line_two(line, &p1, &p2);
            painter.drawLine(dmsPix(p1.x), dmsPix(p1.y), dmsPix(p2.x), dmsPix(p2.y));
            qDebug("--->>sx is=%f ,sy=%f ,ex=%f.ey=%f", p1.x, p1.y, p2.x, p2.y);
        }
    }
}

void DMSInequalArea::setDmsRelHide(bool ok)
{
}

void DMSInequalArea::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSBaseAttribute::loadBaseAttr(s);
}

void DMSInequalArea::saveBaseAttr(QDataStream &s)
{
    s << 1;
    DMSBaseAttribute::saveBaseAttr(s);
}

void DMSInequalArea::moveline()
{
    if (m_568 == 1)
        m_560->start(100);
}

void DMSInequalArea::draw(QPainter &painter)
{
    qDebug("DMSInequalArea::draw");
    painter.setPen(QPen(m_100));
    painter.setBrush(QBrush(m_112));
    drawShape(painter);
}

void DMSInequalArea::displayregions()
{
    m_556 = 0;
    if (m_524) {
        m_552->start(100);
        m_524->setDmsLineWidth(8);
    } else if (m_584 == 1) {
        m_552->start(100);
        setDmsLineWidth(5);
    } else if (m_572) {
        m_572 = false;
        hide();
    } else {
        m_572 = true;
        show();
    }
    if (canvas())
        canvas()->update();
}

void DMSInequalArea::FlashOnebyOne()
{
    if (m_584 == 1) {
        if (m_556 % 2 == 0)
            setDmsLineWidth(2);
        else
            setDmsLineWidth(5);
        m_556++;
        if (m_556 == 10) {
            m_552->stop();
            m_556 = 0;
            setDmsLineWidth(1);
        }
    } else {
        if (m_556 % 2 == 0)
            m_524->setDmsLineWidth(3);
        else
            m_524->setDmsLineWidth(8);
        m_556++;
        if (m_556 == 10) {
            m_552->stop();
            m_556 = 0;
            m_524->setDmsLineWidth(3);
        }
    }
    if (canvas())
        canvas()->update();
}

void DMSInequalArea::linemove()
{
    if (!m_516 || !m_512)
        return;
    if (m_564 == 0) {
        if (fabs(m_516->m_368 - m_512->m_368) > fabs(m_516->m_376 - m_512->m_376)) {
            m_520->m_368->setXY(m_520->m_368->m_368 - 1, m_520->m_368->m_376, true);
            m_520->m_372->setXY(m_520->m_372->m_368 - 1, m_520->m_372->m_376, true);
            if (m_520->m_372->m_368 <= m_516->m_368) {
                m_560->stop();
                m_564 = 1;
            }
        } else {
            m_520->m_368->setXY(m_520->m_368->m_368, m_520->m_368->m_376 + 1, true);
            m_520->m_372->setXY(m_520->m_372->m_368, m_520->m_372->m_376 + 1, true);
            if (m_520->m_372->m_376 >= m_516->m_376) {
                m_560->stop();
                m_564 = 1;
            }
        }
    } else if (m_564 == 1) {
        if (fabs(m_516->m_368 - m_512->m_368) > fabs(m_516->m_376 - m_512->m_376)) {
            m_520->m_368->setXY(m_520->m_368->m_368 + 1, m_520->m_368->m_376, true);
            m_520->m_372->setXY(m_520->m_372->m_368 + 1, m_520->m_372->m_376, true);
            if (m_520->m_372->m_368 >= m_512->m_368) {
                m_560->stop();
                m_564 = 0;
            }
        } else {
            m_520->m_368->setXY(m_520->m_368->m_368, m_520->m_368->m_376 - 1, true);
            m_520->m_372->setXY(m_520->m_372->m_368, m_520->m_372->m_376 - 1, true);
            if (m_520->m_372->m_376 <= m_512->m_376) {
                m_560->stop();
                m_564 = 0;
            }
        }
    }
    if (canvas())
        canvas()->update();
}

void DMSInequalArea::save(QDataStream &s)
{
    s << 1;
    s << (int)m_572;
    int n = m_388.count();
    s << n;
    for (int i = 0; i < n; i++)
        m_388.at(i)->save(s);
    DMSBaseAttribute::save(s);
}

DMSInequalArea::DMSInequalArea(QCanvas *canvas)
    : DMSBaseAttribute(canvas), QCanvasPolygon(canvas)
{
    m_508 = new DMSCoffList;
    m_508->m_0 = 1;
    m_508->m_16 = 1;
    m_508->m_32 = 0;
    m_508->m_44 = 0;
    m_508->m_8 = "1";
    m_508->m_24 = "1";
    m_508->m_40 = "0";
    m_356.setAutoDelete(true);
    m_420.setAutoDelete(true);
    m_388.setAutoDelete(true);
    m_452.setAutoDelete(true);
    setDmsPen(QPen(Qt::darkBlue, 1));
    setDmsBrush(QBrush(Qt::darkBlue, Dense4Pattern));
    setZ(10);
    m_544 = 0;
    m_548 = 0;
    m_500 = new DMSPanelPushbutton(m_pDMathView);
    connect(m_500->m_156, SIGNAL(clicked()), this, SLOT(displayregions()));
    m_500->setButtonText(tr("显示区域"));
    m_500->move(4, (int)DmsHeigth - 25);
    m_500->show();
    m_496 = new DMSPanelPushbutton(m_pDMathView);
    connect(m_496->m_156, SIGNAL(clicked()), this, SLOT(moveline()));
    m_496->setButtonText(tr("运动"));
    m_496->move(4, (int)(DmsHeigth - 50));
    m_496->show();
    m_496->hide();
    m_552 = new QTimer();
    connect(m_552, SIGNAL(timeout()), this, SLOT(FlashOnebyOne()));
    m_560 = new QTimer();
    connect(m_560, SIGNAL(timeout()), this, SLOT(linemove()));
    m_572 = true;
    m_580 = 5;
    m_524 = 0;
    m_520 = 0;
    m_528 = new DMSPoint(canvas);
    m_528->setXY(0, 0, true);
    setDmsHide(true);
    m_584 = 0;
    m_504 = 0;
    m_512 = 0;
    m_516 = 0;
    m_520 = 0;
    m_524 = 0;
}

DMSInequalArea::~DMSInequalArea()
{
    if (m_508) {
        delete m_508;
        m_508 = 0;
    }
    if (m_500) {
        delete m_500;
        m_500 = 0;
    }
    if (m_496) {
        delete m_496;
        m_496 = 0;
    }
    if (m_552) {
        delete m_552;
        m_552 = 0;
    }
    if (m_560) {
        delete m_560;
        m_560 = 0;
    }
    if (m_528) {
        delete m_528;
        m_528 = 0;
    }
    if (m_504) {
        delete m_504;
        m_504 = 0;
    }
    if (m_512) {
        delete m_512;
        m_512 = 0;
    }
    if (m_516) {
        delete m_516;
        m_516 = 0;
    }
    if (m_520) {
        delete m_520;
        m_520 = 0;
    }
    if (m_524) {
        delete m_524;
        m_524 = 0;
    }
    m_356.clear();
    m_420.clear();
    m_388.clear();
    m_452.clear();
}

void DMSInequalArea::ComputePoint()
{
    m_420.clear();
    QPointArray unused;
    QString str("[");
    for (int i = 0; i < (int)m_388.count(); i++) {
        DMSCoffList *coff = m_388.at(i);
        str += "[" + QString::number(coff->m_0) + "," + QString::number(coff->m_16) + "," + QString::number(coff->m_32) + "],";
    }
    double left = ScreenXtoX(0);
    double right = ScreenXtoX(gScreenWidth);
    double bottom = ScreenYtoY(gScreenHeight);
    double top = ScreenYtoY(0);
    str += "[1,0," + QString::number(left) + "],[1,0," + QString::number(right) + "],[0,1," + QString::number(bottom)
        + "],[0,1," + QString::number(top) + "]]";
    int error = 1;
    int count = 0;
    tag_CDMSPOINT *cross = DMSGiacFunction::LinearRegionCAS(str.latin1(), &error, &count);
    if (error == 0) {
        for (int i = 0; i < count; i++) {
            double x = cross[i].x;
            double y = cross[i].y;
            int n = 0;
            for (int j = 0; j < (int)m_388.count(); j++) {
                DMSCoffList *coff = m_388.at(j);
                double d = x * coff->m_0 + y * coff->m_16 - coff->m_32;
                int type = coff->m_44;
                if (fabs(d) < 1e-13)
                    d = 0;
                switch (type) {
                case 0:
                    if (d == 0)
                        n++;
                    break;
                case 1:
                    if (d >= 0)
                        n++;
                    break;
                case -1:
                    if (d <= 0)
                        n++;
                    break;
                }
            }
            if (n == (int)m_388.count()) {
                x = XtoScreenX(x);
                y = YtoScreenY(y);
                m_420.append(new QPoint(dmsPix(x), dmsPix(y)));
            }
        }
        int n = m_420.count();
        if (n >= 2) {
            tag_CDMSPOINT *points = (tag_CDMSPOINT *)malloc(n * sizeof(tag_CDMSPOINT));
            for (int i = 0; i < n; i++) {
                QPoint *p = m_420.at(i);
                double x = ScreenXtoX(p->x());
                double y = ScreenYtoY(p->y());
                points[i].x = x;
                points[i].y = y;
            }
            m_584 = compositor(points, n);
            qDebug("-----------compositor end flagline=%d", m_584);
            QPointArray array(n + 1);
            int x, y;
            for (int i = 0; i < n; i++) {
                x = dmsPix(XtoScreenX(points[i].x));
                y = dmsPix(YtoScreenY(points[i].y));
                if (x > 10000)
                    x = 10000;
                if (y > 10000)
                    y = 10000;
                if (x < -10000)
                    x = -10000;
                if (y < -10000)
                    y = -10000;
                array.setPoint(i, x, y);
            }
            array.setPoint(n, x + 2, y);
            m_488 = array;
            setPoints(m_488);
            qDebug("wwwwwwwwwwwwwwwwwwwwwwwwwwwwwww");
            for (int i = 0; i < (int)m_488.size(); i++)
                qDebug("%d   %d", m_488.at(i).x(), m_488.at(i).y());
            free(points);
            free(cross);
        } else {
            if (!m_524)
                m_524 = new DMSPoint(canvas());
            m_524->m_412 = 0;
            m_524->setDmsHide(true);
            m_524->setDmsNameStr("可行点");
            QPoint *p = m_420.at(0);
            m_524->setXY(p->x(), p->y(), true);
        }
    }
}

void DMSInequalArea::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int on = 0;
        s >> on;
        m_572 = on == 1;
        int n = 0;
        s >> n;
        for (int i = 0; i < n; i++) {
            DMSCoffList *coff = new DMSCoffList;
            coff->load(s);
            m_388.append(coff);
        }
    }
    DMSBaseAttribute::load(s);
    drawregion();
}
