// A circle given by its centre and a radius: a number or an expression with variables.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qregexp.h>

#include "dmsconstradiuscircle.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmsvariables.h"

DMSConstRadiusCircle::DMSConstRadiusCircle(QCanvas *canvas)
    : DMSCircle(canvas)
{
    m_364 = false;
    m_384 = 0;
    m_456 = "";
    m_464 = false;
    m_448 = "";
    m_460 = "";
}

DMSConstRadiusCircle::~DMSConstRadiusCircle()
{
    hide();
}

void DMSConstRadiusCircle::setRadius(QString text)
{
    setRadiusText(text);
    setRadiusExpression(text);
    if (!m_464)
        setRadiusExpression(m_448.replace(QRegExp("-"), "-1*"));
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
}

void DMSConstRadiusCircle::ComputePoint()
{
    if (m_408->dmsExist()) {
        setExist(true);
    } else {
        setExist(false);
        return;
    }
    if (m_464) {
        m_384 = m_448.toDouble() * DmsZoom;
        if (m_384 < 0) {
            setExist(false);
            return;
        }
    } else {
        if (ReplaceVariables(m_456, m_448, m_460)) {
            int error;
            m_384 = FunctionValue(m_456.latin1(), &error);
            if (error == 0) {
                setExist(true);
                if (m_384 < 0 || m_384 > 400) {
                    setExist(false);
                    return;
                }
                m_384 = m_384 * DmsZoom;
            } else if (error == 1 || error == 2) {
                setExist(false);
                m_384 = 0;
                return;
            }
        }
    }
    DMSCircle::ComputePoint();
}

void DMSConstRadiusCircle::setXYRadius()
{
    m_392 = m_384 / DmsZoomX;
}

void DMSConstRadiusCircle::save(QDataStream &s)
{
    s << 2;             // version
    s << m_408->m_76;
    s << m_452;
    s << (int)m_464;
    DMSCircle::save(s);
}

void DMSConstRadiusCircle::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSCircle Center Point!!!");
            return;
        }
        setCenter((DMSPoint *)item);
        QString radius;
        s >> radius;
        setRadius(radius);
    }
    if (version > 1) {
        int flag;
        s >> flag;
        m_464 = (flag == 1);
    }
    DMSCircle::load(s);
}

void DMSConstRadiusCircle::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    s << m_452;
    DMSCircle::saveBaseAttr(s);
}

void DMSConstRadiusCircle::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_452;
    DMSCircle::loadBaseAttr(s);
}

void DMSConstRadiusCircle::setCircleName()
{
}
