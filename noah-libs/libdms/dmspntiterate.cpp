// Points computed one from the other: Xn and Yn are the last point, n is the number of the step.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qmessagebox.h>
#include <qpainter.h>
#include <qpixmap.h>

#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmshandle.h"
#include "dmsobjectlist.h"
#include "dmspntiterate.h"
#include "dmspoint.h"
#include "dmstracepixmap.h"
#include "dmsunmovepoint.h"
#include "dmsvariables.h"

#include "dmshostinit.h"

DMSPntIterate::~DMSPntIterate()
{
    qDebug("DMSPntIterate start.");
    if (!m_364) {
        if (m_pTracePixmap) {
            m_pTracePixmap->getPixmap()->fill(Qt::white);
            m_pTracePixmap->m_60->repaintAxesAndGridNoUpdate();
        }
    } else {
        for (int i = 0; i < (int)m_368.count(); i++)
            delete m_368.at(i);
    }
    qDebug("DMSPntIterate deleted.");
}

void DMSPntIterate::load(QDataStream &s)
{
    int version;
    s >> version;
    int on = 0;
    s >> on;
    m_364 = on != 0;
    s >> m_400;
    setExpressionX(m_400);
    s >> m_404;
    setExpressionY(m_404);
    s >> m_412;
    int id;
    s >> id;
    DMSPoint *point = (DMSPoint *)m_pDMSObjectList->find(id);
    if (!point) {
        bLoadSuccess = false;
        qWarning("load DMSPntIterate start Point!!!");
        return;
    }
    m_408 = point;
    m_408->AddToList(this);
    if (m_364) {
        m_368.clear();
        for (int i = 0; i < m_412; i++) {
            DMSUnMovePoint *p = new DMSUnMovePoint(canvas());
            if (!p) {
                QMessageBox::warning(0, tr("警告"), tr("对象构建失败，\n可能是内存不足所致。"));
                bLoadSuccess = false;
                qWarning("load DMSPntIterate start Point!!!");
            } else {
                p->loadBaseAttr(s);
                m_368.append(p);
            }
        }
    }
    DMSBaseAttribute::load(s);
}

void DMSPntIterate::setExpressionX(QString exp)
{
    RelateToVar(m_400, false);
    m_400 = exp;
    RelateToVar(m_400, true);
}

void DMSPntIterate::setExpressionY(QString exp)
{
    RelateToVar(m_404, false);
    m_404 = exp;
    RelateToVar(m_404, true);
}

// Follows (or not any more) the variables whose names are in the expression
void DMSPntIterate::RelateToVar(QString exp, bool on)
{
    if (exp == "")
        return;
    QString text = exp;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->variableName();
        if (text.find(name) != -1) {
            if (on)
                variable->AddToRel(this);
            else
                variable->RemoveFromRel(this);
        }
    }
}

void DMSPntIterate::compute()
{
    if (!m_408)
        return;
    if (!m_pTracePixmap)
        return;
    QPainter p(m_pTracePixmap->getPixmap());
    p.setPen(Qt::NoPen);
    p.setBrush(Qt::blue);
    QPixmap *pixmap = m_pTracePixmap->getPixmap();
    if (!m_364) {
        pixmap->fill(Qt::white);
        m_pTracePixmap->m_60->repaintAxesAndGridNoUpdate();
    }
    double x = ScreenXtoX(m_408->m_368);
    double y = ScreenYtoY(m_408->m_376);
    // vendor: not used
    QString patternX = "[¤,(,+,*,^,/,-]" + QString("X") + "[¤,),^,+,*,/,-]";
    DMSVariables *varX = 0;
    QString patternY = "[¤,(,+,*,^,/,-]" + QString("Y") + "[¤,),^,+,*,/,-]";
    DMSVariables *varY = 0;
    DMSVariables *varN = 0;
    qDebug("-------------------");
    for (int i = 0; i < (int)variablelist.count(); i++) {
        if (variablelist.at(i)->variableName() == "Xn")
            varX = variablelist.at(i);
        if (variablelist.at(i)->variableName() == "Yn")
            varY = variablelist.at(i);
        if (variablelist.at(i)->variableName() == "n")
            varN = variablelist.at(i);
    }
    if (!varX || !varY || !varN)
        return;
    QString exp;
    QString error;
    int wrong = 0;
    for (int i = 0; i < m_412; i++) {
        varX->setvariableexp(QString::number(x));
        varY->setvariableexp(QString::number(y));
        varN->setvariableexp(QString::number(i + 1));
        varX->setvariablevalue(x);
        varY->setvariablevalue(y);
        varN->setvariablevalue(i + 1);
        bool ok = false;
        if (ReplaceVariables(exp, m_400, error)) {
            x = FunctionValue(exp.latin1(), &wrong);
            if (wrong != 1)
                ok = true;
            else
                x = 0;
        } else {
            x = 0;
        }
        if (!ReplaceVariables(exp, m_404, error)) {
            qDebug("compute faild.");
            return;
        }
        y = FunctionValue(exp.latin1(), &wrong);
        if (wrong == 1 || !ok) {
            qDebug("compute faild.");
            return;
        }
        if (m_364) {
            if (m_368.at(i))
                m_368.at(i)->setXY(XtoScreenX(x), YtoScreenY(y), true);
        } else {
            p.drawRect(dmsPix(XtoScreenX(x)) - 2, dmsPix(YtoScreenY(y)) - 2, 4, 4);
        }
        qDebug("i=%d,x=%f,y=%f", i, varX->getvariablevalue(), varY->getvariablevalue());
    }
}

DMSPntIterate::DMSPntIterate(QCanvas *canvas)
    : DMSBaseAttribute(canvas), QCanvasLine(canvas)
{
    m_364 = true;
    m_412 = 0;
    m_408 = 0;
    m_400 = "";
    m_404 = "";
}

void DMSPntIterate::save(QDataStream &s)
{
    s << 1;             // version
    s << (int)m_364;
    s << m_400;
    s << m_404;
    s << m_412;
    s << m_408->m_76;
    if (m_364) {
        for (int i = 0; i < m_412; i++)
            m_368.at(i)->saveBaseAttr(s);
    }
    DMSBaseAttribute::save(s);
    qDebug("DMSPntIterate save");
}
