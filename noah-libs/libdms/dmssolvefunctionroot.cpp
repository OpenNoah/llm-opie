// The root of f(x) = 0 between two numbers: bisection (m_468 is 0) or the method of Newton (1). Shows the graph, the steps
// and the root.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <vector>

#include <qpainter.h>
#include <qregexp.h>
#include <qtextcodec.h>

#include "dmsgeometry.h"
#include "dmsgiacfunction.h"
#include "dmsglobals.h"
#include "dmspoint.h"
#include "dmssolvefunctionroot.h"
#include "dmstext.h"
#include "dmstracepixmap.h"
#include "dmsunmovepoint.h"
#include "dmsvariables.h"

#include "dmshostinit.h"
#include <qlayout.h>  // not needed; with it the compiler makes the same code as the vendor's

// Vendor: not used.
static QColor s_colorSelected(Qt::blue);
static QColor s_colorNormal(Qt::black);

DMSSolveFunctionRoot::DMSSolveFunctionRoot(QCanvas *canvas)
    : QCanvasPolygon(canvas), DMSBaseAttribute(canvas)
{
    m_372 = 100;
    m_464 = 0;
    m_404 = 0;
    m_376 = 0;
    m_384 = 0;
    m_452 = new DMSPoint(canvas);
    m_452->setXY(120, 120, true);
    m_452->AddToList(this);
    m_452->setDmsHide(false);
    m_432 = "";
    m_448 = new DMSText(canvas);
    allotmeasureTextPos();
    m_448->m_389 = true;
    m_448->setX(m_dmeasureTextx);
    m_448->setY(m_dmeasureTexty);
    m_448->setDmsHide(true);
    m_448->setText("");
    m_424 = "";
    m_472 = new DMSUnMovePoint(canvas);
    m_472->setXY(0, 0, true);
    m_472->show();
    m_472->setDmsNameStr("");
    m_472->setExist(false);
    m_492 = true;
    m_468 = 0;
    m_500 = 20;
    m_496 = 0;
    m_488 = (tag_CDMSPOINT *)malloc(m_500 * sizeof(tag_CDMSPOINT));
#ifndef __mips__
    m_400 = 0;          // vendor: not set
    m_480 = 0;
#endif
}

DMSSolveFunctionRoot::~DMSSolveFunctionRoot()
{
    if (m_404) {
        delete[] m_404;
        m_404 = 0;
    }
    if (m_448)
        delete m_448;
    if (m_452)
        delete m_452;
    if (m_472) {
        delete m_472;
        m_472 = 0;
    }
    if (m_488)
        free(m_488);
}

int DMSSolveFunctionRoot::rtti() const
{
    return 0xc92;
}

void DMSSolveFunctionRoot::updateItem()
{
}

void DMSSolveFunctionRoot::setDmsRelHide(bool on)
{
    if (m_448)
        m_448->setDmsHide(on);
}

// The interval; from is the start for the method of Newton. The numbers may be expressions.
void DMSSolveFunctionRoot::setfunctionPara(int kind, QString from, QString to)
{
    int bad;
    QString text;
    m_392 = from;
    m_396 = to;
    m_468 = kind;
    text = DMSGiacFunction::Simplif(m_392.latin1());
    m_376 = FunctionValue(text.latin1(), &bad);
    if (bad)
        m_376 = -4;
    if (m_468 == 0) {
        text = DMSGiacFunction::Simplif(m_396.latin1());
        m_384 = FunctionValue(text.latin1(), &bad);
        if (bad)
            m_384 = 4;
    }
}

// m_420 is the text for the parser, m_460 its derivative (empty if there is none), m_420 the text of a polar curve.
void DMSSolveFunctionRoot::setExpress(QString text)
{
    setSource(text);
    m_420 = QString(text);
    QString s = text;
    std::vector<QString> names;
    for (unsigned int i = 0; i < variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->variableName();
        if (s.find(name) != -1) {
            variable->AddToRel(this);
            variable->setRelModified(true);
            names.push_back(name);
        }
    }
    // The names of the variables are kept from Giac.
    QString base("wcuibo");
    QString temp("");
    for (int i = 0; i < (int)names.size(); i++) {
        temp = base + QString::number(i);
        text = text.replace(QRegExp(names.at(i)), temp);
    }
    QString work = text;
    for (int i = 0; i < 25; i++)
        work = QString(work.replace(QRegExp(s_dmsShowNames[i]), s_dmsNames[i]));
    m_420 = DMSGiacFunction::Simplif(work.latin1());
    if (m_420.find("im(") != -1 || m_420.find("re(") != -1)
        m_420 = work;
    if (work.find("xiaoxu") != -1 || work.find("sign") != -1 || work.find("floor") != -1) {
        m_460 = QString("");
    } else {
        m_460 = DMSGiacFunction::Derivative((char *)m_420.latin1());
        if (m_460.find("im(") != -1 || m_460.find("re(") != -1 || m_460.find("diff(") != -1)
            m_460 = QString("");
    }
    for (int i = 0; i < 25; i++) {
        m_460 = QString(m_460.replace(QRegExp(s_dmsNames[i]), s_dmsShowNames[i]));
        m_420 = QString(m_420.replace(QRegExp(s_dmsNames[i]), s_dmsShowNames[i]));
    }
    m_420 = QString(m_420.replace(QRegExp("-x"), "-1*x"));
    m_460 = QString(m_460.replace(QRegExp("-x"), "-1*x"));
    work = m_420;
    for (unsigned int i = 0; i < variablelist.count(); i++)
        work = work.replace(QRegExp(variablelist.at(i)->variableName()), "noahnoahnoah");
    m_464 = DMSGiacFunction::TestFunctionStruct((char *)work.latin1());
    for (int i = names.size() - 1; i >= 0; i--) {
        temp = base + QString::number(i);
        m_420 = m_420.replace(QRegExp(temp), names.at(i));
        m_460 = m_460.replace(QRegExp(temp), names.at(i));
    }
}

void DMSSolveFunctionRoot::setChangeExpress(QString text)
{
    QString s = text;
    for (unsigned int i = 0; i < variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->variableName();
        if (s.find(name) != -1)
            variable->RemoveFromRel(this);
    }
    setExpress(text);
}

void DMSSolveFunctionRoot::ComputePoint()
{
    if (ReplaceVariables(m_432, m_420, m_424)) {
        m_448->setText(QTextCodec::codecForName("GBK")->toUnicode("f(x)") + "="
                       + QTextCodec::codecForName("GBK")->toUnicode(m_428.latin1()));
        tag_CDMSPOLYGON graph;
        graph = FunctionCompute((char *)m_432.latin1(), 0, m_376, m_384);
        if (graph.point) {
            QPointArray points(graph.count);
            m_368 = graph.count;
            if (m_404)
                delete[] m_404;
            for (int i = 0; i < m_368; i++) {
                double px = graph.point[i].x;
                double py = graph.point[i].y;
                int x = px > gOutside ? gOutside : px < -gOutside ? -gOutside : dmsInt(px);
                int y = py > gOutside ? gOutside : py < -gOutside ? -gOutside : dmsInt(py);
                points.setPoint(i, x, y);
            }
            m_360 = points;
            m_404 = graph.point;
            tag_CDMSPOINT root HOST_ZERO;
            int found = 0;
            if (m_468 == 0) {
                found = DichotomySolveFounctionProcess(m_432.latin1(), m_376, m_384, m_480, &root, &m_488, &m_500, &m_496);
            } else if (m_460 == "") {
                found = 0;
            } else {
                QString derivative;
                if (ReplaceVariables(derivative, m_460, m_424))
                    found = NewtonRaphsonMethodSolveFounctionProcess((char *)m_432.latin1(), (char *)derivative.latin1(),
                                                                     m_376, m_480, m_400, &root, &m_488, &m_500, &m_496);
            }
            if (found > 0) {
                if (!m_472->dmsExist())
                    m_472->setExist(true);
                m_472->setXY(XtoScreenX(root.x), YtoScreenY(root.y), true);
            } else if (m_472->dmsExist()) {
                m_472->setExist(false);
            }
        } else {
            m_448->setText(QTextCodec::codecForName("GBK")->toUnicode("f(x)") + "="
                           + QTextCodec::codecForName("GBK")->toUnicode(m_428.latin1()));
            return;
        }
    } else {
        m_448->setText(QTextCodec::codecForName("GBK")->toUnicode("f(x)") + "="
                       + QTextCodec::codecForName("GBK")->toUnicode(m_428.latin1()));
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
    if (dmsHideExp()) {
        if (dmsExist()) {
            setExpression(m_420);
            setFormulaPos(36, 10);
        }
    }
}

void DMSSolveFunctionRoot::drawfunction()
{
    ComputePoint();
    setPoints(m_360);
}

void DMSSolveFunctionRoot::compute()
{
    ComputePoint();
    setPoints(m_360);
    setModified(false);
}

void DMSSolveFunctionRoot::draw(QPainter &p)
{
    p.setPen(dmsPen());
    for (int i = 1; i < m_368; i++) {
        if (m_360.point(i - 1).y() >= -10 && m_360.point(i - 1).y() <= gDrawHeight + 10 && m_360.point(i).x() >= -10
            && m_360.point(i).x() <= gDrawWidth + 10)
            p.drawLine(m_360.point(i - 1), m_360.point(i));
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
    if (m_492) {
        if (m_468 == 0) {
            if (m_496 < m_500) {
                for (int i = 0; i < m_496; i++) {
                    double x = m_488[i].x;
                    double y = m_488[i].y;
                    p.drawLine(dmsPix(XtoScreenX(x)), (int)YtoScreenY(0), dmsPix(XtoScreenX(x)), dmsPix(YtoScreenY(y)));
                    qDebug("-----i=%d, x=%f,y=%f---", i, x, y);
                }
            }
        } else if (m_468 == 1) {
            if (m_496 < m_500) {
                for (int i = 1; i < m_496; i++) {
                    double x0 = m_488[i - 1].x;
                    double y0 = m_488[i - 1].y;
                    double x1 = m_488[i].x;
                    double y1 = m_488[i].y;
                    p.drawLine(dmsPix(XtoScreenX(x0)), dmsPix(YtoScreenY(y0)), dmsPix(XtoScreenX(x1)), dmsPix(YtoScreenY(y1)));
                    printf("-----i=%d, sx=%f,sy=%f, ex=%f, ey=%f---\n", i, x0, y0, x1, y1);
                }
            }
        }
    }
}

void DMSSolveFunctionRoot::timerEvent(QTimerEvent *)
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
void DMSSolveFunctionRoot::AnimateFocus(int count, int interval)
{
    if (dmsBlinks() != 0)
        m_40 = dmsPen();
    setDmsBlinks(count);
    startTimer(interval);
}

bool DMSSolveFunctionRoot::isOnFuction(QPoint pos)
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

unsigned int DMSSolveFunctionRoot::getMinDistancePoint(QPoint pos)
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

Tag_CDMSLine DMSSolveFunctionRoot::getFunctionLine()
{
    QString text, error;
    Tag_CDMSLine line HOST_ZERO;    // vendor: only a, b and c are set, and nothing for a wrong expression
    char *coef[2] = { 0 };
    double v[2];
    int ok;
    if (ReplaceVariables(text, m_420, error)) {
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

void DMSSolveFunctionRoot::save(QDataStream &s)
{
    s << 1;             // version
    s << m_372;
    s << m_428;
    s << m_392;
    s << m_396;
    s << m_468;
    s << m_480;
    if (m_468 == 1)
        s << m_400;
    DMSBaseAttribute::save(s);
    m_452->saveBaseAttr(s);
    m_448->saveBaseAttr(s);
}

void DMSSolveFunctionRoot::load(QDataStream &s)
{
    int version;
    s >> version;
    s >> m_372;
    s >> m_428;
    s >> m_392;
    s >> m_396;
    s >> m_468;
    s >> m_480;
    setExpress(m_428);
    setfunctionPara(m_468, m_392, m_396);
    if (m_468 == 1)
        s >> m_400;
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

void DMSSolveFunctionRoot::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    s << m_428;
    DMSBaseAttribute::saveBaseAttr(s);
    m_452->saveBaseAttr(s);
    m_448->saveBaseAttr(s);
}

void DMSSolveFunctionRoot::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_428;
    DMSBaseAttribute::loadBaseAttr(s);
    if (version > 0) {
        m_452->loadBaseAttr(s);
        m_448->loadBaseAttr(s);
    }
}
