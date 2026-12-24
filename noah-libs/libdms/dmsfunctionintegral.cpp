// The integral of f(x) between two numbers, by the upper or lower sum of rectangles or by Giac. Shows the graph and the
// rectangles.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <string>

#include <qpainter.h>
#include <qregexp.h>
#include <qtextcodec.h>

#include "dmsfunctionintegral.h"
#include "dmsgeometry.h"
#include "dmsgiacfunction.h"
#include "dmsglobals.h"
#include "dmspoint.h"
#include "dmstext.h"
#include "dmstracepixmap.h"
#include "dmsvariables.h"

#include "dmshostinit.h"

// Vendor: not used.
static QColor s_colorSelected(Qt::blue);
static QColor s_colorNormal(Qt::black);

// Vendor: a second function without a value keeps the text of the one before.
#ifdef __mips__
#define SET_AGAIN 0
#else
#define SET_AGAIN 1
#endif

DMSFunctionIntegral::DMSFunctionIntegral(QCanvas *canvas)
    : QCanvasPolygon(canvas), DMSBaseAttribute(canvas)
{
    m_372 = 100;
    m_468 = 0;
    m_404 = 0;
    m_376 = 0;
    m_384 = 0;
    m_452 = new DMSPoint(canvas);
    m_452->setXY(120, 120, true);
    m_452->AddToList(this);
    m_452->setDmsHide(false);
    m_436 = "";
    m_448 = new DMSText(canvas);
    allotmeasureTextPos();
    m_448->m_389 = true;
    m_448->setX(m_dmeasureTextx);
    m_448->setY(m_dmeasureTexty);
    m_448->setDmsHide(true);
    m_448->setText("");
    m_428 = "";
    m_472 = 0;
    m_408 = 0;
#ifndef __mips__
    m_400 = 0;          // vendor: not set
    m_480 = 0;
    m_488 = 0;
    m_496 = 0;
#endif
}

DMSFunctionIntegral::~DMSFunctionIntegral()
{
    if (m_404) {
        delete m_404;
        m_404 = 0;
    }
    if (m_448)
        delete m_448;
    if (m_452)
        delete m_452;
    if (m_408)
        free(m_408);
}

int DMSFunctionIntegral::rtti() const
{
    return 0xc93;
}

void DMSFunctionIntegral::updateItem()
{
}

void DMSFunctionIntegral::setDmsRelHide(bool on)
{
    if (m_448)
        m_448->setDmsHide(on);
}

// The interval and the number of rectangles; all three may be expressions.
void DMSFunctionIntegral::setfunctionPara(int kind, QString from, QString to, QString count)
{
    int bad;
    QString text;
    m_392 = from;
    m_396 = to;
    m_472 = kind;
    m_464 = count;
    text = DMSGiacFunction::Simplif(m_392.latin1());
    m_376 = FunctionValue(text.latin1(), &bad);
    if (bad)
        m_376 = -4;
    text = DMSGiacFunction::Simplif(m_396.latin1());
    m_384 = FunctionValue(text.latin1(), &bad);
    if (bad)
#ifdef NOAH_HOST_PORT
        m_384 = 4;
#else
        m_376 = 4;      // vendor: not m_384
#endif
}

// m_424 is the text for the parser, m_460 its derivative (empty if there is none), m_420 the text of a polar curve.
void DMSFunctionIntegral::setExpress(QString text)
{
    setSource(text);
    m_424 = QString(text);
    QString s = text;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->variableName();
        if (s.find(name) != -1 || m_464.find(name) != -1) {
            variable->AddToRel(this);
            variable->setRelModified(true);
        }
    }
    QString work = text;
    for (int i = 0; i < 25; i++)
        work = QString(work.replace(QRegExp(s_dmsShowNames[i]), s_dmsNames[i]));
    m_424 = DMSGiacFunction::Simplif(work.latin1());
    if (m_424.find("im(") != -1 || m_424.find("re(") != -1)
        m_424 = work;
    if (work.find("xiaoxu") != -1 || work.find("sign") != -1 || work.find("floor") != -1) {
        m_460 = QString("");
    } else {
        m_460 = DMSGiacFunction::Derivative((char *)m_424.latin1());
        if (m_460.find("im(") != -1 || m_460.find("re(") != -1 || m_460.find("diff(") != -1)
            m_460 = QString("");
    }
    for (int i = 0; i < 25; i++) {
        m_460 = QString(m_460.replace(QRegExp(s_dmsNames[i]), s_dmsShowNames[i]));
        m_424 = QString(m_424.replace(QRegExp(s_dmsNames[i]), s_dmsShowNames[i]));
    }
    m_424 = QString(m_424.replace(QRegExp("-x"), "-1*x"));
    m_460 = QString(m_460.replace(QRegExp("-x"), "-1*x"));
    work = m_424;
    for (int i = 0; i < (int)variablelist.count(); i++)
        work = work.replace(QRegExp(variablelist.at(i)->variableName()), "noahnoahnoah");
    m_468 = DMSGiacFunction::TestFunctionStruct((char *)work.latin1());
}

void DMSFunctionIntegral::setChangeExpress(QString text)
{
    QString s = text;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->variableName();
        if (s.find(name) != -1)
            variable->RemoveFromRel(this);
    }
    setExpress(text);
    setDmsNameStr(text);
}

// m_472: 0 the upper sum of m_400 rectangles, 1 the lower sum, 2 the value of the integral.
void DMSFunctionIntegral::ComputePoint()
{
    QString number;
#ifndef __mips__
    free(m_408);        // the vendor never frees the heights before it computes them again
    m_408 = 0;
#endif
    if (m_472 != 2 && ReplaceVariables(number, m_464, m_428)) {
        qDebug("3333333333segmentTempStr=%s", number.latin1());
        QString text = DMSGiacFunction::Simplif(number.latin1());
        int bad;
        qDebug("3333333333str1=%s", text.latin1());
        m_400 = dmsInt(FunctionValue(text.latin1(), &bad));
        if (bad)
            m_400 = 0;
        if (m_400 > 10000.0)
            m_400 = 10000;
        if (m_400 > 0) {
            if (!dmsExist())
                setExist(true);
            m_480 = (m_384 - m_376) / m_400;
        } else {
            if (dmsExist()) {
                setExist(false);
            qDebug("7777777777777777777777777str1=%s", text.latin1());
            m_448->setText(QTextCodec::codecForName("GBK")->toUnicode("y") + "="
                           + QTextCodec::codecForName("GBK")->toUnicode(m_432.latin1())
                           + QTextCodec::codecForName("GBK")->toUnicode("近似积分值:")
                           + QTextCodec::codecForName("GBK")->toUnicode("不存在"));
            }
            return;
        }
    } else if (m_472 == 2) {
        if (ScreenXtoX(0) > m_376)
            m_376 = ScreenXtoX(0);
        if (ScreenXtoX(gDrawWidth) < m_384)
            m_384 = ScreenXtoX(gDrawWidth);
        m_400 = gDrawWidth;
        m_480 = (m_384 - m_376) / m_400;
    }
    if (ReplaceVariables(m_436, m_424, m_428)) {
        qDebug("11111strfun=%s", m_436.latin1());
        tag_CDMSPOLYGON graph;
        graph = FunctionCompute((char *)m_436.latin1(), 0, m_376, m_384);
        if (graph.point) {
            QPointArray points(graph.count);
            m_368 = graph.count;
            if (m_404)
                delete m_404;
            for (int i = 0; i < m_368; i++)
                points.setPoint(i, dmsPix(graph.point[i].x), dmsPix(graph.point[i].y));
            m_360 = points;
            m_404 = graph.point;
            QString text = m_436 + ",x," + QString::number(m_376) + "," + QString::number(m_384);
            std::string s(text.latin1());
            int bad = 0;
            qDebug("2222str=%s", s.c_str());
            m_488 = DMSGiacFunction::GetFunctionIntegrateValue(s, &bad);
            qDebug("integralValue=%f", m_488);
            if (!bad) {
                if (dmsExist() || SET_AGAIN) {
                    setExist(false);
                    m_448->setText(QTextCodec::codecForName("GBK")->toUnicode("y") + "="
                                   + QTextCodec::codecForName("GBK")->toUnicode(m_432.latin1())
                                   + QTextCodec::codecForName("GBK")->toUnicode("积分无初等函数表达式或积分区域无定义。"));
                }
                return;
            }
            m_408 = (double *)malloc((m_400 + 1) * sizeof(double));
            bad = getRectHight((char *)m_436.latin1(), m_376, m_384, m_408, m_400 + 1);
            if (!bad) {
                if (dmsExist() || SET_AGAIN) {
                    setExist(false);
                    m_448->setText(QTextCodec::codecForName("GBK")->toUnicode("y") + "="
                                   + QTextCodec::codecForName("GBK")->toUnicode(m_432.latin1())
                                   + QTextCodec::codecForName("GBK")->toUnicode("积分区域无定义。"));
                }
                return;
            }
            if (m_472 == 0) {
                for (int i = 0; i < m_400; i++) {
                    if (m_408[i] < m_408[i + 1])
                        m_408[i] = m_408[i + 1];
                }
            } else if (m_472 == 1) {
                for (int i = 0; i < m_400; i++) {
                    if (m_408[i] > m_408[i + 1])
                        m_408[i] = m_408[i + 1];
                }
            }
#ifndef __mips__
            if (!dmsExist())        // vendor: with kind 2 it stays away once there was no value
                setExist(true);
#endif
            double sum = 0;
            for (int i = 0; i < m_400; i++)
                sum += m_408[i];
            m_496 = m_480 * sum;
            if (m_472 == 0)
                m_448->setText(QTextCodec::codecForName("GBK")->toUnicode("y") + "="
                               + QTextCodec::codecForName("GBK")->toUnicode(m_432.latin1())
                               + QTextCodec::codecForName("GBK")->toUnicode("上和近似积分值:")
                               + QTextCodec::codecForName("GBK")->toUnicode(PointSavePos(m_496).latin1()));
            else if (m_472 == 1)
                m_448->setText(QTextCodec::codecForName("GBK")->toUnicode("y") + "="
                               + QTextCodec::codecForName("GBK")->toUnicode(m_432.latin1())
                               + QTextCodec::codecForName("GBK")->toUnicode("下和近似积分值:")
                               + QTextCodec::codecForName("GBK")->toUnicode(PointSavePos(m_496).latin1()));
            else
                m_448->setText(QTextCodec::codecForName("GBK")->toUnicode("y") + "="
                               + QTextCodec::codecForName("GBK")->toUnicode(m_432.latin1())
                               + QTextCodec::codecForName("GBK")->toUnicode("积分值:")
                               + QTextCodec::codecForName("GBK")->toUnicode(PointSavePos(m_488).latin1()));
        } else {
            m_448->setText(QTextCodec::codecForName("GBK")->toUnicode("y") + "="
                           + QTextCodec::codecForName("GBK")->toUnicode(m_432.latin1()));
            return;
        }
    } else {
        m_448->setText(QTextCodec::codecForName("GBK")->toUnicode("y") + "="
                       + QTextCodec::codecForName("GBK")->toUnicode(m_432.latin1()));
        return;
    }
    if (dmsNameShown()) {
        QCanvasItem *name = dmsNameItem();
        if (name) {
            name->setVisible(true);
            name->setX(20);
            name->setY(10);
        }
    }
    if (dmsHideExp() && dmsExist()) {
        setExpression(m_424);
        setFormulaPos(36, 10);
    }
}

void DMSFunctionIntegral::drawfunction()
{
    ComputePoint();
    setPoints(m_360);
}

void DMSFunctionIntegral::compute()
{
    ComputePoint();
    setPoints(m_360);
    setModified(false);
}

void DMSFunctionIntegral::draw(QPainter &p)
{
    p.setPen(dmsPen());
    for (int i = 1; i < m_368; i++) {
        if (m_360.point(i - 1).y() >= -10 && m_360.point(i - 1).y() <= gDrawHeight + 10) {
            if (m_360.point(i).x() >= -10
                       && m_360.point(i).x() <= gDrawWidth + 10) {
                p.drawLine(m_360.point(i - 1), m_360.point(i));
            }
        }
    }
    {
        QBrush brush = dmsBrush();
        p.setBrush(QBrush(QColor(Qt::red), Qt::Dense6Pattern));
#ifndef __mips__
        if (m_408)          // the vendor reads through a null pointer if the heights have not been computed
#endif
            for (int i = 0; i < m_400; i++) {
                if (m_408[i] > 0)
                    p.drawRect(dmsPix(XtoScreenX(i * m_480 + m_376)), dmsPix(YtoScreenY(m_408[i])), dmsPix(m_480 * DmsZoomX),
                               dmsPix(m_408[i] * DmsZoomY) + 1);
                else
                    p.drawRect(dmsPix(XtoScreenX(i * m_480 + m_376)), (int)YtoScreenY(0), dmsPix(m_480 * DmsZoomX),
                               dmsPix(-m_408[i] * DmsZoomY) + 1);
            }
        p.setBrush(brush);
    }
    if (dmsNameShown() && dmsNameItem())
        dmsNameItem()->setVisible(true);
    if (dmsTrace() && m_pTracePixmap) {
        static signed char color = 0;
        QPainter painter;
        painter.begin(m_pTracePixmap->getPixmap());
        QPen pen(dmsPen());
        pen.setColor(s_dmsColors[color]);
        painter.setPen(pen);
        painter.setBrush(dmsBrush());
        for (int i = 1; i < m_368; i++) {
            if (m_360.point(i - 1).y() >= -10 && m_360.point(i - 1).y() <= gDrawHeight + 10 && m_360.point(i).x() >= -10
                && m_360.point(i).x() <= gDrawWidth + 10)
                painter.drawLine(m_360.point(i - 1), m_360.point(i));
        }
        color++;
        if (color > 8)
            color = 0;
        painter.end();
    }
}

void DMSFunctionIntegral::timerEvent(QTimerEvent *)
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
    }
    if (canvas())
        canvas()->update();
}

// Vendor: keeps the pen only if it blinks already.
void DMSFunctionIntegral::AnimateFocus(int count, int interval)
{
    if (dmsBlinks() != 0)
        m_40 = dmsPen();
    setDmsBlinks(count);
    startTimer(interval);
}

bool DMSFunctionIntegral::isOnFuction(QPoint pos)
{
#ifndef __mips__
    if (m_360.isEmpty())        // the vendor reads through a null pointer
        return false;
#endif
    int count = m_360.size();
    int min = abs(m_360[0].x() - pos.x()) + abs(m_360[0].y() - pos.y());
    for (int i = 1; i < count; i++) {
        int d = abs(m_360[i].x() - pos.x()) + abs(m_360[i].y() - pos.y());
        if (d < min)
            min = d;
    }
    return min < 5;
}

unsigned int DMSFunctionIntegral::getMinDistancePoint(QPoint pos)
{
#ifndef __mips__
    if (m_360.isEmpty())        // the vendor reads through a null pointer
        return 0;
#endif
    int count = m_360.size();
    unsigned int index = 0;
    int min = abs(m_360[0].x() - pos.x()) + abs(m_360[0].y() - pos.y());
    for (int i = 1; i < count; i++) {
        int d = abs(m_360[i].x() - pos.x()) + abs(m_360[i].y() - pos.y());
        if (d < min) {
            min = d;
            index = i;
        }
    }
    return index;
}

Tag_CDMSLine DMSFunctionIntegral::getFunctionLine()
{
    QString text, error;
    Tag_CDMSLine line HOST_ZERO;    // vendor: only a, b and c are set, and nothing for a wrong expression
    char *coef[2] = { 0 };
    double v[2];
    int ok;
    if (ReplaceVariables(text, m_424, error)) {
        DMSGiacFunction::getFunctionLineCoeff((char *)text.latin1(), coef, 1);
        for (int i = 0; i < 2; i++) {
            v[i] = VariableFunctionValue(coef[i], 0, &ok);
#ifdef NOAH_HOST_PORT
            if (!ok)
#else
            if (ok)     // vendor: 1 is success, so all become 0. The texts are not freed
#endif
                v[i] = 0;
        }
        line.a = v[0];
        line.c = v[1];
        line.b = -1;
    }
    return line;
}

void DMSFunctionIntegral::save(QDataStream &s)
{
    s << 1;             // version
    s << m_372;
    s << m_432;
    s << m_392;
    s << m_396;
    s << m_472;
    s << m_464;
    DMSBaseAttribute::save(s);
    m_452->saveBaseAttr(s);
    m_448->saveBaseAttr(s);
}

void DMSFunctionIntegral::load(QDataStream &s)
{
    int version;
    s >> version;
    s >> m_372;
    s >> m_432;
    s >> m_392;
    s >> m_396;
    s >> m_472;
    s >> m_464;
    setExpress(m_432);
    setfunctionPara(m_472, m_392, m_396, m_464);
    DMSBaseAttribute::load(s);
    drawfunction();
    if (dmsShown())
        show();
    setDmsHideName(false);
    if (version > 0) {
        m_452->loadBaseAttr(s);
        m_448->loadBaseAttr(s);
    }
    delOneMeasureTextPos();
}

void DMSFunctionIntegral::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    s << m_432;
    DMSBaseAttribute::saveBaseAttr(s);
    m_452->saveBaseAttr(s);
    m_448->saveBaseAttr(s);
}

void DMSFunctionIntegral::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_432;
    DMSBaseAttribute::loadBaseAttr(s);
    if (version > 0) {
        m_452->loadBaseAttr(s);
        m_448->loadBaseAttr(s);
    }
}
