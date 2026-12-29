// Linear programming: the constraints as lines, the region between them and the best corner.

#include "dmscolors.h"
#include "dmscolortable.h"
#include "dmsnames.h"
#include <iostream>     // vendor: not used

#include <math.h>
#include <stdio.h>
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
#include "dmsline.h"
#include "dmslinearplanning.h"
#include "dmspanelpushbutton.h"
#include "dmspoint.h"
#include "dmstext.h"
#include "dmstypes.h"
#include "dmszline.h"
#include "mainwindow.h"
#include "dmshostinit.h"

void DMSLinearPlanning::drawShape(QPainter &painter)
{
    if (m_552 == 1)
        painter.drawPolyline(m_456);
    else
        painter.drawPolygon(m_456);
    if (m_540) {
        double k = m_488->getLinek();
        qDebug("slopek is=%f ", k);
        if (m_480) {
            double x, y;
            if (k != 1e+100) {
                double d = ScreenYtoY(m_480->m_376) - k * ScreenXtoX(m_480->m_368);
                x = ScreenXtoX(m_480->m_368 + 10);
                y = k * x + d;
            } else {
                x = ScreenXtoX(m_480->m_368);
                y = ScreenYtoY(m_480->m_376 + 10);
            }
            Tag_CDMSLine line;
            line.x1 = XtoScreenX(x);
            line.y1 = YtoScreenY(y);
            line.x2 = m_480->m_368;
            line.y2 = m_480->m_376;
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
        if (m_484) {
            double x, y;
            if (k != 1e+100) {
                double d = ScreenYtoY(m_484->m_376) - k * ScreenXtoX(m_484->m_368);
                x = ScreenXtoX(m_484->m_368 + 10);
                y = k * x + d;
            } else {
                x = ScreenXtoX(m_484->m_368);
                y = ScreenYtoY(m_484->m_376 + 10);
            }
            Tag_CDMSLine line;
            line.x1 = XtoScreenX(x);
            line.y1 = YtoScreenY(y);
            line.x2 = m_484->m_368;
            line.y2 = m_484->m_376;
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

int DMSLinearPlanning::rtti() const
{
    return 3216;
}

void DMSLinearPlanning::setDmsRelHide(bool ok)
{
}

void DMSCoffList::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_0;
        s >> m_8;
        s >> m_16;
        s >> m_24;
        s >> m_32;
        s >> m_40;
        s >> m_44;
    }
}

void DMSCoffList::save(QDataStream &s)
{
    s << 1;
    s << m_0;
    s << m_8;
    s << m_16;
    s << m_24;
    s << m_32;
    s << m_40;
    s << m_44;
}

void DMSLinearPlanning::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSBaseAttribute::loadBaseAttr(s);
}

void DMSLinearPlanning::saveBaseAttr(QDataStream &s)
{
    s << 1;
    DMSBaseAttribute::saveBaseAttr(s);
}

void DMSLinearPlanning::moveline()
{
    if (m_536 == 1)
        m_528->start(100);
}

void DMSLinearPlanning::draw(QPainter &painter)
{
    qDebug("DMSLinearPlanning::draw");
    painter.setPen(QPen(m_100));
    painter.setBrush(QBrush(m_112));
    drawShape(painter);
}

void DMSLinearPlanning::displayregions()
{
    m_524 = 0;
    printf("flagline=%d\n", m_552);
    if (m_492) {
        m_520->start(100);
        m_492->setDmsLineWidth(8);
    } else if (m_552 == 1) {
        m_520->start(100);
        setDmsLineWidth(5);
    } else if (m_540) {
        m_540 = false;
        hide();
    } else {
        m_540 = true;
        show();
    }
    if (canvas())
        canvas()->update();
}

void DMSLinearPlanning::FlashOnebyOne()
{
    if (m_552 == 1) {
        if (m_524 % 2 == 0)
            setDmsLineWidth(2);
        else
            setDmsLineWidth(5);
        m_524++;
        if (m_524 == 10) {
            m_520->stop();
            m_524 = 0;
            setDmsLineWidth(1);
        }
    } else {
        if (m_524 % 2 == 0)
            m_492->setDmsLineWidth(3);
        else
            m_492->setDmsLineWidth(8);
        m_524++;
        if (m_524 == 10) {
            m_520->stop();
            m_524 = 0;
            m_492->setDmsLineWidth(3);
        }
    }
    if (canvas())
        canvas()->update();
}

void DMSLinearPlanning::linemove()
{
    if (!m_484 || !m_480)
        return;
    if (m_532 == 0) {
        if (fabs(m_484->m_368 - m_480->m_368) > fabs(m_484->m_376 - m_480->m_376)) {
            m_488->m_368->setXY(m_488->m_368->m_368 - 1, m_488->m_368->m_376, true);
            m_488->m_372->setXY(m_488->m_372->m_368 - 1, m_488->m_372->m_376, true);
            if (m_488->m_372->m_368 <= m_484->m_368) {
                m_528->stop();
                m_532 = 1;
            }
        } else {
            m_488->m_368->setXY(m_488->m_368->m_368, m_488->m_368->m_376 + 1, true);
            m_488->m_372->setXY(m_488->m_372->m_368, m_488->m_372->m_376 + 1, true);
            if (m_488->m_372->m_376 >= m_484->m_376) {
                m_528->stop();
                m_532 = 1;
            }
        }
    } else if (m_532 == 1) {
        if (fabs(m_484->m_368 - m_480->m_368) > fabs(m_484->m_376 - m_480->m_376)) {
            m_488->m_368->setXY(m_488->m_368->m_368 + 1, m_488->m_368->m_376, true);
            m_488->m_372->setXY(m_488->m_372->m_368 + 1, m_488->m_372->m_376, true);
            if (m_488->m_372->m_368 >= m_480->m_368) {
                m_528->stop();
                m_532 = 0;
            }
        } else {
            m_488->m_368->setXY(m_488->m_368->m_368, m_488->m_368->m_376 - 1, true);
            m_488->m_372->setXY(m_488->m_372->m_368, m_488->m_372->m_376 - 1, true);
            if (m_488->m_372->m_376 <= m_480->m_376) {
                m_528->stop();
                m_532 = 0;
            }
        }
    }
    if (canvas())
        canvas()->update();
}

void DMSLinearPlanning::save(QDataStream &s)
{
    s << 1;
    s << (int)m_540;
    m_476->save(s);
    int n = m_388.count();
    s << n;
    for (int i = 0; i < n; i++)
        m_388.at(i)->save(s);
    DMSBaseAttribute::save(s);
}

DMSLinearPlanning::DMSLinearPlanning(QCanvas *canvas)
    : DMSBaseAttribute(canvas), QCanvasPolygon(canvas)
{
    m_356.setAutoDelete(true);
    m_420.setAutoDelete(true);
    setDmsPen(QPen(Qt::darkBlue, 1));
    setDmsBrush(QBrush(Qt::darkBlue, Dense4Pattern));
    setZ(10);
    m_512 = 0;
    m_516 = 0;
    m_468 = new DMSPanelPushbutton(m_pDMathView);
    connect(m_468->m_156, SIGNAL(clicked()), this, SLOT(displayregions()));
    m_468->setButtonText(tr("显示可行区域"));
    m_468->move(0, (int)DmsHeigth - 26);
    m_468->show();
    m_464 = new DMSPanelPushbutton(m_pDMathView);
    connect(m_464->m_156, SIGNAL(clicked()), this, SLOT(moveline()));
    m_464->setButtonText(tr("运动"));
    m_464->move(0, (int)(DmsHeigth - 52));
    m_464->show();
    m_464->hide();
    m_520 = new QTimer();
    connect(m_520, SIGNAL(timeout()), this, SLOT(FlashOnebyOne()));
    m_528 = new QTimer();
    connect(m_528, SIGNAL(timeout()), this, SLOT(linemove()));
    m_540 = true;
    m_548 = 5;
    m_492 = 0;
    m_488 = 0;
    m_496 = new DMSPoint(canvas);
    m_496->setXY(0, 0, true);
    setDmsHide(true);
    m_552 = 0;
}

DMSLinearPlanning::~DMSLinearPlanning()
{
    if (m_472)
        delete m_472;
    if (m_476)
        delete m_476;
    if (m_480)
        delete m_480;
    if (m_484)
        delete m_484;
    if (m_520)
        delete m_520;
    if (m_528)
        delete m_528;
    hide();
    if (m_464)
        delete m_464;
    if (m_468)
        delete m_468;
    m_356.clear();
    if (m_488)
        delete m_488;
    m_420.clear();
    m_pMainWin->m_416 = true;
    if (m_492)
        delete m_492;
    if (m_496)
        delete m_496;
}

void DMSLinearPlanning::ComputePoint()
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
    str += "[1,0," + QString::number(left) + "],[1,0," + QString::number(right) + "],[0,1," + QString::number(bottom) + "],[0,1," + QString::number(top) + "]]";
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
            for (uint i = 0; i < n; i++) {
                QPoint *p = m_420.at(i);
                double x = ScreenXtoX(p->x());
                double y = ScreenYtoY(p->y());
                points[i].x = x;
                points[i].y = y;
            }
            m_552 = compositor(points, n);
            qDebug("-----------compositor end flagline=%d", m_552);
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
            m_456 = array;
            setPoints(m_456);
            qDebug("wwwwwwwwwwwwwwwwwwwwwwwwwwwwwww");
            for (int i = 0; i < (int)m_456.size(); i++)
                qDebug("%d   %d", m_456.at(i).x(), m_456.at(i).y());
            free(points);
            free(cross);
        } else {
            if (!m_492) {
                m_492 = new DMSPoint(canvas());
                m_492->m_412 = 0;
                m_492->setDmsHide(true);
                m_492->setDmsNameStr("可行点");
            }
            QPoint *p = m_420.at(0);
            m_492->setXY(p->x(), p->y(), true);
        }
    }
}

void DMSLinearPlanning::drawregion()
{
    double a = m_476->m_0;
    double b = m_476->m_16;
    m_544 = QString(m_476->m_8) + "*x+" + QString(m_476->m_24) + "*y+" + QString(m_476->m_40);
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
        p1->setXY(XtoScreenX(x1), YtoScreenY(y1), true);
        DMSPoint *p2 = new DMSPoint(canvas());
        p2->setDmsHide(false);
        p2->m_412 = 0;
        p2->setXY(XtoScreenX(x2), YtoScreenY(y2), true);
        DMSZLine *line = new DMSZLine(canvas());
        m_356.append(line);
        line->setStartPoint(p1);
        line->setEndPoint(p2);
        line->setDmsHide(true);
        ((DMSBaseAttribute *)line)->m_80 = 0;
        if (type == 1)
            line->setDmsNameStr(QString(coff->m_8) + "*x+" + QString(coff->m_24) + "*y≥" + QString(coff->m_40));
        else if (type == -1)
            line->setDmsNameStr(QString(coff->m_8) + "*x+" + QString(coff->m_24) + "*y≤" + QString(coff->m_40));
        else
            line->setDmsNameStr(QString(coff->m_8) + "*x+" + QString(coff->m_24) + "*y＝" + QString(coff->m_40));
    }
    m_472 = new DMSText(canvas());
    m_472->setDmsHide(true);
    tag_CDMSPOINT *maxPoint = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
    tag_CDMSPOINT *minPoint = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
    if (fabs(a) < 1e-10 && fabs(b) < 1e-10) {
        m_472->setText(tr("目标函数为：") + m_544 + "\n" + tr("目标函数最大值为：") + QString(m_476->m_40) + "\n"
            + tr("目标函数最小值为：") + QString(m_476->m_40));
        m_496->AddToRel(this);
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
    str += ",[" + QString(m_476->m_8) + "," + QString(m_476->m_24) + "," + QString(m_476->m_40) + "],";
    QString maxStr = str + "1";
    QString minStr = str + "0";
    double maxValue, minValue;
    std::string minText, maxText;
    m_536 = DMSGiacFunction::LinearPlanningCAS(maxPoint, minPoint, &maxValue, &minValue, maxStr.latin1(), minStr.latin1(),
        &maxText, &minText);
    switch (m_536) {
    case 1:
        m_480 = new DMSPoint(canvas());
        m_480->m_412 = 0;
        m_480->setDmsColor(Qt::darkBlue);
        m_480->setXY(XtoScreenX(maxPoint->x), YtoScreenY(maxPoint->y), true);
        m_484 = new DMSPoint(canvas());
        m_484->m_412 = 0;
        m_484->setDmsColor(Qt::darkCyan);
        m_484->setXY(XtoScreenX(minPoint->x), YtoScreenY(minPoint->y), true);
        m_484->setDmsHide(true);
        m_480->setDmsHide(true);
        m_480->setDmsNameStr("最大值点");
        m_484->setDmsNameStr("最小值点");
        m_472->setText(tr("目标函数为：") + m_544 + "\n" + tr("目标函数最大值为：") + maxText.c_str() + "\n"
            + tr("目标函数最小值为：") + minText.c_str());
        break;
    case 2:
        m_480 = 0;
        m_484 = new DMSPoint(canvas());
        m_484->m_412 = 0;
        m_484->setDmsColor(Qt::darkCyan);
        m_484->setXY(XtoScreenX(minPoint->x), YtoScreenY(minPoint->y), true);
        m_484->setDmsHide(true);
        m_484->setDmsNameStr("最小值点");
        m_472->setText(tr("目标函数为：") + m_544 + "\n" + tr("目标函数没有最大值!") + "\n"
            + tr("目标函数最小值为：") + minText.c_str());
        break;
    case 3:
        m_484 = 0;
        m_480 = new DMSPoint(canvas());
        m_480->setDmsColor(Qt::darkBlue);
        m_480->m_412 = 0;
        m_480->setXY(XtoScreenX(maxPoint->x), YtoScreenY(maxPoint->y), true);
        m_480->setDmsHide(true);
        m_480->setDmsNameStr("最大值点");
        m_472->setText(tr("目标函数为：") + m_544 + "\n" + tr("目标函数最大值为：") + maxText.c_str() + "\n"
            + tr("目标函数无最小值"));
        break;
    case 4:
        m_480 = 0;
        m_484 = 0;
        m_472->setText(tr("目标函数为：") + m_544 + "\n" + tr("目标函数无解!"));
        break;
    }
    m_488 = new DMSZLine(canvas());
    m_488->m_80 = 0;
    a = m_476->m_0;
    b = m_476->m_16;
    double c = m_476->m_32;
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
    DMSPoint *p2 = new DMSPoint(canvas());
    p2->setDmsHide(false);
    p2->setXY(XtoScreenX(x2), YtoScreenY(y2), true);
    m_532 = 0;
    m_488->setStartPoint(p1);
    m_488->setEndPoint(p2);
    m_488->setDmsHide(true);
    m_488->m_80 = 0;
    m_488->setDmsPen(QPen(Qt::blue, 1));
    m_488->setDmsNameStr(m_544);
    m_488->setDmsHideName(false);
    free(maxPoint);
    free(minPoint);
    m_496->AddToList(this);
    setModified(true);
}

void DMSLinearPlanning::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int on = 0;
        s >> on;
        m_540 = on == 1;
        m_476 = new DMSCoffList;
        m_476->load(s);
        int n = 0;
        s >> n;
        for (int i = 0; i < n; i++) {
            DMSCoffList *coff = new DMSCoffList;
            coff->load(s);
            m_388.append(coff);
        }
    }
#ifndef __mips__
    if (version <= 0) {         // vendor: drawregion() uses m_476, which is not set
        bLoadSuccess = false;
        return;
    }
#endif
    DMSBaseAttribute::load(s);
    drawregion();
}
