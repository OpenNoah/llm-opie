// Parabolas: base class, by focus and directrix, by focus and two points of the directrix.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qpainter.h>

#include "dmsparabola.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsline.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmstracepixmap.h"

#include "dmshostinit.h"

void DMSParabola::save(QDataStream &s)
{
    s << 1;             // version
    DMSConicBase::save(s);
}

void DMSParabola::compute()
{
    ComputePoint();
    computXXX();
    double a[6];
    tag_CDMSPOINT center HOST_ZERO;
    double angle;
    ConvertConicToStandardConic(m_356, a, &angle, &center);
    if (dmsNameShown() && dmsNameItem()) {
        QCanvasItem *name = dmsNameItem();
        name->setX(XtoScreenX(center.x));
        name->setY(YtoScreenY(center.y));
    }
    if (dmsHideExp()) {
        switch (m_72) {
        case 1:
            setExpression(FormExpression1(conic()));
            break;
        case 0:
            setExpression(FormExpression(conic().a));
            break;
        default:
            setExpression(FormExpression(conic().a));
            break;
        }
        setFormulaPos(dmsInt(XtoScreenX(center.x) + 16), dmsInt(YtoScreenY(center.y)));
    }
    setModified(false);
}

// Standard form if the axes are parallel to those of the coordinates, else ax^2+bxy+cy^2+dx+ey+f=0. Changes p to the
// simplified coefficients.
QString DMSParabola::FormExpression(double *p)
{
    const QString names[6] = { "x^2", "y^2", "", "xy", "x", "y" };
    QString exp;
    char text[HOST_TEXT(200)];
    char number[HOST_TEXT(100)];    // written, not used
    Tag_CDMSLine line;
    tag_CDMSCONIC c HOST_ZERO;      // vendor: SymplifyCoeffOfConic() copies the unset type
    tag_CDMSPOINT focus;
    tag_CDMSPOINT vertex;
    memcpy(c.a, p, sizeof(c.a));
    c = SymplifyCoeffOfConic(c);
    memcpy(p, c.a, sizeof(c.a));
    int form = 0;
    c.type = CONIC_PARABOLA;
    GetParabolaParametersEquation(c, &focus, &line, &vertex, &form);
    if (form) {
        char *s[3] = { 0, 0, 0 };
        if (form == 1) {
            sprintf(text, "(y%s)^2=2*%s*(x%s)",
                    ChangeMinusstring(&s[0], (char *)PointSavePos(vertex.y).latin1()),
                    AddBracketToString(&s[1], (char *)PointSavePos(2 * (focus.x - vertex.x)).latin1()),
                    ChangeMinusstring(&s[2], (char *)PointSavePos(vertex.x).latin1()));
        } else if (form == 2) {
            sprintf(text, "(x%s)^2=2*%s*(y%s)",
                    ChangeMinusstring(&s[0], (char *)PointSavePos(vertex.x).latin1()),
                    AddBracketToString(&s[1], (char *)PointSavePos(2 * (focus.y - vertex.y)).latin1()),
                    ChangeMinusstring(&s[2], (char *)PointSavePos(vertex.y).latin1()));
        }
        for (int i = 0; i < 3; i++) {
            if (s[i])
                free(s[i]);
        }
        exp += QString(text);
    } else {
        if (fabs(p[0]) >= 0.01) {
            exp += PointSavePos(p[0]);
            exp += names[0];
        }
        if (fabs(2 * p[3]) >= 0.01) {
            if (p[3] > 0)
                exp += QString("+");
            exp += PointSavePos(2 * p[3]);
            exp += names[3];
        }
        if (fabs(p[1]) >= 0.01) {
            if (p[1] > 0)
                exp += QString("+");
            exp += PointSavePos(p[1]);
            exp += names[1];
        }
        if (fabs(2 * p[4]) >= 0.01) {
            if (p[4] > 0)
                exp += QString("+");
            exp += PointSavePos(2 * p[4]);
            exp += names[4];
        }
        if (fabs(2 * p[5]) >= 0.01) {
            if (p[5] > 0)
                exp += QString("+");
            exp += PointSavePos(2 * p[5]);
            exp += names[5];
        }
        if (fabs(p[2]) >= 0.01) {
            if (p[2] > 0)
                exp += QString("+");
            sprintf(number, "%.2f", p[2]);
            exp += PointSavePos(p[2]);
            exp += names[2];
        }
        exp += QString("=0");
    }
    return exp;
}

// The parameters: vertex and focus.
QString DMSParabola::FormExpression1(tag_CDMSCONIC c)
{
    QString exp;
    char text[HOST_TEXT(200)];
    Tag_CDMSLine line;
    tag_CDMSPOINT focus;
    tag_CDMSPOINT vertex;
    int form = 0;
    GetParabolaParametersEquation(c, &focus, &line, &vertex, &form);
    exp += QObject::tr("顶点:");
    sprintf(text, "(%s,%s)\n", PointSavePos(vertex.x).latin1(), PointSavePos(vertex.y).latin1());
    exp += QString(text);
    exp += QObject::tr("焦点:");
    sprintf(text, "(%s,%s)", PointSavePos(focus.x).latin1(), PointSavePos(focus.y).latin1());
    exp += QString(text);
    return exp;
}

DMSParabolaFocusLine::DMSParabolaFocusLine(QCanvas *canvas)
    : DMSParabola(canvas)
{
    m_764 = 0;
    m_768 = 0;
    DMSBaseAttribute::setDmsColor(s_colorParabolaFocusLine);
    m_772 = 0;
}

DMSParabolaFocusOnLinePoint::DMSParabolaFocusOnLinePoint(QCanvas *canvas)
    : DMSParabola(canvas)
{
    m_764 = 0;
    m_768 = 0;
    m_772 = 0;
}

DMSParabola::DMSParabola(QCanvas *canvas)
    : DMSConicBase(canvas)
{
    m_360 = QPointArray(20);
    m_760 = true;
    DMSBaseAttribute::setDmsColor(s_colorParabola);
    DMSBaseAttribute::setDmsLineWidth(1);
}

DMSParabolaFocusLine::~DMSParabolaFocusLine()
{
    if (m_764)
        m_764->RemovefromList(this);
    if (m_768)
        m_768->RemoveFromRel(this);
}

DMSParabolaFocusOnLinePoint::~DMSParabolaFocusOnLinePoint()
{
    if (m_764)
        m_764->RemovefromList(this);
    if (m_768)
        m_768->RemovefromList(this);
    if (m_772)
        m_772->RemovefromList(this);
}

DMSParabola::~DMSParabola()
{
    hide();
}

void DMSParabola::computXXX()
{
    if (!m_760) {
        for (int i = 0; i < 20; i++)
            m_360.setPoint(i, 0, 0);
        return;
    }
    myBezier(m_376, m_440, 0);
    for (int i = 0; i < 20; i++)
        m_360.setPoint(i, fround(m_440[i].x), fround(m_440[i].y));
    setPoints(m_360);
}

void DMSParabola::draw(QPainter &p)
{
    p.setPen(dmsPen());
    p.setBrush(QBrush(Qt::NoBrush));
    drawShape(p);
    if (dmsTrace() && m_pTracePixmap) {
        QPainter painter;
        painter.setPen(dmsPen());       // no effect, begin() sets the defaults (vendor)
        painter.setBrush(dmsBrush());
        painter.begin(m_pTracePixmap->getPixmap());
        if (m_356->type == CONIC_PARABOLA)
            painter.drawPolyline(m_360, 0, m_360.size());
        painter.end();
    }
}

void DMSParabola::drawShape(QPainter &p)
{
    if (m_356->type == CONIC_PARABOLA)
        p.drawPolyline(m_360, 0, m_360.size());
}

bool DMSParabolaFocusOnLinePoint::isOnParabola(QPoint &pos)
{
    if (!m_764 || !m_768 || !m_772)
        return false;
    float d = sqrtf(pow(m_764->x() - pos.x(), 2) + pow(m_764->y() - pos.y(), 2));
    tag_CDMSPOINT p, p1, p2;
    p.x = ScreenXtoX(pos.x());
    p.y = ScreenYtoY(pos.y());
    p1.x = ScreenXtoX(m_768->m_368);
    p1.y = ScreenYtoY(m_768->m_376);
    p2.x = ScreenXtoX(m_772->m_368);
    p2.y = ScreenYtoY(m_772->m_376);
    Tag_CDMSLine line = Coefficient_two(p1, p2);
    if (fabs(LinePointdistance(line, p) * DmsZoom - d) < 5)
        return true;
    return false;
}

// blinks red and blue
void DMSParabola::timerEvent(QTimerEvent *)
{
    int count = dmsBlinks();
    if (count & 1)
        setDmsColor(Qt::red);
    else
        setDmsColor(Qt::blue);
    count--;
    setDmsBlinks(count);
    if (count <= 0) {
        killTimers();
        setDmsPen(m_40);
        setDmsBlinks(0);
    }
    if (canvas())
        canvas()->update();
}

bool DMSParabolaFocusLine::isOnParabola(QPoint &pos)
{
#ifndef __mips__
    if (!m_764 || !m_768 || !m_768->m_368 || !m_768->m_372)     // vendor: reads address 0
        return false;
#endif
    bool on = false;
    if (m_764 || m_768) {
        float d = sqrtf(pow(m_764->x() - pos.x(), 2) + pow(m_764->y() - pos.y(), 2));
        tag_CDMSPOINT p, p1, p2;
        p.x = ScreenXtoX(pos.x());
        p.y = ScreenYtoY(pos.y());
        p1.x = ScreenXtoX(m_768->m_368->m_368);
        p1.y = ScreenYtoY(m_768->m_368->m_376);
        p2.x = ScreenXtoX(m_768->m_372->m_368);
        p2.y = ScreenYtoY(m_768->m_372->m_376);
        Tag_CDMSLine line = Coefficient_two(p1, p2);
        on = fabs(LinePointdistance(line, p) * DmsZoom - d) < 5;
    }
    return on;
}

void DMSParabolaFocusLine::load(QDataStream &s)
{
    int version, id;
    s >> version;
    if (version > 0) {
        s >> id;
        DMSPoint *point = (DMSPoint *)m_pDMSObjectList->find(id);
        if (!point) {
            bLoadSuccess = false;
            qWarning("load DMSParabolaFocusLine Focus Point!!!");
            return;
        }
        m_764 = point;
        m_772 = 1;
        point->AddToList(this);
        s >> id;
        DMSBaseAttribute *line = m_pDMSObjectList->find(id);
        if (!line) {
            bLoadSuccess = false;
            qWarning("load DMSParabolaFocusLine direct Line !!!");
            return;
        }
        m_768 = (DMSLine *)line;
        m_772 = 2;
        line->AddToRel(this);
    }
    DMSParabola::load(s);
}

void DMSParabolaFocusOnLinePoint::load(QDataStream &s)
{
    int version, id;
    s >> version;
    if (version > 0) {
        s >> id;
        DMSPoint *point = (DMSPoint *)m_pDMSObjectList->find(id);
        if (!point) {
            bLoadSuccess = false;
            qWarning("load DMSParabolaFocusOnLinePoint Focus Point!!!");
            return;
        }
        m_764 = point;
        point->AddToList(this);
        s >> id;
        point = (DMSPoint *)m_pDMSObjectList->find(id);
        if (!point) {
            bLoadSuccess = false;
            qWarning("load DMSParabolaFocusOnLinePoint first Point on Line !!!");
            return;
        }
        m_768 = point;
        point->AddToList(this);
        s >> id;
        point = (DMSPoint *)m_pDMSObjectList->find(id);
        if (!point) {
            bLoadSuccess = false;
            qWarning("load DMSParabolaFocusOnLinePoint second Point on Line !!!");
            return;
        }
        m_772 = point;
        point->AddToList(this);
        point->setModified(true);
    }
    DMSParabola::load(s);
}

void DMSParabola::load(QDataStream &s)
{
    int version;
    s >> version;
    DMSConicBase::load(s);
    drawParabola();
    if (dmsShown())
        show();
}

void DMSParabola::drawParabola()
{
    compute();
    if (canvas())
        canvas()->setAllChanged();
}

void DMSParabolaFocusOnLinePoint::ComputePoint()
{
    if (!m_764 || !m_768 || !m_772) {
        m_356->type = CONIC_EMPTY;
        m_760 = false;
        setExist(false);
        return;
    }
    if (!m_764->dmsExist() || !m_768->dmsExist() || !m_772->dmsExist()) {
        setExist(false);
        return;
    }
    setExist(true);
    tag_CDMSPOINT p1, p2, p3;
    p1.x = m_764->m_368;
    p1.y = m_764->m_376;
    p1.x = ScreenXtoX(p1.x);
    p1.y = ScreenYtoY(p1.y);
    p2.x = m_768->m_368;
    p2.y = m_768->m_376;
    p2.x = ScreenXtoX(p2.x);
    p2.y = ScreenYtoY(p2.y);
    p3.x = m_772->m_368;
    p3.y = m_772->m_376;
    p3.x = ScreenXtoX(p3.x);
    p3.y = ScreenYtoY(p3.y);
    int ok = 0;
    tag_CDMSCONIC c = Matrix_of_parabolic(p1, p2, p3, &ok);
    if (ok == 1) {
        tag_CDMSPOINTLIST list = GetPointOnConic(&c);
        memcpy(m_356, &c, sizeof(c));
        if (list.count == 4) {
            for (int i = 0; i < 4; i++) {
                if (list.point[i].x > 1000000 || list.point[i].x < -1000000 || list.point[i].y > 1000000
                    || list.point[i].y < -1000000)
                    goto fail;
            }
            m_760 = true;
            for (int i = 0; i < 4; i++) {
                m_376[i].x = XtoScreenX(list.point[i].x);
                m_376[i].y = YtoScreenY(list.point[i].y);
            }
            return;
        }
    }
fail:
    m_356->type = CONIC_EMPTY;
    m_760 = false;
    setExist(false);
}

void DMSParabolaFocusLine::ComputePoint()
{
    if (!m_764 || !m_768) {
        m_356->type = CONIC_EMPTY;
        m_760 = false;
        setExist(false);
        return;
    }
    if (m_764->dmsExist() && m_768->dmsExist()) {
        setExist(true);
        double x1, y1, x2, y2;
        if (m_768->m_368) {
            x1 = m_768->m_368->m_368;
            y1 = m_768->m_368->m_376;
        } else {
            x1 = m_768->m_416;
            y1 = m_768->m_424;
        }
        if (m_768->m_372) {
            x2 = m_768->m_372->m_368;
            y2 = m_768->m_372->m_376;
        } else {
            x2 = m_768->m_432;
            y2 = m_768->m_440;
        }
        tag_CDMSPOINT p1, p2, p3;
        p1.x = m_764->m_368;
        p1.y = m_764->m_376;
        p1.x = ScreenXtoX(p1.x);
        p1.y = ScreenYtoY(p1.y);
        p2.x = ScreenXtoX(x1);
        p2.y = ScreenYtoY(y1);
        p3.x = ScreenXtoX(x2);
        p3.y = ScreenYtoY(y2);
        int ok = 0;
        tag_CDMSCONIC c = Matrix_of_parabolic(p1, p2, p3, &ok);
        if (ok == 1) {
            tag_CDMSPOINTLIST list = GetPointOnConic(&c);
            memcpy(m_356, &c, sizeof(c));
            if (list.count == 4) {
                for (int i = 0; i < 4; i++) {
                    if (list.point[i].x > 1000000 || list.point[i].x < -1000000 || list.point[i].y > 1000000
                        || list.point[i].y < -1000000)
                        goto fail;
                }
                m_760 = true;
                for (int i = 0; i < 4; i++) {
                    m_376[i].x = XtoScreenX(list.point[i].x);
                    m_376[i].y = YtoScreenY(list.point[i].y);
                }
                return;
            }
        }
        fail:
        m_356->type = CONIC_EMPTY;
        m_760 = false;
        setExist(false);
    } else {
        setExist(false);
        return;
    }
}

void DMSParabolaFocusOnLinePoint::save(QDataStream &s)
{
    s << 1;             // version
    s << m_764->m_76;
    s << m_768->m_76;
    s << m_772->m_76;
    DMSParabola::save(s);
}

void DMSParabolaFocusLine::save(QDataStream &s)
{
    s << 1;             // version
    s << m_764->m_76;
    s << m_768->m_76;
    DMSParabola::save(s);
}

// Vendor: subtracts pi / 2 from the slope of the directrix, not from its angle.
double DMSParabolaFocusLine::getParabolaAngle()
{
#ifndef __mips__
    if (!m_768->m_368 || !m_768->m_372)     // vendor: reads address 0
        return 0;
#endif
    Tag_CDMSLine line HOST_ZERO;
    line.x1 = ScreenXtoX(m_768->m_368->m_368);
    line.y1 = ScreenYtoY(m_768->m_368->m_376);
    line.x2 = ScreenXtoX(m_768->m_372->m_368);
    line.y2 = ScreenYtoY(m_768->m_372->m_376);
    if (fabs(line.x1 - line.x2) < 0.01)
        return 0;
    return Slope(line) - M_PI / 2;
}

double DMSParabolaFocusLine::getParabolaP()
{
#ifndef __mips__
    if (!m_768->m_368 || !m_768->m_372)     // vendor: reads address 0
        return 1;
#endif
    Tag_CDMSLine line HOST_ZERO;
    line.x1 = ScreenXtoX(m_768->m_368->m_368);
    line.y1 = ScreenYtoY(m_768->m_368->m_376);
    line.x2 = ScreenXtoX(m_768->m_372->m_368);
    line.y2 = ScreenYtoY(m_768->m_372->m_376);
    return 2 * LinePointdistance(line, m_356->center);
}

// Vendor: subtracts pi / 2 from the slope of the directrix, not from its angle.
double DMSParabolaFocusOnLinePoint::getParabolaAngle()
{
    Tag_CDMSLine line HOST_ZERO;
    line.x1 = ScreenXtoX(m_768->m_368);
    line.y1 = ScreenYtoY(m_768->m_376);
    line.x2 = ScreenXtoX(m_772->m_368);
    line.y2 = ScreenYtoY(m_772->m_376);
    if (fabs(line.x1 - line.x2) < 0.01)
        return 0;
    return Slope(line) - M_PI / 2;
}

double DMSParabolaFocusOnLinePoint::getParabolaP()
{
    Tag_CDMSLine line HOST_ZERO;
    line.x1 = ScreenXtoX(m_768->m_368);
    line.y1 = ScreenYtoY(m_768->m_376);
    line.x2 = ScreenXtoX(m_772->m_368);
    line.y2 = ScreenYtoY(m_772->m_376);
    return 2 * LinePointdistance(line, m_356->center);
}

void DMSParabola::updateItem()
{
    if (visible())
        show();
    else
        hide();
}

void DMSParabolaFocusLine::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSParabola::saveBaseAttr(s);
}

void DMSParabolaFocusOnLinePoint::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSParabola::saveBaseAttr(s);
}

void DMSParabola::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSConicBase::saveBaseAttr(s);
}

void DMSParabolaFocusLine::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSParabola::loadBaseAttr(s);
}

void DMSParabolaFocusOnLinePoint::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSParabola::loadBaseAttr(s);
}

void DMSParabola::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSConicBase::loadBaseAttr(s);
}

void DMSParabola::AnimateFocus(int count, int interval)
{
    setDmsBlinks(count);
    m_40 = dmsPen();
    startTimer(interval);
}

void DMSParabola::setParabolaStruct(tag_CDMSCONIC *c)
{
    *m_356 = *c;
}

// A point of the curve on the screen, (0, 0) if there is none with this number.
tag_CDMSPOINT DMSParabola::getPoint(int index)
{
    tag_CDMSPOINT p;
    if (m_760 && index < (int)m_360.size()) {
        p.x = m_440[index].x;
        p.y = m_440[index].y;
    } else {
        p.x = 0;
        p.y = 0;
    }
    return p;
}
