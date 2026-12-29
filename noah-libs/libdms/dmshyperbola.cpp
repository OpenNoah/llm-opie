// Hyperbolas: base class, by foci and difference of the distances, by foci and a point.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qpainter.h>
#include <qregexp.h>

#include "dmshyperbola.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmspolygon.h"
#include "dmstracepixmap.h"
#include "dmsvariables.h"

#include "dmshostinit.h"

DMSHyperbolaFocusOnPoint::~DMSHyperbolaFocusOnPoint()
{
    if (m_1880)
        m_1880->RemovefromList(this);
    if (m_1884)
        m_1884->RemovefromList(this);
    if (m_1888)
        m_1888->RemovefromList(this);
}

DMSHyperbolaFocusLenght::~DMSHyperbolaFocusLenght()
{
    if (m_1880)
        m_1880->RemovefromList(this);
    if (m_1884)
        m_1884->RemovefromList(this);
}

DMSHyperbola::~DMSHyperbola()
{
    hide();
}

void DMSHyperbola::compute()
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
        if (!dmsExist())
            return;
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

// The points of the curve from the control points of its four parts.
void DMSHyperbola::computXXX()
{
    if (m_400) {
        tag_CDMSPOINT in[4], out[20];
        int i;
        in[0].x = m_408[0].x;
        in[0].y = m_408[0].y;
        in[1].x = m_408[1].x;
        in[1].y = m_408[1].y;
        in[2].x = m_408[2].x;
        in[2].y = m_408[2].y;
        in[3].x = m_408[3].x;
        in[3].y = m_408[3].y;
        myBezier(in, out, 0);
        for (i = 0; i < 19; i++) {
            m_664[18 - i].x = out[i].x;
            m_664[18 - i].y = out[i].y;
            m_368.setPoint(i, fround(out[i].x), fround(out[i].y));
        }
        m_368.setPoint(19, fround(out[19].x), fround(out[19].y));
        in[0].x = m_408[4].x;
        in[0].y = m_408[4].y;
        in[1].x = m_408[5].x;
        in[1].y = m_408[5].y;
        in[2].x = m_408[6].x;
        in[2].y = m_408[6].y;
        in[3].x = m_408[7].x;
        in[3].y = m_408[7].y;
        myBezier(in, out, 0);
        for (i = 0; i < 19; i++) {
            m_664[19 + i].x = out[i].x;
            m_664[19 + i].y = out[i].y;
            m_376.setPoint(i, fround(out[i].x), fround(out[i].y));
        }
        m_376.setPoint(19, fround(out[19].x), fround(out[19].y));
        in[0].x = m_408[8].x;
        in[0].y = m_408[8].y;
        in[1].x = m_408[9].x;
        in[1].y = m_408[9].y;
        in[2].x = m_408[10].x;
        in[2].y = m_408[10].y;
        in[3].x = m_408[11].x;
        in[3].y = m_408[11].y;
        myBezier(in, out, 0);
        for (i = 0; i < 19; i++) {
            m_664[56 - i].x = out[i].x;
            m_664[56 - i].y = out[i].y;
            m_384.setPoint(i, fround(out[i].x), fround(out[i].y));
        }
        m_384.setPoint(19, fround(out[19].x), fround(out[19].y));
        in[0].x = m_408[12].x;
        in[0].y = m_408[12].y;
        in[1].x = m_408[13].x;
        in[1].y = m_408[13].y;
        in[2].x = m_408[14].x;
        in[2].y = m_408[14].y;
        in[3].x = m_408[15].x;
        in[3].y = m_408[15].y;
        myBezier(in, out, 0);
        for (i = 0; i < 19; i++) {
            m_664[57 + i].x = out[i].x;
            m_664[57 + i].y = out[i].y;
            m_392.setPoint(i, fround(out[i].x), fround(out[i].y));
        }
        m_392.setPoint(19, fround(out[19].x), fround(out[19].y));
        for (i = 0; i < 76; i++)
            m_360.setPoint(i, fround(m_664[i].x), fround(m_664[i].y));
        DMSPolygon::RoundPointList(m_360);
        setPoints(m_360);
    } else {
        for (int i = 0; i < 76; i++)
            m_360.setPoint(i, 0, 0);
        return;
    }
}

DMSHyperbolaFocusOnPoint::DMSHyperbolaFocusOnPoint(QCanvas *canvas)
    : DMSHyperbola(canvas)
{
    m_1880 = 0;
    m_1884 = 0;
    m_1888 = 0;
}

DMSHyperbolaFocusLenght::DMSHyperbolaFocusLenght(QCanvas *canvas)
    : DMSHyperbola(canvas)
{
    m_1880 = 0;
    m_1884 = 0;
    m_1888 = 0;
    m_1896 = true;
    m_1916 = false;
    m_1908 = "";
    m_1900 = "";
    m_1912 = "";
}

DMSHyperbola::DMSHyperbola(QCanvas *canvas)
    : DMSConicBase(canvas)
{
    m_360 = QPointArray(76);
    m_368 = QPointArray(20);
    m_376 = QPointArray(20);
    m_384 = QPointArray(20);
    m_392 = QPointArray(20);
    m_400 = true;
}

// Standard form if the axes are parallel to those of the coordinates, else ax^2+bxy+cy^2+dx+ey+f=0. Changes p to the
// simplified coefficients.
QString DMSHyperbola::FormExpression(double *p)
{
    const QString names[6] = { "x^2", "y^2", "", "xy", "x", "y" };
    QString exp;
    char text[HOST_TEXT(200)];
    Tag_CDMSLine line[2];
    tag_CDMSCONIC c HOST_ZERO;      // vendor: SymplifyCoeffOfConic() copies the unset type
    tag_CDMSPOINT focus[2];
    tag_CDMSPOINT center;
    double ra, rb;
    memcpy(c.a, p, sizeof(c.a));
    c = SymplifyCoeffOfConic(c);
    memcpy(p, c.a, sizeof(c.a));
    int form = 0;
    c.type = CONIC_HYPERBOLA;
    GetHyperbolaParametersEquation(c, &ra, &rb, focus, line, &center, &form);
    if (form) {
        char *s[4];
        if (form == 1) {
            sprintf(text, "(x%s)^2/%s^2-(y%s)^2/%s^2=1",
                    ChangeMinusstring(&s[0], (char *)PointSavePos(center.x).latin1()),
                    AddBracketToString(&s[1], (char *)PointSavePos(ra).latin1()),
                    ChangeMinusstring(&s[2], (char *)PointSavePos(center.y).latin1()),
                    AddBracketToString(&s[3], (char *)PointSavePos(rb).latin1()));
        } else if (form == 2) {
            sprintf(text, "(y%s)^2/%s^2-(x%s)^2/%s^2=1",
                    ChangeMinusstring(&s[0], (char *)PointSavePos(center.y).latin1()),
                    AddBracketToString(&s[1], (char *)PointSavePos(ra).latin1()),
                    ChangeMinusstring(&s[2], (char *)PointSavePos(center.x).latin1()),
                    AddBracketToString(&s[3], (char *)PointSavePos(rb).latin1()));
        }
        for (int i = 0; i < 4; i++) {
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
            exp += PointSavePos(p[2]);
            exp += names[2];
        }
        exp += QString("=0");
    }
    return exp;
}

// The parameters: axes, centre and foci.
QString DMSHyperbola::FormExpression1(tag_CDMSCONIC c)
{
    QString exp;
    char text[HOST_TEXT(200)];
    Tag_CDMSLine line[2];
    tag_CDMSPOINT focus[2];
    tag_CDMSPOINT center;
    double ra, rb;
    int form = 0;
    GetHyperbolaParametersEquation(c, &ra, &rb, focus, line, &center, &form);
    exp = QObject::tr("实半轴长:");
    exp += PointSavePos(ra);
    exp += QString(";");
    exp += QObject::tr("虚半轴长:");
    exp += PointSavePos(rb);
    exp += QString("\n");
    exp += QObject::tr("中心:");
    sprintf(text, "(%s,%s)\n", PointSavePos(center.x).latin1(), PointSavePos(center.y).latin1());
    exp += QString(text);
    exp += QObject::tr("焦点:");
    sprintf(text, "[(%s,%s),(%s,%s)]", PointSavePos(focus[0].x).latin1(), PointSavePos(focus[0].y).latin1(),
            PointSavePos(focus[1].x).latin1(), PointSavePos(focus[1].y).latin1());
    exp += QString(text);
    return exp;
}

void DMSHyperbolaFocusLenght::ComputePoint()
{
    if (m_1896) {
        if (m_1916) {
            m_1888 = m_1900.toDouble();
            if (m_1888 < 0) {
                setExist(false);
                return;
            }
        } else if (ReplaceVariables(m_1908, m_1900, m_1912)) {
            int error;
            m_1888 = FunctionValue(m_1908.latin1(), &error);
            if (error == 0) {
                setExist(true);
                if (m_1888 < 0 || m_1888 > 400) {
                    setExist(false);
                    return;
                }
                m_1888 = m_1888;
            } else if (error == 1 || error == 2) {
                setExist(false);
                return;
            }
        }
    }
    if (!m_1880 || !m_1884 || m_1888 <= 0) {
        m_356->type = CONIC_EMPTY;
        m_400 = false;
        setExist(false);
        return;
    }
    if (!m_1880->dmsExist() || !m_1884->dmsExist()) {
        setExist(false);
        return;
    }
    setExist(true);
    tag_CDMSPOINT p1, p2;
    p1.x = m_1880->m_368;
    p1.y = m_1880->m_376;
    p1.x = ScreenXtoX(p1.x);
    p1.y = ScreenYtoY(p1.y);
    p2.x = m_1884->m_368;
    p2.y = m_1884->m_376;
    p2.x = ScreenXtoX(p2.x);
    p2.y = ScreenYtoY(p2.y);
    int ok = 0;
    tag_CDMSCONIC c = Matrix_of_hyperbolic(p1, p2, m_1888, &ok);
    if (ok == 1) {
        memcpy(m_356, &c, sizeof(c));
        tag_CDMSPOINTLIST list = GetPointOnConic(&c);
        if (list.count == 16) {
            m_400 = true;
            for (int i = 0; i < 16; i++) {
                m_408[i].x = XtoScreenX(list.point[i].x);
                m_408[i].y = YtoScreenY(list.point[i].y);
            }
            return;
        }
    }
    m_356->type = CONIC_EMPTY;
    m_400 = false;
    setExist(false);
}

void DMSHyperbolaFocusLenght::load(QDataStream &s)
{
    int version;
    s >> version;
    m_1896 = false;
    if (version > 0) {
        int id;
        s >> id;
        DMSPoint *point = (DMSPoint *)m_pDMSObjectList->find(id);
        if (!point) {
            bLoadSuccess = false;
            qWarning("load DMSHyperbolaFocusLenght first focus Point!!!");
            return;
        }
        m_1880 = point;
        point->AddToList(this);
        s >> id;
        point = (DMSPoint *)m_pDMSObjectList->find(id);
        if (!point) {
            bLoadSuccess = false;
            qWarning("load DMSHyperbolaFocusLenght second focus Point!!!");
            return;
        }
        m_1884 = point;
        point->AddToList(this);
        s >> m_1888;
    }
    if (version > 1) {
        m_1896 = true;
        QString text;
        s >> text;
        int on;
        s >> on;
        m_1916 = on == 1;
        setLenght(text);
    }
    DMSHyperbola::load(s);
}

int DMSHyperbolaFocusLenght::setLenght(QString text)
{
    setLenghtText(text);
    setLenghtExpression(text);
    if (!m_1916)
        setLenghtExpression(m_1900.replace(QRegExp("-"), "-1*"));
    QString exp = text;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->variableName();
        if (exp.find(name) != -1) {
            variable->AddToRel(this);
            variable->setRelModified(true);
        }
    }
    setModified(true);
    return 1;
}

// Paints into the trace, too, as draw() does.
void DMSHyperbola::drawShape(QPainter &p)
{
    if (m_356->type == CONIC_HYPERBOLA) {
        p.drawPolyline(m_368, 0, m_368.size());
        p.drawPolyline(m_376, 0, m_376.size());
        p.drawPolyline(m_384, 0, m_384.size());
        p.drawPolyline(m_392, 0, m_392.size());
    }
    if (dmsTrace() && m_pTracePixmap) {
        QPainter painter;
        painter.begin(m_pTracePixmap->getPixmap());
        QPen pen(dmsPen());
        pen.setColor(pen.color().dark(200));
        pen.setWidth(1);
        painter.setPen(pen);
        painter.setBrush(dmsBrush());
        if (m_356->type == CONIC_HYPERBOLA) {
            painter.drawPolyline(m_368, 0, m_368.size());
            painter.drawPolyline(m_376, 0, m_376.size());
            painter.drawPolyline(m_384, 0, m_384.size());
            painter.drawPolyline(m_392, 0, m_392.size());
        }
    }
}

void DMSHyperbola::AnimateFocus(int count, int interval)
{
    setDmsBlinks(count);
    m_40 = dmsPen();
    startTimer(interval);
}

void DMSHyperbola::draw(QPainter &p)
{
    p.setPen(dmsPen());
    p.setBrush(QBrush(Qt::NoBrush));
    drawShape(p);
    if (dmsTrace() && m_pTracePixmap) {
        QPainter painter;
        painter.setPen(dmsPen());       // no effect, begin() sets the defaults (vendor)
        painter.setBrush(dmsBrush());
        painter.begin(m_pTracePixmap->getPixmap());
        if (m_356->type == CONIC_HYPERBOLA) {
            painter.drawPolyline(m_368, 0, m_368.size());
            painter.drawPolyline(m_376, 0, m_376.size());
            painter.drawPolyline(m_384, 0, m_384.size());
            painter.drawPolyline(m_392, 0, m_392.size());
        }
        painter.end();
    }
}

// blinks red and blue
void DMSHyperbola::timerEvent(QTimerEvent *)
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

int DMSHyperbolaFocusOnPoint::isOnHyperbola(QPoint &pos)
{
#ifndef __mips__
    if (!m_1880 || !m_1884 || !m_1888)  // vendor: reads address 0
        return false;
#endif
    bool on = false;
    if (m_1880 || m_1884) {
        float d1 = sqrtf(pow(m_1880->x() - pos.x(), 2) + pow(m_1880->y() - pos.y(), 2));
        float d2 = sqrtf(pow(m_1884->x() - pos.x(), 2) + pow(m_1884->y() - pos.y(), 2));
        double d = d1 - d2;
        float d3 = sqrtf(pow(m_1880->x() - m_1888->x(), 2) + pow(m_1880->y() - m_1888->y(), 2));
        float d4 = sqrtf(pow(m_1884->x() - m_1888->x(), 2) + pow(m_1884->y() - m_1888->y(), 2));
        double e = d3 - d4;
        on = fabs(fabs(d) - fabs(e)) < 3;
    }
    return on;
}

int DMSHyperbolaFocusLenght::isOnHyperbola(QPoint &pos)
{
#ifndef __mips__
    if (!m_1880 || !m_1884)     // vendor: reads address 0
        return false;
#endif
    bool on = false;
    if (m_1880 || m_1884) {
        float d1 = sqrtf(pow(m_1880->x() - pos.x(), 2) + pow(m_1880->y() - pos.y(), 2));
        float d2 = sqrtf(pow(m_1884->x() - pos.x(), 2) + pow(m_1884->y() - pos.y(), 2));
        double d = d1 - d2;
        on = fabs(fabs(d) - m_1888 * DmsZoom) < 5;
    }
    return on;
}

void DMSHyperbolaFocusOnPoint::load(QDataStream &s)
{
    int version, id;
    s >> version;
    if (version > 0) {
        s >> id;
        DMSPoint *point = (DMSPoint *)m_pDMSObjectList->find(id);
        if (!point) {
            bLoadSuccess = false;
            qWarning("load DMSHyperbolaFocusOnPoint first focus Point!!!");
            return;
        }
        m_1880 = point;
        point->AddToList(this);
        s >> id;
        point = (DMSPoint *)m_pDMSObjectList->find(id);
        if (!point) {
            bLoadSuccess = false;
            qWarning("load DMSHyperbolaFocusOnPoint second focus Point!!!");
            return;
        }
        m_1884 = point;
        point->AddToList(this);
        s >> id;
        point = (DMSPoint *)m_pDMSObjectList->find(id);
        if (!point) {
            bLoadSuccess = false;
            qWarning("load DMSHyperbolaFocusOnPoint On Point!!!");
            return;
        }
        m_1888 = point;
        point->AddToList(this);
    }
    DMSHyperbola::load(s);
}

void DMSHyperbola::load(QDataStream &s)
{
    int version;
    s >> version;
    drawHyperbola();
    DMSConicBase::load(s);
}

void DMSHyperbola::drawHyperbola()
{
    compute();
    if (canvas())
        canvas()->setAllChanged();
}

void DMSHyperbolaFocusOnPoint::save(QDataStream &s)
{
    s << 1;             // version
    s << m_1880->m_76;
    s << m_1884->m_76;
    s << m_1888->m_76;
    DMSHyperbola::save(s);
}

void DMSHyperbolaFocusLenght::save(QDataStream &s)
{
    s << 2;             // version
    s << m_1880->m_76;
    s << m_1884->m_76;
    s << m_1888;
    s << m_1904;
    s << (int)m_1916;
    DMSHyperbola::save(s);
}

void DMSHyperbolaFocusOnPoint::ComputePoint()
{
    if (!m_1880 || !m_1884 || !m_1888) {
        m_356->type = CONIC_EMPTY;
        m_400 = false;
        setExist(false);
        return;
    }
    if (!m_1880->dmsExist() || !m_1884->dmsExist() || !m_1888->dmsExist()) {
        setExist(false);
        return;
    }
    setExist(true);
    tag_CDMSPOINT p1, p2, p3;
    p1.x = m_1880->m_368;
    p1.y = m_1880->m_376;
    p1.x = ScreenXtoX(p1.x);
    p1.y = ScreenYtoY(p1.y);
    p2.x = m_1884->m_368;
    p2.y = m_1884->m_376;
    p2.x = ScreenXtoX(p2.x);
    p2.y = ScreenYtoY(p2.y);
    p3.x = m_1888->m_368;
    p3.y = m_1888->m_376;
    p3.x = ScreenXtoX(p3.x);
    p3.y = ScreenYtoY(p3.y);
    int ok = 0;
    tag_CDMSCONIC c = Hyperbolic_3_points(p1, p2, p3, &ok);
    if (ok == 1) {
        tag_CDMSPOINTLIST list = GetPointOnConic(&c);
        memcpy(m_356, &c, sizeof(c));
        if (list.count == 16) {
            m_400 = true;
            for (int i = 0; i < 16; i++) {
                m_408[i].x = XtoScreenX(list.point[i].x);
                m_408[i].y = YtoScreenY(list.point[i].y);
            }
            return;
        }
    }
    m_356->type = CONIC_EMPTY;
    m_400 = false;
    setExist(false);
}

// The slope of the axis through both foci.
double DMSHyperbolaFocusOnPoint::getHyperbolaAngle()
{
    int same = m_1880->m_368 == m_1884->m_368 && m_1880->m_376 == m_1884->m_376;
    if (same)
        return 0;
    double x1 = ScreenXtoX(m_1880->m_368);
    double y1 = ScreenYtoY(m_1880->m_376);
    double x2 = ScreenXtoX(m_1884->m_368);
    double y2 = ScreenYtoY(m_1884->m_376);
    return asin((y2 - y1) / sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2)));
}

// 1 if the difference is shorter than the distance of the foci
int DMSHyperbolaFocusLenght::setLenght(double value)
{
    if (!m_1880 || !m_1884 || value <= 0) {
        m_1888 = 0;
        return 0;
    }
    if (sqrt(pow(m_1880->m_368 - m_1884->m_368, 2) + pow(m_1880->m_376 - m_1884->m_376, 2)) > value * DmsZoom) {
        m_1888 = value;
        return 1;
    }
    return 0;
}

// The slope of the axis through both foci.
double DMSHyperbolaFocusLenght::getHyperbolaAngle()
{
    int same = m_1884->m_368 == m_1880->m_368 && m_1884->m_376 == m_1880->m_376;
    if (same)
        return 0;
    double x1 = ScreenXtoX(m_1884->m_368);
    double y1 = ScreenYtoY(m_1884->m_376);
    double x2 = ScreenXtoX(m_1880->m_368);
    double y2 = ScreenYtoY(m_1880->m_376);
    return asin((y2 - y1) / sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2)));
}

void DMSHyperbola::save(QDataStream &s)
{
    s << 1;             // version
    DMSConicBase::save(s);
}

void DMSHyperbolaFocusOnPoint::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSHyperbola::saveBaseAttr(s);
}

void DMSHyperbolaFocusLenght::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSHyperbola::saveBaseAttr(s);
}

void DMSHyperbola::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSConicBase::saveBaseAttr(s);
}

void DMSHyperbolaFocusOnPoint::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSHyperbola::loadBaseAttr(s);
}

void DMSHyperbolaFocusLenght::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSHyperbola::loadBaseAttr(s);
}

void DMSHyperbola::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSConicBase::loadBaseAttr(s);
}

void DMSHyperbola::setHyperbolaStruct(tag_CDMSCONIC *c)
{
    *m_356 = *c;
}

// A point of the curve on the screen, (0, 0) if there is none with this number.
tag_CDMSPOINT DMSHyperbola::getPoint(int index)
{
    tag_CDMSPOINT p;
    if (m_400 && index < (int)m_360.size()) {
        p.x = m_664[index].x;
        p.y = m_664[index].y;
    } else {
        p.x = 0;
        p.y = 0;
    }
    return p;
}
