// Base of all objects of a drawing: attributes, name, value text, saving and loading; and the function that creates an
// object from its type number in a .dms file.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"

#include <stdio.h>

#include <qcanvas.h>
#include <qdatastream.h>
#include <qtextcodec.h>

#include "dmsbaseattribute.h"
#include "dmsanglemark.h"
#include "dmsarc.h"
#include "dmscalculate.h"
#include "dmscanvas.h"
#include "dmscircle.h"
#include "dmscirclegugan.h"
#include "dmsconstradiuscircle.h"
#include "dmsconstrainpoint.h"
#include "dmsctrlbutton.h"
#include "dmsdiameterarc.h"
#include "dmsdiametercircle.h"
#include "dmsdiamond.h"
#include "dmsellipse.h"
#include "dmsexpressiontext.h"
#include "dmsfan.h"
#include "dmsfiveconic.h"
#include "dmsformulaimage.h"
#include "dmsfunction.h"
#include "dmsfunctionconic.h"
#include "dmsfunctionintegral.h"
#include "dmsfunctionreal.h"
#include "dmsglobals.h"
#include "dmsgroup.h"
#include "dmshyperbola.h"
#include "dmsimage.h"
#include "dmsinequalarea.h"
#include "dmsintersectpoint.h"
#include "dmslengthsegment.h"
#include "dmsline.h"
#include "dmslinearplanning.h"
#include "dmslinelabel.h"
#include "dmslinelabel1l.h"
#include "dmslineratio.h"
#include "dmslink.h"
#include "dmsmeasureitem.h"
#include "dmsmeasurementacuteangle.h"
#include "dmsmeasurementline.h"
#include "dmsmeasuretwoitem.h"
#include "dmsmpoint.h"
#include "dmsnp.h"
#include "dmsobjectlist.h"
#include "dmsobjectpoint.h"
#include "dmsonpoint.h"
#include "dmsparabola.h"
#include "dmsparallelline.h"
#include "dmsparallelogram.h"
#include "dmsparallelsegment.h"
#include "dmsparallelvector.h"
#include "dmsparameterpoint.h"
#include "dmsperbisector.h"
#include "dmsperpendicularline.h"
#include "dmspersegment.h"
#include "dmspluralnroot.h"
#include "dmspntiterate.h"
#include "dmspoint.h"
#include "dmspointlink.h"
#include "dmspolygon.h"
#include "dmsradiusarc.h"
#include "dmsradiuscircle.h"
#include "dmsradiusfan.h"
#include "dmsray.h"
#include "dmsrectangle.h"
#include "dmsregion.h"
#include "dmsrelatepoint.h"
#include "dmssolvefunctionroot.h"
#include "dmssquare.h"
#include "dmstangentcircle.h"
#include "dmstangentline.h"
#include "dmstangenttwocricleline.h"
#include "dmstext.h"
#include "dmsthermometer.h"
#include "dmsthreearc.h"
#include "dmsthreecircle.h"
#include "dmsthreefan.h"
#include "dmsthreepointangle.h"
#include "dmsthreepointsbow.h"
#include "dmstrapezoid.h"
#include "dmstrapezoidis.h"
#include "dmstrapezoidra.h"
#include "dmstriangle.h"
#include "dmstrianglewithcenter.h"
#include "dmstwoline.h"
#include "dmsunmovepoint.h"
#include "dmsvariables.h"
#include "dmsvector.h"
#include "dmsvectoraddminus.h"
#include "dmsvectorop.h"
#include "dmszline.h"
#include "dmshostinit.h"

int DMSBaseAttribute::iAdjustID = 5000;
int DMSBaseAttribute::objectId;
QList<DMSBaseAttribute> DMSBaseAttribute::m_ItemIdList;

#ifndef __mips__
// All objects there are. (m_ItemIdList is emptied before the objects are deleted.)
static QPtrDict<DMSBaseAttribute> &allObjects()
{
    static QPtrDict<DMSBaseAttribute> *objects = new QPtrDict<DMSBaseAttribute>(1009);
    return *objects;
}

bool DMSBaseAttribute::exists(const DMSBaseAttribute *item)
{
    return allObjects().find((void *)item) != 0;
}
#endif
int DMSBaseAttribute::iTimeNumber;

DMSBaseAttribute::DMSBaseAttribute(QCanvas *)
    : m_128(0)
{
    m_76 = objectId++;
    m_44 = false;
    m_ItemIdList.append(this);
#ifndef __mips__
    allObjects().insert(this, this);
#endif
    m_84 = 1;
    m_88 = 1;
    m_92 = Qt::black;
    m_100 = QPen(m_92, m_84, (Qt::PenStyle)m_88);
    m_116 = false;
    m_117 = true;
    m_124 = "";
    m_132 = false;
    m_133 = false;
    m_134 = false;
    m_135 = false;
    m_136 = false;
    m_140 = 0;
    m_104 = Qt::red;
    m_112.setStyle((Qt::BrushStyle)m_140);
    m_152 = 50;
    m_48 = 4;
    m_176 = 2;
    m_160 = 0;
    m_156 = 2;
    m_80 = 1;
    m_164 = true;
    m_220 = 0;
    m_216 = 0;
    initExpressObject();
    m_224 = false;
    m_45 = false;
    if (m_pCanvas)
        m_pCanvas->AddUpdateItem(this);
    m_165 = true;
    m_244 = -1;
    m_245 = false;
    m_180.setAutoDelete(false);
    m_228 = 0;
    m_232 = 0;
    m_56 = 0;
    m_64 = 0;
    m_212 = 0;
    m_72 = 0;
    m_236 = 0;
    m_240 = 0;
    m_120 = 0;
    m_292 = 0;
}

DMSBaseAttribute::~DMSBaseAttribute()
{
#ifndef __mips__
    allObjects().remove(this);
#endif
    if (m_128)
        delete m_128;
    removeObjectName(m_124);
    if (m_216) {
        delete m_216;
        m_216 = 0;
    }
    m_180.clear();
    if (m_pCanvas)
        m_pCanvas->RemoveUpdateItem(this);
    if (m_220)
        delete m_220;
    if (m_224) {
        delOneMeasureTextPos();
        if (m_dmeasureTexty >= 10)
            m_dmeasureTexty -= 10;
        else
            m_dmeasureTexty = 0;
    }
    m_ItemIdList.remove(this);
}

void DMSBaseAttribute::compute()
{
    ComputePoint();
    setModified(false);
    if (m_245) {
        if (m_248.count() == 0 && m_280.size() != 0) {
            for (unsigned i = 0; i < m_280.size(); i++) {
                DMSBaseAttribute *item = m_pDMSObjectList->find(m_280[i]);
                if (item)
                    m_248.append((DMSVariables *)item);
            }
        }
        int rgb[3];
        rgb[0] = m_92.red();
        rgb[1] = m_92.green();
        rgb[2] = m_92.blue();
        // vendor: more than three variables write behind the array; elsewhere they are ignored
#ifdef __mips__
        for (int i = 0; i < m_248.count(); i++)
#else
        for (int i = 0; i < m_248.count() && i < 3; i++)
#endif
            rgb[i] = dmsInt(m_248.at(i)->m_384) % 255;
        m_92.setRgb(rgb[0], rgb[1], rgb[2]);
        setDmsColor(m_92);
    }
}

void DMSBaseAttribute::setDmsHide(bool on)
{
    m_117 = on;
    getThisPointer()->setVisible(on);
}

void DMSBaseAttribute::setDmsHideAndEnable(bool on)
{
    m_164 = on;
    setDmsHide(on);
    m_44 = true;
}

void DMSBaseAttribute::setDmsRelHide(bool)
{
}

void DMSBaseAttribute::setDmsHideNameAndEnable(bool on)
{
    m_116 = on;
    if (m_128)
        m_128->setVisible(on);
}

void DMSBaseAttribute::setExist(bool on)
{
    m_165 = on;
    if (on) {
        if (m_164) {
            setDmsHide(true);
            setDmsHideExp1(m_212);
            setDmsHideName(m_116);
        } else {
            setDmsHide(false);
            setDmsHideExp1(m_212);
            setDmsHideName(m_116);
        }
    } else {
        setDmsHide(false);
        if (m_128)
            m_128->setVisible(false);
        if (m_216) {
            m_216->setVisible(false);
            m_220->setVisible(false);
        }
        setModified(true);
    }
}

void DMSBaseAttribute::setExpressForm(unsigned char form)
{
    m_72 = form;
    setModified(true);
    if (m_pCanvas)
        m_pCanvas->update();
}

void DMSBaseAttribute::initExpressObject()
{
    if (!m_220) {
        m_220 = new DMSFormulaImage(m_pCanvas);
        m_220->setItem(this);
    }
    if (!m_216) {
        m_216 = new DMSExpressionText(m_pCanvas);
        m_216->setItem(this);
        QFont font = m_216->font();
        font.setPointSize(12);
        font.setWeight(QFont::Bold);
        m_216->setFont(font);
    }
}

void DMSBaseAttribute::setDmsHideExp1(unsigned char show)
{
    m_212 = show;
    initExpressObject();
    switch (m_212) {
    case 1:
        m_216->setVisible(false);
        m_220->setVisible(false);
        setModified(true);
        break;
    case 2:
        m_216->setVisible(false);
        m_220->setVisible(true);
        setModified(true);
        break;
    default:
        m_216->setVisible(false);
        m_220->setVisible(false);
        break;
    }
}

void DMSBaseAttribute::setDmsHideExp(unsigned char show)
{
    setDmsHideExp1(show);
    if (m_pCanvas)
        m_pCanvas->update();
}

void DMSBaseAttribute::setExpression(QString text)
{
    initExpressObject();
    if (m_212 == 1) {
        if (text.find("^") != -1 || text.find("/") != -1) {
            m_220->setVisible(true);
            m_216->setVisible(false);
            m_220->setFormulaString(text);
            m_244 = true;
        } else {
            m_220->setVisible(false);
            m_216->setVisible(true);
            m_216->setText(text);
            m_244 = false;
        }
    }
}

QString DMSBaseAttribute::expression()
{
    QString text;
    if (m_216)
        text = m_216->text();
    return text;
}

void DMSBaseAttribute::setFormulaPos(int, int)
{
    initExpressObject();
    if (!m_224) {
        m_224 = true;
        allotmeasureTextPos();
        m_220->move(m_dmeasureTextx, m_dmeasureTexty);
        m_216->move(m_dmeasureTextx, m_dmeasureTexty);
        m_dmeasureTexty += 10;
    }
}

void DMSBaseAttribute::setNameObject(QCanvasText *text)
{
    m_128 = text;
    text->setText(m_124);
    ((QCanvasText *)m_128)->setColor(QColor(160, 100, 90));
}

void DMSBaseAttribute::setDmsNameStr(QString name)
{
    m_124 = name;
    if (name.length() != 0) {
        if (!m_128) {
            m_128 = new QCanvasText(m_pCanvas);
            ((QCanvasText *)m_128)->setFont(QFont("宋体", 12, QFont::Bold, true));
            QCanvasItem *item = getThisPointer();
            m_128->move(item->x() + m_56, item->y() + m_64);
        }
        ((QCanvasText *)m_128)->setText(QTextCodec::codecForName("GBK")->toUnicode(m_124.latin1()));
        m_116 = true;
        m_128->setVisible(true);
    } else if (m_128) {
        ((QCanvasText *)m_128)->setText(QTextCodec::codecForName("GBK")->toUnicode(m_124.latin1()));
        m_116 = false;
        m_128->setVisible(false);
    }
}

void DMSBaseAttribute::setDmsInterval(int ms)
{
    m_152 = ms;
    m_156 = ms / 50;
    if (m_156 <= 0)
        m_156 = 1;
}

void DMSBaseAttribute::SetFocus(bool on)
{
    m_45 = on;
    if (on) {
        m_168 = QColor(m_92);
        setDmsColor(s_colorFocus);
    } else {
        setDmsColor(m_168);
    }
}

void DMSBaseAttribute::AnimateFocus(int, int)
{
}

void DMSBaseAttribute::setDmsBrush(QBrush brush)
{
    m_112 = brush;
    m_104 = brush.color();
    m_140 = m_112.style();
}

void DMSBaseAttribute::setDmsPen(QPen pen)
{
    m_100 = pen;
    m_92 = pen.color();
    int style = pen.style();
    int width = pen.width();
    m_84 = width;
    m_88 = style;
}

void DMSBaseAttribute::setModified(bool on)
{
    m_44 = on;
    if (on)
        setRelModified(true);
}

void DMSBaseAttribute::setRelModified(bool on)
{
    QListIterator<DMSBaseAttribute> it(m_180);
    DMSBaseAttribute *item;
    while ((item = it.current()) != 0) {
        item->setModified(on);
        ++it;
    }
}

void DMSBaseAttribute::AddToRel(DMSBaseAttribute *item)
{
    for (int i = 0; i < (int)m_180.count(); i++) {
        if (item == m_180.at(i))
            return;
    }
    m_180.append(item);
}

void DMSBaseAttribute::RemoveFromRel(DMSBaseAttribute *item)
{
    m_180.remove(item);
}

void DMSBaseAttribute::removeFromBaseItemList(DMSBaseAttribute *item)
{
    m_ItemIdList.remove(item);
}

void DMSBaseAttribute::clearItemList()
{
    objectId = 0;
    m_ItemIdList.setAutoDelete(false);
    m_ItemIdList.clear();
}

void DMSBaseAttribute::saveBaseAttr(QDataStream &s)
{
    DMSBaseAttribute::save(s);
}

void DMSBaseAttribute::loadBaseAttr(QDataStream &s)
{
    DMSBaseAttribute::load(s);
    if (m_117)
        getThisPointer()->show();
    else
        getThisPointer()->hide();
}

void DMSBaseAttribute::saveBaseAttrNoPic(QDataStream &s)
{
    DMSBaseAttribute::saveBaseAttr(s);
}

void DMSBaseAttribute::loadBaseAttrNoPic(QDataStream &s)
{
    DMSBaseAttribute::loadBaseAttr(s);
}

void DMSBaseAttribute::save(QDataStream &s)
{
    s << 6;             // version
    s << m_76;
    QCanvasItem *item = getThisPointer();
    s << item->x();
    s << item->y();
    s << item->z();
    s << m_56;
    s << m_64;
    s << m_84;
    s << m_88;
    s << m_92.red() << m_92.green() << m_92.blue();
    s << m_104.red() << m_104.green() << m_104.blue();
    s << (int)m_116;
    s << (int)m_117;
    s << m_124;
    s << (int)m_132;
    s << (int)m_133;
    s << (int)m_134;
    s << (int)m_135;
    s << (int)m_136;
    s << m_140;
    s << m_152;
    s << m_160;
    s << m_176;
    s << m_48;
    s << (Q_INT8)m_212;
    s << (Q_INT8)m_72;
    s << m_236;
    s << m_240;
    s << m_228;
    s << m_80;
    s << (int)m_164;
    s << (int)m_165;
    s << m_120;
    s << m_292;
    s << (int)m_245;
    s << m_248.count();
    for (int i = 0; i < m_248.count(); i++)
        s << m_248.at(i)->m_76;
    s << (int)m_224;
    if (m_224) {
        s << m_220->m_64;
        s << m_220->m_68;
    }
    if (m_224) {
        s << m_216->m_80;
        s << m_216->m_84;
    }
}

void DMSBaseAttribute::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_76;
        if (m_76 >= objectId)
            objectId = m_76 + 1;
        double d = 0;
        QCanvasItem *item = getThisPointer();
        s >> d;
        item->setX(d);
        s >> d;
        item->setY(d);
        s >> d;
        item->setZ(d);
        int i = 0;
        s >> m_56;
        s >> m_64;
        s >> m_84;
        s >> i;
        m_88 = i;
        int r, g, b;
        s >> r >> g >> b;
        m_92.setRgb(r, g, b);
        m_100 = QPen(m_92, m_84, (Qt::PenStyle)m_88);
        s >> r >> g >> b;
        m_104.setRgb(r, g, b);
        m_112.setColor(m_104);
        s >> i;
        int showName = i;
        s >> i;
        m_117 = i == 1;
        s >> m_124;
        setDmsNameStr(m_124);
        setDmsHideName(showName == 1);
        s >> i;
        m_132 = i == 1;
        s >> i;
        m_133 = i == 1;
        s >> i;
        m_134 = i == 1;
        s >> i;
        m_135 = i == 1;
        s >> i;
        m_136 = i == 1;
        s >> i;
        m_140 = i;
        m_112.setStyle((Qt::BrushStyle)m_140);
        s >> m_152;
        setDmsInterval(m_152);
        s >> m_160;
        s >> i;
        m_176 = i;
        s >> m_48;
        s >> (Q_INT8 &)m_212;
        s >> (Q_INT8 &)m_72;
        setDmsHideExp1(m_212);
        s >> m_236;
        s >> m_240;
        s >> i;
        m_228 = i;
        s >> m_80;
        int on;
        s >> on;
        m_164 = on;
    }
    if (version > 1) {
        int on = 0;
        s >> on;
        m_165 = on == 1;
    }
    if (version > 2)
        s >> m_120;
    if (version > 3)
        s >> m_292;
    if (version > 4) {
        int n = 0;
        int id = 0;
        s >> n;
        m_245 = n == 1;
        s >> n;
        for (int i = 0; i < n; i++) {
            s >> id;
            m_280.push_back(id);
        }
        s >> n;
        m_224 = n == 1;
        if (m_224) {
            int y = 0;
            int x = 0;
            s >> y;
            s >> x;
            m_220->move(y, x);
        }
    }
    if (version > 5) {
        if (m_224) {
            int x = 0;
            int y = 0;
            s >> x;
            s >> y;
            m_216->move(x, y);
        }
    }
}

void DMSBaseAttribute::saveNoPic(QDataStream &s)
{
    s << 1;
    s << m_76;
}

void DMSBaseAttribute::loadNoPic(QDataStream &s)
{
    int version;
    s >> version;
    s >> m_76;
    if (m_76 > objectId)
        objectId = m_76 + 1;
}

int DMSBaseAttribute::getRTTI()
{
    return 0;
}

void DMSBaseAttribute::ComputePoint()
{
}

void DMSBaseAttribute::timerEvent(QTimerEvent *)
{
}

void DMSBaseAttribute::startPublicTimer()
{
}

void DMSBaseAttribute::addTimerNumber()
{
    iTimeNumber++;
}

void DMSBaseAttribute::setDmsID(int id)
{
    if (id > objectId)
        m_76 = id;
}

void DMSBaseAttribute::forceSetDmsID(int id)
{
    m_76 = id;
}

void DMSBaseAttribute::initObjectID()
{
    objectId = 0;
}

void DMSBaseAttribute::resetID()
{
    m_76 = objectId;
    objectId++;
}

QDataStream &operator<<(QDataStream &s, DMSBaseAttribute &item)
{
    s << item.getRTTI();
    item.save(s);
    return s;
}

// Creates and reads the next object. For an unknown type number *item is 0 and nothing else is read.
QDataStream &operator>>(QDataStream &s, DMSBaseAttribute **item)
{
    int type = 0;
    s >> type;
    *item = 0;
    switch (type) {
    case -1:
        *item = new DMSTwoLine(m_pCanvas);
        break;
    case 0x11:
        *item = new DMSTangentTwoCricleLine(m_pCanvas);
        break;
    case 0x12:
        *item = new DMSTangentLine(m_pCanvas);
        break;
    case 0x301:
        *item = new DMSPoint(m_pCanvas);
        break;
    case 0x302:
        *item = new DMSConstrainPoint(m_pCanvas);
        break;
    case 0x303:
        *item = new DMSParameterPoint(m_pCanvas);
        break;
    case 0x304:
        *item = new DMSMPoint(m_pCanvas);
        break;
    case 0x305:
        *item = new DMSONPoint(m_pCanvas);
        break;
    case 0x306:
        *item = new DMSUnMovePoint(m_pCanvas);
        break;
    case 0x307:
        *item = new DMSObjectPoint(m_pCanvas);
        break;
    case 0x411:
        *item = new DMSCircle(m_pCanvas);
        break;
    case 0x412:
        *item = new DMSRadiusCircle(m_pCanvas);
        break;
    case 0x413:
        *item = new DMSDiameterCircle(m_pCanvas);
        break;
    case 0x414:
        *item = new DMSThreeCircle(m_pCanvas);
        break;
    case 0x416:
        *item = new DMSTangentCircle(m_pCanvas);
        break;
    case 0x420:
        *item = new DMSArc(m_pCanvas);
        break;
    case 0x422:
        *item = new DMSRadiusArc(m_pCanvas);
        break;
    case 0x423:
        *item = new DMSDiameterArc(m_pCanvas);
        break;
    case 0x424:
        *item = new DMSThreeArc(m_pCanvas);
        break;
    case 0x430:
        *item = new DMSFan(m_pCanvas);
        break;
    case 0x432:
        *item = new DMSRadiusFan(m_pCanvas);
        break;
    case 0x433:
        *item = new DMSThreeFan(m_pCanvas);
        break;
    case 0x440:
        *item = new DMSConstRadiusCircle(m_pCanvas);
        break;
    case 0x511:
        *item = new DMSZLine(m_pCanvas);
        break;
    case 0x512:
        *item = new DMSPerBisector(m_pCanvas);
        break;
    case 0x513:
        *item = new DMSParallelLine(m_pCanvas);
        break;
    case 0x514:
        *item = new DMSPerpendicularLine(m_pCanvas);
        break;
    case 0x521:
        *item = new DMSVector(m_pCanvas);
        break;
    case 0x522:
        *item = new DMSParallelVector(m_pCanvas);
        break;
    case 0x523:
        *item = new DMSVectorOP(m_pCanvas);
        break;
    case 0x524:
        *item = new DMSVectorAddMinus(m_pCanvas);
        break;
    case 0x525:
        *item = new DMSPluralNRoot(m_pCanvas);
        break;
    case 0x530:
        *item = new DMSLine(m_pCanvas);
        break;
    case 0x532:
        *item = new DMSParallelSegment(m_pCanvas);
        break;
    case 0x533:
        *item = new DMSPerSegment(m_pCanvas);
        break;
    case 0x540:
        *item = new DMSLengthSegment(m_pCanvas);
        break;
    case 0x550:
        *item = new DMSRay(m_pCanvas);
        break;
    case 0x560:
        *item = new DMSMeasurementLine(m_pCanvas);
        break;
    case 0x573:
        *item = new DMSCircleGugan(m_pCanvas);
        break;
    case 0x574:
        *item = new DMSIntervalStepGugan(m_pCanvas);
        break;
    case 0x610:
        *item = new DMSFiveConic(m_pCanvas);
        break;
    case 0x621:
        *item = new DMSEllipseFocusLenght(m_pCanvas);
        break;
    case 0x622:
        *item = new DMSEllipseThreePoint(m_pCanvas);
        break;
    case 0x631:
        *item = new DMSHyperbolaFocusOnPoint(m_pCanvas);
        break;
    case 0x632:
        *item = new DMSHyperbolaFocusLenght(m_pCanvas);
        break;
    case 0x641:
        *item = new DMSParabolaFocusOnLinePoint(m_pCanvas);
        break;
    case 0x642:
        *item = new DMSParabolaFocusLine(m_pCanvas);
        break;
    case 0x650:
        *item = new DMSFunctionConic(m_pCanvas);
        break;
    case 0x711:
        *item = new DMSPolygon(m_pCanvas);
        break;
    case 0x712:
        *item = new DMSNP(m_pCanvas);
        break;
    case 0x721:
        *item = new DMSTriangle(m_pCanvas);
        break;
    case 0x722:
        *item = new DMSTriangleWithCenter(m_pCanvas);
        break;
    case 0x731:
        *item = new DMSRectangle(m_pCanvas);
        break;
    case 0x732:
        *item = new DMSSquare(m_pCanvas);
        break;
    case 0x733:
        *item = new DMSParallelogram(m_pCanvas);
        break;
    case 0x734:
        *item = new DMSDiamond(m_pCanvas);
        break;
    case 0x735:
        *item = new DMSTrapezoid(m_pCanvas);
        break;
    case 0x736:
        *item = new DMSTrapezoidIS(m_pCanvas);
        break;
    case 0x737:
        *item = new DMSTrapezoidRA(m_pCanvas);
        break;
    case 0x740:
        *item = new DMSRegion(m_pCanvas);
        break;
    case 0x811:
        *item = new DMSThreePointAngle(m_pCanvas);
        break;
    case 0x813:
        *item = new DMSBisectorAngle(m_pCanvas);
        break;
    case 0x821:
        *item = new DMSTwoPointConstAngle(m_pCanvas);
        break;
    case 0x822:
        *item = new DMSLineConstAngle(m_pCanvas);
        break;
    case 0x830:
        *item = new DMSMeasureMentAngle(m_pCanvas);
        break;
    case 0x840:
        *item = new DMSMeasureMentAcuteAngle(m_pCanvas);
        break;
    case 0x911:
        *item = new DMSLineLabel1L(m_pCanvas);
        break;
    case 0x912:
        *item = new DMSLineLabel(m_pCanvas);
        break;
    case 0x920:
        *item = new DMSAngleMark(m_pCanvas);
        break;
    case 0xa01:
        *item = new DMSVariables(m_pCanvas);
        break;
    case 0xa02:
        *item = new DMSCalculate(m_pCanvas);
        break;
    case 0xa03:
        *item = new DMSMeasureItem(m_pCanvas);
        break;
    case 0xa04:
        *item = new DMSMeasureTwoItem(m_pCanvas);
        break;
    case 0xa05:
        *item = new DMSLineRatio(m_pCanvas);
        break;
    case 0xb01:
        *item = new DMSText(m_pCanvas);
        break;
    case 0xb02:
        *item = new DMSImage(m_pCanvas);
        break;
    case 0xc20:
        *item = new DMSLink(m_pCanvas);
        break;
    case 0xc21:
        *item = new DMSGroup(m_pCanvas);
        break;
    case 0xc50:
        *item = new DMSFunction(m_pCanvas);
        break;
    case 0xc70:
        *item = new DMSIntersectPoint(m_pCanvas);
        break;
    case 0xc80:
        *item = new DMSFunctionReal(m_pCanvas);
        break;
    case 0xc90:
        *item = new DMSLinearPlanning(m_pCanvas);
        break;
    case 0xc91:
        *item = new DMSPntIterate(m_pCanvas);
        break;
    case 0xc92:
        *item = new DMSSolveFunctionRoot(m_pCanvas);
        break;
    case 0xc93:
        *item = new DMSFunctionIntegral(m_pCanvas);
        break;
    case 0xc94:
        *item = new DMSPointLink(m_pCanvas);
        break;
    case 0xc95:
        *item = new DMSThreePointsBow(m_pCanvas);
        break;
    case 0xc97:
        *item = new DMSThermometer(m_pCanvas);
        break;
    case 0xc98:
        *item = new DMSInequalArea(m_pCanvas);
        break;
    case 0xca0:
        *item = new DMSCtrlButton(m_pCanvas);
        break;
    case 0x1ed1:
        *item = new DMSRelatePoint(m_pCanvas);
        break;
    default:
        printf("--------------------------------------\n");
        printf("-----load object error!!!!!!!---------\n");
        printf("--------------------------------------\n");
        return s;
    }
    (*item)->load(s);
    return s;
}
