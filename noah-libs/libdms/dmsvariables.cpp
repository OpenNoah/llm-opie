// A named value or expression with its text on the drawing. An expression may use other variables.

#include "dmscolors.h"
#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>

#include <qapplication.h>
#include <qfont.h>
#include <qregexp.h>
#include <qtextcodec.h>

#include "autoinfomationdlg.h"
#include "dmscartoondlg.h"
#include "dmsglobals.h"
#include "dmshandle.h"
#include "dmsobjectlist.h"
#include "dmsvariables.h"
#include "mainwindow.h"
#include <qlayout.h>  // not needed; with it the compiler makes the same code as the vendor's

bool needShow;      // set by the settings of the statistics: execStat() shows its window

bool isstoreOK();

#ifndef __mips__
// Whether object is item or is reached from it through the lists of dependent objects
static bool dependsOn(DMSBaseAttribute *object, DMSBaseAttribute *item, int depth = 0)
{
    if (object == item || depth > 1000)
        return true;
    for (int i = 0; i < (int)item->m_180.count(); i++) {
        if (dependsOn(object, item->m_180.at(i), depth + 1))
            return true;
    }
    return false;
}
#endif

// Vendor bug: does not return for "asin(", "acos(", "atan(" without the closing bracket.
void DMSVariables::setvariableexp(QString expression)
{
    m_400 = expression;
    m_396 = expression;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->variableName();
#ifndef __mips__
        // The name is looked for in the plain text: a = asin(1) makes a depend on itself, and setModified() below then
        // calls itself until the stack is full. No such loops here.
        if (m_396.find(name) != -1 && dependsOn(variable, this))
            continue;
#endif
        if (m_396.find(name) != -1)
            variable->AddToRel(this);
    }
    if (!m_408)
        m_396 = m_396.replace(QRegExp("(-"), "(-1*");
    QString functions[3] = { "asin", "acos", "atan" };
    QString name = "";
    for (int i = 0; i < 3; i++) {
        name = functions[i];
        if (m_400.left(4) == name) {
            int j = 4;
            int depth = 0;
            for (; ; j++) {
#ifndef __mips__
                if (j >= (int)m_400.length())
                    break;
#endif
                ushort c = m_400.at(j).unicode();
                if (c == '(') {
                    depth++;
                } else if (c == ')') {
                    depth--;
                    if (depth == 0) {
                        if (m_400.at(j + 1).unicode() == 0)     // the whole expression is an angle
                            m_436 = 1;
                        break;
                    }
                }
            }
        }
    }
    setModified(true);
}

void DMSVariables::ComputePoint()
{
    if (m_408) {
        m_412 = 0;
        m_392 = m_396;
        if (m_376 != "")
            setText(QTextCodec::codecForName("GBK")->toUnicode(m_376.latin1()) + "="
                    + QTextCodec::codecForName("GBK")->toUnicode(PointSavePos(m_400.toDouble()).latin1()));
        else
            setText(tr("常量") + "=" + QTextCodec::codecForName("GBK")->toUnicode(PointSavePos(m_400.toDouble()).latin1()));
        m_384 = m_392.toDouble();
        if (m_436 == 1)
            setText(text() + QTextCodec::codecForName("GBK")->toUnicode("°"));
    } else {
        if (ReplaceVariables(m_404, m_396, m_392)) {
            int bad;
            m_384 = FunctionValue(m_404.latin1(), &bad);
            if (bad == 0) {
                m_412 = 0;
                if (fabs(m_384) < 0.0001)
                    m_384 = 0;
                if (m_376 != "")
                    setText(QTextCodec::codecForName("GBK")->toUnicode(m_376.latin1()) + "="
                            + QTextCodec::codecForName("GBK")->toUnicode(m_400.latin1()) + "=" + PointSavePos(m_384));
                else
                    setText(QTextCodec::codecForName("GBK")->toUnicode(m_400.latin1()) + "=" + PointSavePos(m_384));
                if (m_436 == 1)
                    setText(text() + QTextCodec::codecForName("GBK")->toUnicode("°"));
            } else if (bad == 1) {
                m_412 = 1;
                if (m_384 < 0) {
                    if (m_376 != "")        // the second "=" is missing here
                        setText(QTextCodec::codecForName("GBK")->toUnicode(m_376.latin1()) + "="
                                + QTextCodec::codecForName("GBK")->toUnicode(m_400.latin1()) + 
#ifdef NOAH_HOST_PORT
                                tr("=未定义"));
#else
                                tr("未定义"));
#endif
                    else
                        setText(QTextCodec::codecForName("GBK")->toUnicode(m_400.latin1()) + tr("=未定义"));
                } else {
                    if (m_376 != "")
                        setText(QTextCodec::codecForName("GBK")->toUnicode(m_376.latin1()) + "="
                                + QTextCodec::codecForName("GBK")->toUnicode(m_400.latin1()) + tr("=未定义"));
                    else
                        setText(QTextCodec::codecForName("GBK")->toUnicode(m_400.latin1()) + tr("=未定义"));
                }
            } else if (bad == 2) {
                m_412 = 2;
                if (m_376 != "")
                    setText(QTextCodec::codecForName("GBK")->toUnicode(m_376.latin1()) + "="
                            + QTextCodec::codecForName("GBK")->toUnicode(m_400.latin1()) + tr("=未定义"));
                else
                    setText(QTextCodec::codecForName("GBK")->toUnicode(m_400.latin1()) + tr("=未定义"));
            }
        } else {
            if (m_376 != "")
                setText(QTextCodec::codecForName("GBK")->toUnicode(m_376.latin1()) + "="
                        + QTextCodec::codecForName("GBK")->toUnicode(m_400.latin1()) + tr("=未定义"));
            else
                setText(QTextCodec::codecForName("GBK")->toUnicode(m_400.latin1()) + tr("=未定义"));
        }
    }
}

// Is the variable needed, directly or not, to compute the expression?
int DMSVariables::CheckDeadCircle(QString expression)
{
    QString text = "¤" + expression + "¤";
    QList<DMSVariables> list;
    QString pattern;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        pattern = "[¤,(,+,*,^,/,-]" + variable->variableName() + "[¤,),^,+,*,/,-]";
        if (text.find(QRegExp(pattern), 0) != -1) {
            int j;
            bool found = false;
            for (j = 0; j < (int)list.count(); j++) {
                if (variable == list.at(j))
                    found = true;
            }
            if (!found)
                list.append(variable);
        }
    }
    int count = list.count();
    for (int i = 0; i < count; i++)
        list.at(i)->GetDependList(list);
    for (int i = 0; i < (int)list.count(); i++) {
        if (list.at(i)->variableName() == variableName())
            return 1;
    }
    return 0;
}

// Adds the variables of the expression, then theirs.
void DMSVariables::GetDependList(QList<DMSVariables> &list)
{
    QString text = "¤" + m_396 + "¤";
    QString pattern;
    int first = list.count();
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        pattern = "[¤,(,+,*,^,/,-]" + variable->variableName() + "[¤,),^,+,*,/,-]";
        if (text.find(QRegExp(pattern), 0) != -1) {
            bool found = false;
            for (int j = 0; j < (int)list.count(); j++) {
                if (variable == list.at(j))
                    found = true;
            }
            if (!found)
                list.append(variable);
        }
    }
    int count = list.count() - first;
    for (int i = 0; i < count; i++)
        list.at(first + i)->GetDependList(list);
}

// Vendor: looks for the names in the new expression, not in the old one.
void DMSVariables::setChangeExpress(QString expression)
{
#ifdef NOAH_HOST_PORT
    QString text = m_400;           // the old one
#else
    QString text = expression;
#endif
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->variableName();
        if (text.find(name) != -1)
            variable->RemoveFromRel(this);
    }
    setvariableexp(expression);
}

void DMSVariables::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_376;
        s >> m_400;
        int on;
        s >> on;
        m_408 = (on == 1);
    }
    if (version > 1) {
        int on = 0;
        s >> on;
        m_416 = (on != 0);
    }
    if (version > 2) {
        int kind = 0;
        s >> kind;
        m_417 = kind;
    }
    if (version > 3) {
        int on = 0;
        s >> on;
        m_432 = (on == 1);
    }
    DMSBaseAttribute::load(s);
    setvariablename(m_376);
    setvariableexp(m_400);
    ComputePoint();
    setDmsHideName(false);
    if (dmsShown())
        show();
    variablelist.append(this);
}

DMSVariables::~DMSVariables()
{
    if (m_432)
        delOneMeasureTextPos();
}

// Collects one value for the statistics.
void DMSVariables::execStat()
{
    if (m_416) {
        if ((int)m_420.size() < StatValueCount) {
            tag_StatInfo info;
            info.m_0 = m_412;
            info.m_8 = m_384;
            m_420.push_back(info);
            if ((int)m_420.size() == StatValueCount && (int)m_420.size() > 0) {
                QString text;
                text += tr("变量");
                text += QTextCodec::codecForName("GBK")->toUnicode(m_376.latin1());
                text += tr("的数据统计已完成!");
                AutoInfomationDlg *dialog = new AutoInfomationDlg(0, 0);
                dialog->setInfomation(text);
                dialog->show();
                dialog->setWaitingTime(3);
                m_433 = true;
            }
            needShow = true;
        }
    }
    if (needShow) {
        if (isstoreOK()) {
            needShow = false;
            if (m_phandle->m_408)
                m_phandle->m_408->PauseAll();
            QApplication::postEvent(m_pMainWin, new QCustomEvent(1001));
        }
    }
}

DMSVariables::DMSVariables(QCanvas *canvas)
    : QCanvasText(canvas), DMSBaseAttribute(canvas)
{
    m_376 = "";
    m_384 = 0;
    setFont(QFont("宋体", 14, QFont::Bold));
    m_404 = "";
    m_408 = false;
    m_409 = true;
    m_396 = "";
    m_392 = "";
    m_416 = false;
    m_412 = 0;
    m_417 = 0;
    m_433 = false;
    m_432 = false;
    m_436 = 0;
}

void DMSVariables::saveStatData(QDataStream &s)
{
    int count = m_420.size();
    s << count;
    for (int i = 0; i < count; i++) {
        tag_StatInfo info = m_420[i];
        s << (int)info.m_0;
        s << info.m_8;
    }
}

// Are the values of all variables in the statistics there?
bool isstoreOK()
{
    for (int i = 0; i < variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        if (variable && variable->m_416 && !variable->m_433)
            return false;
    }
    return true;
}

void DMSVariables::loadStatData(QDataStream &s)
{
    int count = 0;
    s >> count;
    for (int i = 0; i < count; i++) {
        tag_StatInfo info;
        int kind = 0;
        s >> kind;
        info.m_0 = kind;
        s >> info.m_8;
        m_420.push_back(info);
    }
}

void DMSVariables::setXY(double x, double y)
{
    setX(x);
    setY(y);
}

void DMSVariables::setvariablename(QString name)
{
    m_376 = name;
}

void DMSVariables::save(QDataStream &s)
{
    s << 4;             // version
    s << m_376;
    s << m_400;
    s << (int)m_408;
    s << (int)m_416;
    s << (int)m_417;
    s << (int)m_432;
    DMSBaseAttribute::save(s);
}

void DMSVariables::saveBaseAttr(QDataStream &s)
{
    s << 2;             // version
    s << (int)m_416;
    s << (int)m_417;
    DMSBaseAttribute::saveBaseAttr(s);
}

void DMSVariables::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 1) {
        int on = 0;
        s >> on;
        m_416 = (on != 0);
        s >> on;
        m_417 = on;
    }
    DMSBaseAttribute::loadBaseAttr(s);
}

int DMSVariables::rtti() const
{
    return 0xa01;
}

void DMSVariables::setvariablevalue(double value)
{
    m_384 = value;
}

void DMSVariables::setAngleLabel(int on)
{
    m_436 = on;
}

double DMSVariables::getvariablevalue()
{
    return m_384;
}

void DMSVariables::compute()
{
    ComputePoint();
}
