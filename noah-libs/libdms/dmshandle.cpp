#include <iostream>     // vendor: not used
#include "dmsnames.h"
#include "dmscolors.h"
#include "dmscolortable.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <algorithm>
#include <list>

#include <qapplication.h>
#include <qbrush.h>
#include <qcanvas.h>
#include <qcheckbox.h>
#include <qcombobox.h>
#include <qglist.h>
#include <qgroupbox.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlcdnumber.h>
#include <qlineedit.h>
#include <qlistbox.h>
#include <qlistview.h>
#include <qmap.h>
#include <qmessagebox.h>
#include <qmultilineedit.h>
#include <qpainter.h>
#include <qpen.h>
#include <qpixmap.h>
#include <qpointarray.h>
#include <qpopupmenu.h>
#include <qpushbutton.h>
#include <qradiobutton.h>
#include <qregexp.h>
#include <qspinbox.h>
#include <qtable.h>
#include <qtabwidget.h>
#include <qtextbrowser.h>
#include <qtextcodec.h>
#include <qtextview.h>
#include <qtimer.h>
#include <qvaluelist.h>
#include <qwidgetstack.h>

#include "buffonthrowingpin.h"
#include "cdinputdialog.h"
#include "cmathparser.h"
#include "config.h"
#include "dmathview.h"
#include "dms4p.h"
#include "dmsanglemark.h"
#include "dmsarc.h"
#include "dmsaxesandgriditem.h"
#include "dmsbaseattribute.h"
#include "dmsbinarysolvefunctiondlg.h"
#include "dmscalculate.h"
#include "dmscanvas.h"
#include "dmscartoondlg.h"
#include "dmscircle.h"
#include "dmscirclegugan.h"
#include "dmsconfigdlg.h"
#include "dmsconstradiuscircle.h"
#include "dmsconstrainpoint.h"
#include "dmsctrlbutton.h"
#include "dmsdialog.h"
#include "dmsdiameterarc.h"
#include "dmsdiametercircle.h"
#include "dmsdiamond.h"
#include "dmsdrawfunchelpdlg.h"
#include "dmsellipse.h"
#include "dmsexpressiontext.h"
#include "dmsfan.h"
#include "dmsfiveconic.h"
#include "dmsformulaimage.h"
#include "dmsfunction.h"
#include "dmsfunctionconic.h"
#include "dmsfunctionconicdlg.h"
#include "dmsfunctionintegral.h"
#include "dmsfunctionreal.h"
#include "dmsfuntabledlg.h"
#include "dmsgeometry.h"
#include "dmsgiacfunction.h"
#include "dmsglobals.h"
#include "dmsgroup.h"
#include "dmsguganfrm.h"
#include "dmshandle.h"
#include "dmshidenamedlg.h"
#include "dmshyperbola.h"
#include "dmsimage.h"
#include "dmsimagedialog.h"
#include "dmsinequalarea.h"
#include "dmsinequaldialog.h"
#include "dmsinput.h"
#include "dmsiteratenet.h"
#include "dmsintegraldlg.h"
#include "dmsintersectpoint.h"
#include "dmslengthsegment.h"
#include "dmsline.h"
#include "dmslineardialog.h"
#include "dmslinearplanning.h"
#include "dmslinelabel.h"
#include "dmslinelabel1l.h"
#include "dmslineratio.h"
#include "dmslink.h"
#include "dmsmeasureitem.h"
#include "dmsmeasurementacuteangle.h"
#include "dmsmeasurementline.h"
#include "dmsmeasuretwoitem.h"
#include "dmsmessagebox.h"
#include "dmsmovebtndlg.h"
#include "dmsmovedlg.h"
#include "dmsmpoint.h"
#include "dmsnameposdlg.h"
#include "dmsnewtonsolvefunctiondlg.h"
#include "dmsnp.h"
#include "dmsnumtable.h"
#include "dmsobjectlist.h"
#include "dmsobjectpoint.h"
#include "dmsonpoint.h"
#include "dmspanelpushbutton.h"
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
#include "dmspntitrdlg.h"
#include "dmspoint.h"
#include "dmspointlink.h"
#include "dmspolygon.h"
#include "dmspropertydlg.h"
#include "dmsradiusarc.h"
#include "dmsradiuscircle.h"
#include "dmsradiusfan.h"
#include "dmsray.h"
#include "dmsrecord.h"
#include "dmsrectangle.h"
#include "dmsregion.h"
#include "dmsrelatepoint.h"
#include "dmssetmapdlg.h"
#include "dmssetnpdlg.h"
#include "dmssetratiodlg.h"
#include "dmssetsegmentlengthdlg.h"
#include "dmssimulatedlg.h"
#include "dmsskinbutton.h"
#include "dmssolvefunctionroot.h"
#include "dmssquare.h"
#include "dmsstatsettingdlg.h"
#include "dmsstattable.h"
#include "dmstangent1cline.h"
#include "dmstangent2cline.h"
#include "dmstangentcircle.h"
#include "dmstangentline.h"
#include "dmstangenttwocricleline.h"
#include "dmstangram.h"
#include "dmstangramdlg.h"
#include "dmstext.h"
#include "dmsthermometer.h"
#include "dmsthreearc.h"
#include "dmsthreecircle.h"
#include "dmsthreefan.h"
#include "dmsthreepointangle.h"
#include "dmsthreepointsbow.h"
#include "dmstrace.h"
#include "dmstracepixmap.h"
#include "dmstranslate.h"
#include "dmstrapezoid.h"
#include "dmstrapezoidis.h"
#include "dmstrapezoidra.h"
#include "dmstriangle.h"
#include "dmstrianglewithcenter.h"
#include "dmstwoline.h"
#include "dmstypes.h"
#include "dmsunmovepoint.h"
#include "dmsvariablecolordlg.h"
#include "dmsvariables.h"
#include "dmsvector.h"
#include "dmsvectoraddminus.h"
#include "dmsvectorop.h"
#include "dmszline.h"
#include "mainwindow.h"
#include "../libnmui/nmfilebrowser.h"
#include "mylabel.h"
#include "nmqdialog.h"
#include "translatedlg.h"

#include "dmshostinit.h"
#include <qtextstream.h>  // not needed; with it the compiler makes the same code as the vendor's
#include <qtoolbutton.h>  // not needed; with it the compiler makes the same code as the vendor's

// colours of the regions, one after the other
QRect SelectedRect;     // a few pixels round the point where the pen went down
int animatetime;
int intervaltime;
int isaliasedLine;
int Pointnumber;            // decimals of the coordinates and measured values shown
int PicLevelPresion;
int m_dmeasureTextx;
int m_dmeasureTexty;
QList<DMSVariables> variablelist;
QList<DMSPoint> RootList;       // points copied by the last transformation ...
QList<DMSPoint> CopyList;       // ... and their copies
bool Tran_Check_ReCord;         // several objects are being moved: a shared point moves once

static bool s_closed;       // addObjectPoint(): the first point was selected again
static NMFileBrowser *s_fileBrowser;

void allotmeasureTextPos()
{
    if (m_dmeasureTexty >= DmsHeigth - 20) {
        m_dmeasureTextx += 100;
        m_dmeasureTexty = -15;
        if (m_dmeasureTextx >= DmsWidth)
            m_dmeasureTextx = 0;
    }
    m_dmeasureTexty += 15;
}

void delOneMeasureTextPos()
{
    if (m_dmeasureTexty >= 0) {
        m_dmeasureTexty -= 15;
    } else if (m_dmeasureTextx >= 100) {
        m_dmeasureTextx -= 100;
        m_dmeasureTexty = 180;
    } else {
        m_dmeasureTexty = -15;
        m_dmeasureTextx = 0;
    }
}

void DMSHandle::SetFocus(QCanvasItem *item, bool on, int)
{
    switch (item->rtti() & 0xff00) {
    case 0x300:
        ((DMSPoint *)item)->SetFocus(on);
        break;
    case 0x500:
        ((DMSLine *)item)->SetFocus(on);
        break;
    }
}

int DMSHandle::GetLineType(int kind)
{
    switch (kind & 0xfff0) {
    case 0x520:
        return 3;
    case 0x530:
    case 0x540:
        return 1;
    case 0x550:
        return 2;
    }
    return 0;
}

int DMSHandle::DrawItemByStruct(Tag_CDMSLine line)
{
    return 0;
}

void DMSHandle::addFocusAndPointParabola(QPoint pt)
{
}

void DMSHandle::addTwoPointHyperbola(QPoint pt)
{
}

void DMSHandle::addTwoLineAngle(QPoint pt)
{
}

void DMSHandle::addLineOnPointConstAngle(QPoint pt)
{
}

DMSBaseAttribute *DMSHandle::ItemToBase(QCanvasItem *item, int index)
{
    if (index == 10)
        return (DMSPoint *)item;
    if (index == 20)
        return (DMSLine *)item;
    switch (item->rtti() & 0xff00) {
    case 0x300:
        return (DMSPoint *)item;
    case 0x400:
        switch (item->rtti() & 0xfff0) {
        case 0x410:
            return (DMSCircle *)item;
        case 0x420:
            return (DMSArc *)item;
        case 0x430:
            return (DMSFan *)item;
        case 0x440:
            return (DMSConstRadiusCircle *)item;
        }
        break;
    case 0x500:
        return (DMSLine *)item;
    }
    switch (item->rtti()) {
    case 1552:
    case 1569:
    case 1570:
    case 1585:
    case 1586:
    case 1601:
    case 1602:
    case 1616:
        return (DMSConicBase *)item;
    case 1856:
        return (DMSRegion *)item;
    case 2817:
        return (DMSText *)item;
    case 2818:
        return (DMSImage *)item;
    case 3152:
        return (DMSFunction *)item;
    case 3221:
        return (DMSThreePointsBow *)item;
    }
    return (DMSBaseAttribute *)item;
}

DMSBaseAttribute *DMSHandle::convertObjToBaseType(QCanvasItem *item)
{
    switch (item->rtti() & 0xff00) {
    case 0x300:
        return (DMSPoint *)item;
    case 0x400:
        switch (item->rtti() & 0xfff0) {
        case 0x410:
            return (DMSCircle *)item;
        case 0x420:
            return (DMSArc *)item;
        case 0x430:
            return (DMSFan *)item;
        case 0x440:
            return (DMSConstRadiusCircle *)item;
        }
        break;
    case 0x500:
        return (DMSLine *)item;
    case 0x600:
        return (DMSConicBase *)item;
    case 0x700:
        switch (item->rtti() & 0xfff0) {
        case 0x710:
            return (DMSPolygon *)item;
        case 0x730:
            return (DMSPolygon *)item;
        case 0x740:
            return (DMSRegion *)item;
        }
        break;
    case 0x800:
        return (DMSAngle *)item;
    case 0xa00:
        return (DMSVariables *)item;
    case 0xb00:
        switch (item->rtti()) {
        case 0xb01:
            return (DMSText *)item;
        case 0xb02:
            return (DMSImage *)item;
        }
        break;
    case 0xc00:
        if ((item->rtti() & 0xfff0) == 0xc50)
            return (DMSFunction *)item;
        break;
    }
    return 0;
}

int DMSHandle::GetMyIndex(QCanvasItem *item)
{
    switch (item->rtti() & 0xff00) {
    case 0x300:
        return 10;
    case 0x500:
        return 20;
    case 0x400:
        switch (item->rtti() & 0xfff0) {
        case 0x410:
            return 30;
        case 0x420:
            return 40;
        case 0x430:
            return 50;
        case 0x440:
            return 30;
        }
        // no break in the vendor's program either
    case 0x600:
        switch (item->rtti()) {
        case 1552:
            return 60;
        case 1569:
            return 62;
        case 1570:
            return 61;
        case 1585:
            return 65;
        case 1586:
            return 66;
        case 1601:
            return 63;
        case 1602:
            return 64;
        case 1616:
            return 67;
        default:
            return 0;
        }
        break;
    case 0x700:
        if ((item->rtti() & 0xfff0) == 0x740)
            return 70;
        return 0;
    }
    if (item->rtti() == 3152)
        return 68;
    if (item->rtti() == 3221)
        return 69;
    return 0;
}

int DMSHandle::getDrawType()
{
    return m_phandle->m_80;
}

void DMSHandle::addFunctionTable()
{
    DMSFunTableDlg *dialog = new DMSFunTableDlg(0, m_pMainWin);
    dialog->exec(0);
    if (dialog)
        delete dialog;
    if (m_52)
        m_52->update();
}

void DMSHandle::LoadStatFile(QString name)
{
    if (!m_500)
        m_500 = new DMSStatTable();
    m_500->ReadDataFromFile(name);
    m_500->showTable(false);
}

void DMSHandle::displayMoveDlg()
{
    m_80 = 2566;
    m_40 = 0;
    if (m_408)
        m_408->move(0, 0);
    else
        m_408 = new DMSCartoonDlg();
    m_408->show();
}

void DMSHandle::save(QDataStream &s)
{
    s << 8;             // version, see load()
    saveNameIndex(s);
    s << m_468;
    s << m_dmeasureTextx;
    s << m_dmeasureTexty;
    s << (int)m_508;
    s << (int)m_509;
    s << (int)m_510;
    s << DmsSysX;
    s << DmsSysY;
    s << DmsZoom;
    s << DmsWidth;
    s << DmsHeigth;
    s << DmsZoomX;
    s << DmsZoomY;
    m_504->save(s);
    s << 0x55aa55aa;
    s << Pointnumber;
    s << StatValueCount;
    s << m_80;
    s << gScreenFlag;
    s << PicLevelPresion;
}

void DMSHandle::saveCartoon(QDataStream &s)
{
    if (!m_408)
        m_408 = new DMSCartoonDlg();
    m_408->save(s);
}

int DMSHandle::loadCartoon(QDataStream &s)
{
    if (!m_408)
        m_408 = new DMSCartoonDlg();
    return m_408->load(s);
}

void DMSHandle::initCartoonStatus()
{
    if (m_408)
        m_408->initCartoonStatus();
}

void DMSHandle::repaintAxesAndGridNoUpdate()
{
    if (m_504)
        m_504->DrawAxesAndGrid((long)DmsSysX, (long)DmsSysY, (unsigned long)DmsWidth, (unsigned long)DmsHeigth, m_509, m_508,
                               m_510);
}

void DMSHandle::repaintAxesAndGrid()
{
    if (m_504)
        m_504->DrawAxesAndGrid((long)DmsSysX, (long)DmsSysY, (unsigned long)DmsWidth, (unsigned long)DmsHeigth, m_509, m_508,
                               m_510);
}

void DMSHandle::DmsKeyPress(int key)
{
    if (m_80 == 2566 && m_408) {
        switch (key) {
        case '4':
        case '5':
            m_408->directClicked();
            break;
        case '2':
            m_408->pauseClicked();
            break;
        case '1':
            m_408->playClicked();
            break;
        case '3':
            m_408->stopClicked();
            break;
        }
    }
}

int DMSHandle::issame(double x, double y, DMSPoint *point)
{
    bool same;
    if (fabs(x - point->m_368) < 5 && fabs(y - point->m_376) < 5)
        same = true;
    else
        same = false;
    return same;
}

bool DMSHandle::CheckItemMoveable(QCanvasItem *item)
{
    DMSTranslate translate;
    bool movable;
    switch (item->rtti() & 0xff00) {
    case 0x300:
        return translate.checkMoveable((DMSPoint *)item);
    case 0x400:
        switch (item->rtti() & 0xfff0) {
        case 0x410:
        case 0x440:
            return translate.checkMoveable((DMSCircle *)item);
        case 0x420:
            return translate.checkMoveable((DMSArc *)item);
        case 0x430:
            return translate.checkMoveable((DMSFan *)item);
        }
        break;
    case 0x500:
        return translate.checkMoveable((DMSLine *)item);
    }
    switch (item->rtti()) {
    case 1552:
        movable = translate.checkMoveable((DMSFiveConic *)item);
        break;
    case 1569:
        movable = translate.checkMoveable((DMSEllipseFocusLenght *)item);
        break;
    case 1570:
        movable = translate.checkMoveable((DMSEllipseThreePoint *)item);
        break;
    case 1585:
        movable = translate.checkMoveable((DMSHyperbolaFocusOnPoint *)item);
        break;
    case 1586:
        movable = translate.checkMoveable((DMSHyperbolaFocusLenght *)item);
        break;
    case 1601:
        movable = translate.checkMoveable((DMSParabolaFocusOnLinePoint *)item);
        break;
    case 1602:
        movable = translate.checkMoveable((DMSParabolaFocusLine *)item);
        break;
    case 1616:
        movable = ((DMSFunctionConic *)item)->dms80();
        break;
    case 1856:
        movable = translate.checkMoveable((DMSRegion *)item);
        break;
    case 3152:
        movable = ((DMSFunction *)item)->dms80();
        break;
    case 3221: {
        DMSThreePointsBow *bow = (DMSThreePointsBow *)item;
        movable = bow->m_380->m_412 && bow->m_384->m_412 && bow->m_388->m_412;
        break;
    }
    default:
        movable = ((DMSBaseAttribute *)item)->dms80();
        break;
    }
    return movable;
}

void DMSHandle::setAxes(bool on)
{
    m_509 = on;
    m_488->setDmsHideAndEnable(on || !m_504->m_171);
    m_496->setDmsHideAndEnable(m_509);
    m_492->setDmsHideAndEnable(m_509);
}

int DMSHandle::load(QDataStream &s)
{
    int version;
    int value;
    int ok;
    s >> version;
    if (version > 0) {
        loadNameIndex(s);
        s >> m_468;
        s >> m_dmeasureTextx;
        s >> m_dmeasureTexty;
    }
    if (version > 1) {
        s >> value;
        m_508 = value == 1;
        s >> value;
        m_509 = value == 1;
        m_488->setDmsHideAndEnable(m_509);
        m_496->setDmsHideAndEnable(m_509);
        m_492->setDmsHideAndEnable(m_509);
        s >> value;
        m_510 = value == 1;
    }
    if (version > 2) {
        double number = 0;
        s >> number;
        m_552 = dmsInt(number);
        DmsSysX = number;
        s >> number;
        m_556 = dmsInt(number);
        DmsSysY = number;
        s >> number;
        m_560 = number;
        DmsZoom = number;
        s >> number;
        m_544 = dmsInt(number);
        s >> number;
        m_548 = dmsInt(number);
        s >> number;
        DmsZoomX = number;
        s >> number;
        DmsZoomY = number;
        m_504->load(s);
    }
    ok = 1;
    if (version > 3) {
        s >> value;
        if (value != 0x55aa55aa)
            ok = 0;
    }
    if (version > 4)
        s >> Pointnumber;
    if (version > 5)
        s >> StatValueCount;
    if (version > 6)
        s >> m_80;
    if (version > 7) {
        value = -1;
        s >> value;
        if (m_pDMathView->m_216 && gScreenFlag == 1 && value == 0) {
            gScreenWidth = 320;
            gScreenHeight = 240;
        }
        s >> PicLevelPresion;
    }
    int moveObjects = version < 8 && m_pDMathView->m_216 && gScreenFlag == 1;
    if (moveObjects) {
        gScreenWidth = 320;
        gScreenHeight = 240;
        PicLevelPresion = 0;
    }
    repaintAxesAndGrid();
    m_488->setModified(true);
    m_492->m_368->setXY(XtoScreenX(-1), YtoScreenY(0), true);
    m_492->m_372->setXY(XtoScreenX(1), YtoScreenY(0), true);
    m_496->m_368->setXY(XtoScreenX(0), YtoScreenY(-1), true);
    m_496->m_372->setXY(XtoScreenX(0), YtoScreenY(1), true);
    return ok;
}

void DMSHandle::RecoverState()
{
    if (m_372.count())
        m_372.clear();
    m_511 = true;
    m_436 = 0;
    m_432 = 0;
}

void DMSHandle::clearSelList()
{
    m_512.clear();
    m_40 = 0;
}

void DMSHandle::DeleteAxesObjects()
{
#ifndef __mips__
    if (m_488 && !DMSBaseAttribute::exists(m_488))      // the origin, deleted by a DMSVectorOP of the kind 530
        m_488 = 0;
#endif
    if (m_488) {
        delete m_488;
        m_488 = 0;
    }
    if (m_492) {
        DMSPoint *start = m_492->m_368;
        DMSPoint *end = m_492->m_372;
        delete m_492;
        m_492 = 0;
        if (start)
            delete start;
        if (end)
            delete end;
    }
    if (m_496) {
        DMSPoint *start = m_496->m_368;
        DMSPoint *end = m_496->m_372;
        delete m_496;
        m_496 = 0;
        if (start)
            delete start;
        if (end)
            delete end;
    }
    m_568.clear();
    qDebug("axes deleted.");
}

void DMSHandle::addInequalArea()
{
    DMSInequalDialog *dialog = new DMSInequalDialog();
    dialog->showMaximized();
    if (dialog->exec(0) == 1) {
        int count = dialog->inequalities().count();
        if (count) {
            DMSInequalArea *area = new DMSInequalArea(m_52);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(area);
            area->m_388 = dialog->inequalities();
            area->drawregion();
            if (m_52)
                m_52->update();
        }
    }
    delete dialog;
}

void DMSHandle::RemoveAxeObjectFromList(QCanvasItemList &items)
{
    items.remove(m_488);
    items.remove(m_492);
    items.remove(m_496);
}

void DMSHandle::SetTwolineItem(DMSTwoLine *line)
{
    if (m_512.count() == 2) {
        if ((m_512.at(0)->getRTTI() & 0xff00) == 0x300)
            line->setRelPoint((DMSPoint *)m_512.at(0));
        else
            line->setRelLine((DMSLine *)m_512.at(0));
        if ((m_512.at(1)->getRTTI() & 0xff00) == 0x500)
            line->setRelLine((DMSLine *)m_512.at(1));
        else
            line->setRelPoint((DMSPoint *)m_512.at(1));
    }
}

// The next link, from index i, that is made from the point (not the one that makes it).
DMSBaseAttribute *DMSHandle::SearchLink(DMSPoint *point, int i)
{
    QList<DMSBaseAttribute> list = point->m_452;
    for (; i < (int)list.count(); i++) {
        if (list.at(i)->getRTTI() == 0xc20) {
            if (((DMSLink *)list.at(i))->m_400 != point)
                return list.at(i);
        }
    }
    return 0;
}

void DMSHandle::getAllDelObj(DMSBaseAttribute *object, QList<DMSBaseAttribute> &objects)
{
    if (!object)
        return;
    if ((object->getRTTI() & 0xff00) == 0x300) {
        QList<DMSBaseAttribute> list = ((DMSPoint *)object)->m_452;
        for (DMSBaseAttribute *next = list.first(); next; next = list.next()) {
            objects.append(next);
            getAllDelObj(next, objects);
        }
    }
    QList<DMSBaseAttribute> list = object->m_180;
    for (DMSBaseAttribute *next = list.first(); next; next = list.next()) {
        objects.append(next);
        getAllDelObj(next, objects);
    }
}

// Removes the objects that move anyway because one of their points is selected, too.
void DMSHandle::Filtrate()
{
    QList<int> doubles;
    for (int i = 0; i < (int)m_372.count(); i++) {
        if ((m_372.at(i)->rtti() & 0xff00) == 0x300) {
            QList<DMSBaseAttribute> list = ((DMSPoint *)m_372.at(i))->m_452;
            for (int j = 0; j < (int)list.count(); j++) {
                for (int k = 0; k < (int)m_372.count(); k++) {
                    if (list.at(j) == ItemToBase(m_372.at(k), 0))
                        doubles.append(new int(i));
                }
            }
        }
    }
    for (int i = 0; i < (int)doubles.count(); i++) {
        int index = *doubles.at(i);
        m_372.insert(index, 0);
        m_372.remove(index + 1);
    }
    for (int i = 0; i < (int)m_372.count(); i++) {
        if (!m_372.at(i)) {
            m_372.remove(i);
            i--;
        }
    }
    doubles.setAutoDelete(true);
    doubles.clear();
}

QCanvasItem *DMSHandle::onsegment(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if (((*it)->rtti() & 0xfff0) == 0x530 || ((*it)->rtti() & 0xfff0) == 0x540) {
            ((DMSLine *)*it)->AnimateFocus(animatetime, intervaltime);
            return *it;
        }
    }
    return 0;
}

QCanvasItem *DMSHandle::onregion(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if ((*it)->rtti() == 0x740) {
            ((DMSRegion *)*it)->AnimateFocus(animatetime, intervaltime);
            return *it;
        }
    }
    return 0;
}

int DMSHandle::onlineandpoint(QPoint pt, QList<QCanvasItem> &items)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    int found = 0;
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if (((*it)->rtti() & 0xff00) == 0x300) {
            found++;
            items.append(*it);
        } else if (((*it)->rtti() & 0xff00) == 0x500) {
#ifndef __mips__
            if (!((DMSLine *)*it)->m_368 || !((DMSLine *)*it)->m_372)       // see online()
                continue;
#endif
            if (((*it)->rtti() & 0xfff0) != 0x570) {
                items.append(*it);
                found++;
            }
        }
    }
    return found;
}

QCanvasItem *DMSHandle::onFunction(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if ((*it)->rtti() == 0xc50) {
            m_152 = (DMSFunction *)*it;
            if (m_152->isOnFuction(pt)) {
                m_152->AnimateFocus(animatetime, intervaltime);
                return *it;
            }
        }
    }
    return 0;
}

QCanvasItem *DMSHandle::online(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if (((*it)->rtti() & 0xff00) == 0x500 && (*it)->rtti() != 0x573) {
#ifndef __mips__
            // the vendor also finds the DMSVectorOP of the kinds 534 and 545, a line without ends at the top left, and crashes
            if (!((DMSLine *)*it)->m_368 || !((DMSLine *)*it)->m_372)
                continue;
#endif
            ((DMSLine *)*it)->AnimateFocus(animatetime, intervaltime);
            return *it;
        }
    }
    return 0;
}

void DMSHandle::AddLineLabel1L(QPoint pt)
{
    DMSLine *line = (DMSLine *)online(pt);
    if (line && !line->m_476) {
        DMSLineLabel1L *label = new DMSLineLabel1L(m_52);
        label->setRelLine(line);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(label);
        if (m_52)
            m_52->update();
    }
}

void DMSHandle::AddLineLabel(QPoint pt)
{
    DMSLine *line = (DMSLine *)online(pt);
    if (line && !line->m_476) {
        DMSLineLabel *label = new DMSLineLabel(m_52);
        label->setRelLine(line);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(label);
        if (m_52)
            m_52->update();
    }
}

// The free point or curve under the pen that a point can be linked to.
DMSBaseAttribute *DMSHandle::onLinkPoint(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if ((*it)->rtti() == 0x301) {
            DMSPoint *point = (DMSPoint *)*it;
            if (!point->m_416 && point->m_412 == 1)
                return point;
        } else {
            int kind = (*it)->rtti() & 0xff00;
            if (kind == 0x500)
                return (DMSLine *)*it;
            else if (kind == 0x400 || kind == 0x600)
                return (DMSCircle *)*it;
            else if (kind == 0xc00 && (*it)->rtti() == 0xc50)
                return (DMSFunction *)*it;
        }
    }
    return 0;
}

QCanvasItem *DMSHandle::onParabola(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if (((*it)->rtti() & 0xfff0) == 0x640) {
            m_256 = (DMSParabola *)*it;
            if (m_256->isOnParabola(pt)) {
                m_256->AnimateFocus(animatetime, intervaltime);
                return *it;
            }
        }
    }
    return 0;
}

QCanvasItem *DMSHandle::onfan(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if (((*it)->rtti() & 0xfff0) == 0x430) {
            m_220 = (DMSCircle *)*it;
            double dx = m_220->getCenter()->x() - pt.x();
            double dy = m_220->getCenter()->y() - pt.y();
            double distance = sqrtf(dx * dx + dy * dy);
            if (fabs(distance - m_220->m_384) < 3) {
                ((DMSCircle *)*it)->AnimateFocus(animatetime, intervaltime);
                return *it;
            }
        }
    }
    return 0;
}

QCanvasItem *DMSHandle::onthermometer(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if ((*it)->rtti() == 0x500) {
            return *it;
        }
    }
    return 0;
}

QCanvasItem *DMSHandle::onvector(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if (((*it)->rtti() & 0xfff0) == 0x520) {
            ((DMSLine *)*it)->AnimateFocus(animatetime, intervaltime);
            return *it;
        }
    }
    return 0;
}

QCanvasItem *DMSHandle::onFiveConic(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if (((*it)->rtti() & 0xfff0) == 0x610) {
            m_192 = (DMSFiveConic *)*it;
            if (m_192->isOnFiveConic(pt)) {
                m_192->AnimateFocus(animatetime, intervaltime);
                return *it;
            }
        }
    }
    return 0;
}

QCanvasItem *DMSHandle::ontriangle(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if (((*it)->rtti() & 0xfff0) == 0x720) {
            return *it;
        }
    }
    return 0;
}

int DMSHandle::doSelectionByRect()
{
    if (!m_48->visible())
        return 0;
    RecoverState();
    QCanvasItemList list = m_52->collisions(m_48->rect());
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        int kind = (*it)->rtti();
        if (kind == 0x573 || kind == 0x650 || *it == m_488 || *it == m_492 || *it == m_496)
            kind = 0;
        if ((kind >= 0x300 && kind < 0x700) || (*it)->rtti() == 0x740 || (*it)->rtti() == 0xc95) {
            if ((*it)->visible()) {
                if (m_80 == 2050 && (kind == 0x420 || kind == 0x430))
                    continue;
                m_372.append(*it);
            }
        }
        if (m_80 == 2607 && (kind == 0xb01 || kind == 0xb02))
            m_372.append(*it);
    }
    return m_372.count();
}

void DMSHandle::onExpressionText(QPoint pt, DMSExpressionText *&text, DMSFormulaImage *&image)
{
    text = 0;
    image = 0;
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if ((*it)->rtti() == 0xb03) {
            text = (DMSExpressionText *)*it;
            break;
        }
        if ((*it)->rtti() == 0xb04) {
            image = (DMSFormulaImage *)*it;
            break;
        }
    }
}

void DMSHandle::zoom()
{
    QCanvasItemList list = m_52->allItems();
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if (((*it)->rtti() & 0xff00) == 0x300)
            ((DMSPoint *)*it)->RectifyXY();
    }
}

QCanvasItem *DMSHandle::oncircle(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if (((*it)->rtti() & 0xfff0) == 0x410 || ((*it)->rtti() & 0xfff0) == 0x440) {
            m_220 = (DMSCircle *)*it;
            double dx = m_220->getCenter()->x() - pt.x();
            double dy = m_220->getCenter()->y() - pt.y();
            double distance = sqrtf(dx * dx + dy * dy);
            if (fabs(distance - m_220->m_384) < 10) {
                m_220->AnimateFocus(animatetime, intervaltime);
                return *it;
            }
        }
    }
    return 0;
}

void DMSHandle::addtangenttwocircleline(QPoint pt)
{
    if (m_40 == 0) {
        clearSelList();
        DMSCircle *circle = (DMSCircle *)oncircle(pt);
        if (circle) {
            m_512.append(circle);
            m_40++;
        }
    } else if (m_40 == 1) {
        DMSCircle *circle = (DMSCircle *)oncircle(pt);
        if (circle && circle != m_512.at(0)) {
            m_512.append(circle);
            m_40 = 0;
        }
    }
    if (m_512.count() == 2) {
        DMSTangentTwoCricleLine *line = new DMSTangentTwoCricleLine(m_52);
        line->setisInline(m_80);
        line->setFirstRelCircle((DMSCircle *)m_512.at(0));
        line->setSecondRelCircle((DMSCircle *)m_512.at(1));
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(line);
        line->setDmsNameString();
        line->setVisible(true);
        clearSelList();
    }
}

// Puts the first two conics that go through the point into m_432 and m_436.
void DMSHandle::GetConics(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if (((*it)->rtti() & 0xff00) == 0x600
            && ((*it)->rtti() != 0x650 || m_80 == 2579 || m_80 == 262 || m_80 == 2053 || m_80 == 2050 || m_80 == 2049)) {
            tag_CDMSPOINT point;
            point.x = ScreenXtoX(pt.x());
            point.y = ScreenYtoY(pt.y());
            tag_CDMSCONIC conic = DMSIntersectPoint::GetConic(ItemToBase(*it, 0));
            if (PointOnConic(point, conic)) {
                if (!m_432) {
                    m_432 = *it;
                    ItemToBase(m_432, 0)->AnimateFocus(animatetime, intervaltime);
                } else if (!m_436) {
                    m_436 = *it;
                    ItemToBase(m_436, 0)->AnimateFocus(animatetime, intervaltime);
                    break;
                }
            }
        }
    }
}

QCanvasItem *DMSHandle::onpoint(QPoint pt)
{
    QCanvasItem *item = 0;
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if (((*it)->rtti() & 0xff00) == 0x300) {
            if ((*it)->rtti() == 0x305 || (*it)->rtti() == 0x302) {
                ((DMSPoint *)*it)->AnimateFocus(animatetime, intervaltime);
                return *it;
            }
            ((DMSPoint *)*it)->AnimateFocus(animatetime, intervaltime);
            if (!item)
                item = *it;
        }
    }
    return item;
}

QCanvasItem *DMSHandle::onFunctionConic(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if (((*it)->rtti() & 0xfff0) == 0x650) {
            DMSFunctionConic *conic = (DMSFunctionConic *)*it;
            if (conic->isOnFunctionConic(pt)) {
                conic->AnimateFocus(animatetime, intervaltime);
                return *it;
            }
        }
    }
    return 0;
}

QCanvasItem *DMSHandle::onpolygon(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if (((*it)->rtti() & 0xff00) == 0x700) {
            ((DMSPolygon *)*it)->AnimateFocus(animatetime, intervaltime);
            return *it;
        }
    }
    return 0;
}

QCanvasItem *DMSHandle::onImage(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if ((*it)->rtti() == 0xb02) {
            return *it;
        }
    }
    return 0;
}

void DMSHandle::ZoomRadio(int width, int height)
{
    double x = (double)m_544 / (double)width;
    double y = (double)m_548 / (double)height;
    DmsSysX = m_552 / x;
    DmsSysY = m_556 / y;
    double ratio = x > y ? x : y;
    m_504->ZoomAxesAccRatio(m_560 / ratio);
#ifdef NOAH_HOST_RESIZE
    if (ratio != 1) {           // also in windows larger than the device's
#else
    if (ratio > 1) {
#endif
        QCanvasItemList list = m_52->allItems();
        for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
            if ((*it)->rtti() == 0xb01) {
                DMSText *text = (DMSText *)*it;
                text->setXY(text->x() / ratio, text->y() / ratio);
            } else if ((*it)->rtti() == 0xb02) {
                DMSImage *image = (DMSImage *)*it;
                image->setXY(image->x() / ratio, image->y() / ratio);
            }
        }
    }
    zoom();
}

QCanvasItem *DMSHandle::onEllipse(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if (((*it)->rtti() & 0xfff0) == 0x620) {
            m_252 = (DMSEllipse *)*it;
            if (m_252->isOnEllipse(pt)) {
                m_252->AnimateFocus(animatetime, intervaltime);
                return *it;
            }
        }
    }
    return 0;
}

QCanvasItem *DMSHandle::onarc(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if (((*it)->rtti() & 0xfff0) == 0x420) {
            m_224 = (DMSArc *)*it;
            double dx = m_224->getCenter()->x() - pt.x();
            double dy = m_224->getCenter()->y() - pt.y();
            double distance = sqrtf(dx * dx + dy * dy);
            if (fabs(distance - m_224->m_400) < 3) {
                m_224->AnimateFocus(animatetime, intervaltime);
                return *it;
            }
        }
    }
    return 0;
}

QCanvasItem *DMSHandle::onHyperbola(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if (((*it)->rtti() & 0xfff0) == 0x630) {
            m_260 = (DMSHyperbola *)*it;
            if (m_260->isOnHyperbola(pt)) {
                m_260->AnimateFocus(animatetime, intervaltime);
                return *it;
            }
        }
    }
    return 0;
}

QCanvasItem *DMSHandle::onBow(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if ((*it)->rtti() == 0xc95) {
            ((DMSThreePointsBow *)*it)->AnimateFocus(animatetime, intervaltime);
            qDebug("okok");
            return *it;
        }
    }
    return 0;
}

int DMSHandle::doSelectionByPick(QPoint pt, bool on)
{
    QCanvasItem *item = 0;
    if (m_80 != 2579)
        item = onpoint(pt);
    if (!item)
        item = online(pt);
    if (!item)
        item = oncircle(pt);
    if (!item && m_80 != 2050)
        item = onarc(pt);
    if (!item && m_80 != 2050)
        item = onfan(pt);
    if (!item)
        item = onBow(pt);
    if (!item && (m_80 == 2053 || m_80 == 2050 || m_80 == 2049))
        item = onFunction(pt);
    if (!item && m_80 == 2579)
        item = onFunction(pt);
    m_432 = 0;
    m_436 = 0;
    GetConics(pt);
    if (!item)
        item = m_432;
    m_432 = 0;
    m_436 = 0;
    if (!item)
        item = onregion(pt);
    if (!item)
        return 0;
    m_372.append(item);
    m_511 = false;
    return 1;
}

QCanvasItem *DMSHandle::onFunctionReal(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if ((*it)->rtti() == 0xc80) {
            m_152 = (DMSFunction *)*it;
            if (m_152->isOnFuction(pt)) {
                m_152->AnimateFocus(animatetime, intervaltime);
                return *it;
            }
        }
    }
    return 0;
}

QCanvasItem *DMSHandle::onText(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if ((*it)->rtti() == 0xb01) {
            return *it;
        }
    }
    return 0;
}

void DMSHandle::ShowRelatePoint(QPoint pt)
{
    if (m_40 == 0) {
        m_92 = new DMSRelatePoint(m_52);
        if (onText(pt)) {
            m_92->setText((DMSText *)onText(pt));
            m_40 = 1;
        } else if (onImage(pt)) {
            m_92->setImage((DMSImage *)onImage(pt));
            m_40 = 1;
        } else if (onpoint(pt)) {
            m_92->setDMSPoint((DMSPoint *)onpoint(pt));
            m_40 = 1;
        }
    } else if (m_40 == 1) {
        if (m_92->isText() || m_92->isImage()) {
            if (onpoint(pt)) {
                m_92->setDMSPoint((DMSPoint *)onpoint(pt));
                m_92->showRelPoint();
                m_40 = 0;
                if (m_pDMSObjectList)
                    m_pDMSObjectList->addToList(m_92);
            }
        } else if (onText(pt)) {
            m_92->setText((DMSText *)onText(pt));
            m_92->showRelPoint();
            m_40 = 0;
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_92);
        } else if (onImage(pt)) {
            m_92->setImage((DMSImage *)onImage(pt));
            m_92->showRelPoint();
            m_40 = 0;
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_92);
        }
    }
}

DMSHandle::~DMSHandle()
{
    initCartoonStatus();
    if (m_408) {
        delete m_408;
        m_408 = 0;
    }
    if (m_504) {
        delete m_504;
        m_504 = 0;
    }
    if (m_pDMSObjectList) {
        m_pDMSObjectList->deleteItems();
        delete m_pDMSObjectList;
        m_pDMSObjectList = 0;
    }
    if (m_pTracePixmap) {
        delete m_pTracePixmap;
        m_pTracePixmap = 0;
    }
    if (m_48) {
        delete m_48;
        m_48 = 0;
    }
    if (DMSTangramDlg::currentObj)
        DMSTangramDlg::currentObj->SelfKilled();
    DMSBaseAttribute::clearItemList();
    variablelist.clear();
    DMSPoint::FreePointVector();
    m_276.clear();
    m_308.clear();
    m_340.clear();
    DeleteAxesObjects();
    if (m_500)
        delete m_500;
}

int DMSHandle::getStateIsShow()
{
    Config config("dms_config");
    config.setGroup("Args");
    m_872 = config.readEntry("StateShow", "0").toInt();
    return m_872;
}

int DMSHandle::getFunLevelFromFile()
{
    m_600 = 1;
    Config config("dms_config");
    config.setGroup("Args");
    m_600 = config.readEntry("FunLevel", "1").toInt();
    return (char)m_600;
}

// The object under the pen; when there are several the user chooses one from a menu.
DMSBaseAttribute *DMSHandle::getSelectedObject(QPoint pt)
{
    QList<DMSBaseAttribute> objects;
    std::list<QString> names;
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        int kind = (*it)->rtti();
        qDebug("rtti=%d", kind);
        DMSBaseAttribute *object;
        switch (kind & 0xff00) {
        case 0x300: {
            object = (DMSPoint *)*it;
            objects.append(object);
            QString name = QObject::tr("点") + QTextCodec::codecForName("GBK")->toUnicode(object->dmsName().latin1());
            names.push_back(name);
            break;
        }
        case 0x400: {
            object = ItemToBase(*it, 0);
            objects.append(object);
            QString name = QTextCodec::codecForName("GBK")->toUnicode("") + QTextCodec::codecForName("GBK")->toUnicode(object->dmsName().latin1());
            names.push_back(name);
            break;
        }
        case 0x500: {
            object = (DMSLine *)*it;
            objects.append(object);
            QString name = QObject::tr("线") + QTextCodec::codecForName("GBK")->toUnicode(object->dmsName().latin1());
            names.push_back(name);
            break;
        }
        case 0x600: {
            object = (DMSConicBase *)*it;
            objects.append(object);
            QString name = QObject::tr("曲线") + QTextCodec::codecForName("GBK")->toUnicode(object->dmsName().latin1());
            names.push_back(name);
            break;
        }
        case 0x700: {
            object = (DMSPolygon *)*it;
            objects.append(object);
            QString name = QObject::tr("多边形") + QTextCodec::codecForName("GBK")->toUnicode(object->dmsName().latin1());
            names.push_back(name);
            break;
        }
        case 0x800: {
            object = (DMSAngle *)*it;
            objects.append(object);
            QString name = QObject::tr("角") + QTextCodec::codecForName("GBK")->toUnicode(object->dmsName().latin1());
            names.push_back(name);
            break;
        }
        case 0xa00: {
            object = (DMSVariables *)*it;
            objects.append(object);
            QString name = QObject::tr("变量") + QTextCodec::codecForName("GBK")->toUnicode(object->dmsName().latin1());
            names.push_back(name);
            break;
        }
        case 0xc00:
            if (kind == 0xc50) {
                object = (DMSFunction *)*it;
                objects.append(object);
                QString name = QObject::tr("函数 y=") + QTextCodec::codecForName("GBK")->toUnicode(object->dmsName().latin1());
                names.push_back(name);
            } else if (kind == 0xc95) {
                object = ItemToBase(*it, 0);
                objects.append(object);
                QString name = QObject::tr("弓形") + QTextCodec::codecForName("GBK")->toUnicode(object->dmsName().latin1());
                names.push_back(name);
            }
            break;
        }
    }
    if (objects.count() > 1) {
        QPopupMenu *menu = new QPopupMenu();
        qt_check_pointer(menu == 0, "dmshandle.cpp", 13034);      // CHECK_PTR() with the vendor's line
        int index = 0;
        for (std::list<QString>::iterator i = names.begin(); i != names.end(); ++i) {
            QString name = *i;
            menu->insertItem(name, index, index);
            index++;
        }
        int chosen = menu->exec(pt);
        if (chosen >= 0 && chosen < (int)objects.count())
            return objects.at(chosen);
        return 0;
    }
    if (objects.count() == 1)
        return objects.at(0);
    return 0;
}

void DMSHandle::addPointLink(QPoint pt)
{
    if (m_40 == 0) {
        clearSelList();
        DMSBaseAttribute *object = getSelectedObject(pt);
        if (object) {
            m_512.append(object);
            m_40 = 1;
        }
    } else if (m_40 == 1) {
        DMSBaseAttribute *object = getSelectedObject(pt);
        if (object) {
            m_512.append(object);
            m_40 = 0;
        } else {
            m_40 = 0;
        }
    }
    if (m_512.count() == 2) {
        if (testPointLink(m_512.at(0), m_512.at(1))) {
            DMSPointLink *link = new DMSPointLink(m_52);
            link->setRelatePoint(m_512.at(0), m_512.at(1));
            link->setDmsHideName(false);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(link);
            clearSelList();
            if (m_52)
                m_52->update();
            if (!m_408)
                m_408 = new DMSCartoonDlg();
            if (m_408->isHidden())
                m_408->move(0, 0);
            m_408->show();
            m_408->addMovingObject(link);
            link->m_133 = true;
        } else {
            QMessageBox::warning(0, QObject::tr("警告"), QObject::tr("必须是自由点和一个对象!!!!"));
        }
    }
}

// Takes back everything that was drawn after the object under the pen, and the object.
void DMSHandle::delSelectedObject(QPoint pt)
{
    SelectedRect = QRect(pt.x() - 3, pt.y() - 3, 6, 6);
    QCanvasItemList items = m_52->collisions(SelectedRect);
    DMSBaseAttribute *object = getSelectedObject(pt);
    if (!object)
        return;
    int id = object->m_76;
    QList<DMSBaseAttribute> list = DMSBaseAttribute::m_ItemIdList;
    if (list.count()) {
        for (DMSBaseAttribute *next = list.last(); next; next = list.prev()) {
            if (id == next->m_76 && m_pDMSObjectList->find(id)) {
                int last = m_pDMSObjectList->getLastObjId();
                while (id != last) {
                    if (last < 0)
                        return;
                    m_pDMSObjectList->undo();
                    last = m_pDMSObjectList->getLastObjId();
                }
                m_pDMSObjectList->undo();
                return;
            }
        }
    }
}

void DMSHandle::addObjectPoint(QPoint pt)
{
    if (m_40 == 0) {
        clearSelList();
        DMSCircle *fan = (DMSCircle *)onfan(pt);
        DMSCircle *circle = (DMSCircle *)oncircle(pt);
        DMSPoint *point = (DMSPoint *)onpoint(pt);
        if (fan) {
            m_512.append(fan);
            m_40++;
            s_closed = true;
        } else if (circle) {
            m_512.append(circle);
            m_40++;
            s_closed = true;
        } else if (point) {
            m_512.append(point);
            m_40++;
        }
    } else {
        DMSPoint *point = (DMSPoint *)onpoint(pt);
        if (point) {
            if (m_40 > 2 && point == m_512.at(0)) {
                s_closed = true;
            } else {
                m_512.append(point);
                m_40++;
            }
        }
    }
    if (s_closed) {
        s_closed = false;
        DMSObjectPoint *object = new DMSObjectPoint(m_52);
        for (int i = 0; i < m_40; i++)
            object->addPoint(m_512.at(i));
        object->drawPoint();
        object->setDmsHide(true);
        object->setDmsNameStr(allotName(NamePoint));
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(object);
        clearSelList();
    }
}

void DMSHandle::addMoveButton(QPoint pt)
{
    DMSPoint *point = (DMSPoint *)onpoint(pt);
    if (point) {
        if (m_40 == 0)
            clearSelList();
        m_512.append(point);
        m_40++;
        if (m_512.count() == 2) {
            DMSCtrlButton *button = new DMSCtrlButton(m_52);
            allotmeasureTextPos();
            if (m_dmeasureTexty + 10 >= gDrawHeight - 5)
                allotmeasureTextPos();
            button->m_364->move(m_dmeasureTextx + 3, m_dmeasureTexty);
            m_dmeasureTexty += 10;
            button->m_364->show();
            button->setCtrlType(3);
            button->addRelateItem(m_512.at(0));
            button->addRelateItem(m_512.at(1));
            button->setDmsNameStr(allotName((NameType)1));
            button->setDmsHideName(false);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(button);
            clearSelList();
        }
    }
}

void DMSHandle::addCartoonButton()
{
    DMSMoveBtnDlg *dialog = new DMSMoveBtnDlg(0, 0, true);
    dialog->show();
    if (dialog->exec(0) == 1) {
        DMSCtrlButton *button = new DMSCtrlButton(m_52);
        allotmeasureTextPos();
        if (m_dmeasureTexty + 10 >= gDrawHeight - 5)
            allotmeasureTextPos();
        button->m_364->move(m_dmeasureTextx + 3, m_dmeasureTexty);
        m_dmeasureTexty += 10;
        button->m_364->show();
        button->setCtrlType(2);
        button->setDmsNameStr(allotName((NameType)1));
        button->setDmsHideName(false);
        QList<DMSBaseAttribute> objects = dialog->m_224;
        for (int i = 0; (uint)i < objects.count(); i++)
            button->addRelateItem(objects.at(i));
        button->setSpeed(dialog->getMoveSpeed());
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(button);
        if (iRecordFlag == 1) {
            DMSRecordItem *item = new DMSRecordItem(6, "DMSMoveBtnDlg");
            item->m_8.push_back("MoveButton");
            item->m_8.push_back(QString::number((int)dialog->getMoveSpeed()));
            item->m_8.push_back(QString::number(objects.count()));
            for (int i = 0; (uint)i < objects.count(); i++)
                item->m_8.push_back(QString::number(objects.at(i)->m_76));
            m_pRecordObj->addCurrOperObj(item);
        }
    }
    delete dialog;
}

void DMSHandle::ShowStatTabel()
{
    if (!m_500) {
        m_500 = new DMSStatTable(true);
        m_500->setCaption(QObject::tr("数据表格"));
    }
    int column = 0;
    for (int i = 0; (uint)i < variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        int hasValue = variable && variable->m_416;
        if (hasValue) {
            column++;
            if (variable->m_417 > 0) {
                m_500->ShowOption(column, variable->m_417);
                break;
            }
        }
    }
    m_500->showTable(true);
}

// Tries which of the two points moves the other one: that is the one the trace is drawn for.
void DMSHandle::addTrace(QPoint pt)
{
    DMSPoint *point = (DMSPoint *)onpoint(pt);
    if (!point)
        return;
    if (m_40 == 0) {
        clearSelList();
        m_512.append(point);
        m_40++;
    } else {
        m_512.append(point);
        m_40++;
    }
    if (m_512.count() == 2) {
        DMSTrace *trace = 0;
        DMSONPoint *point1 = (DMSONPoint *)m_512.at(0);
        DMSONPoint *point2 = (DMSONPoint *)m_512.at(1);
        double x = point2->m_368;
        double y = point2->m_376;
        point1->drawMoveCartoon();
        if (m_pCanvas)
            m_pCanvas->update();
        int moved = dmsInt(x) != dmsInt(point2->m_368) || dmsInt(y) != dmsInt(point2->m_376);
        if (moved) {
            trace = new DMSTrace(m_52);
            trace->setRelatePoint(point1, point2);
            qDebug("--------point 2 ----- ");
            point1->m_160 = !point1->m_160;
            point1->drawMoveCartoon();
        } else {
            point1->m_160 = !point1->m_160;
            point1->drawMoveCartoon();
            x = point1->m_368;
            y = point1->m_376;
            point2->drawMoveCartoon();
            if (m_pCanvas)
                m_pCanvas->update();
            if (dmsInt(x) != dmsInt(point1->m_368) || dmsInt(y) != dmsInt(point1->m_376)) {
                trace = new DMSTrace(m_52);
                trace->setRelatePoint(point2, point1);
                qDebug("--------point 1 ----- ");
                point2->m_160 = !point2->m_160;
                point2->drawMoveCartoon();
            } else {
                point2->m_160 = !point2->m_160;
                point2->drawMoveCartoon();
            }
        }
        if (trace) {
            qDebug("-----------Exist trace!!!-------");
            trace->setDmsNameStr(allotName((NameType)4));
            trace->setDmsHide(true);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(trace);
            if (m_pCanvas)
                m_pCanvas->update();
        }
        m_40 = 0;
        clearSelList();
    }
}

int DMSHandle::readConfig()
{
    Config config("dms_config");
    config.setGroup("Args");
    m_510 = config.readEntry("PolarCoodinates", "0").toInt();
    m_508 = config.readEntry("Grid", "1").toInt();
    setAxes(config.readEntry("Axes", "1").toInt());
    DMSLine::AntiSawTooth = config.readEntry("AntiSawTooth", "0").toInt();
    Pointnumber = config.readEntry("Pointnumber", "2").toInt();
    isIntegerPoint = config.readEntry("isIntegerPoint", "0").toInt();
    PicLevelPresion = config.readEntry("PicLevelPresion", "0").toInt();
    m_504->setXUnit(config.readEntry("XUnit", "0").toInt());
    return 1;
}

QString DMSHandle::ReplaceVariables(QString exp, int)
{
    QString result = exp;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->m_376;
        if (result.find(name) >= 0) {
            char text[100];     // never set: the vendor puts what is on the stack in the place of the variable. Not called.
#ifndef __mips__
            text[0] = 0;
#endif
            if (fabs(variable->getvariablevalue()) < 0.00001)
                return "0";
            result = result.replace(QRegExp(name), text);
        }
    }
    return result;
}

void DMSHandle::addRightArcAngleMark(QPoint pt)
{
    DMSPoint *point = (DMSPoint *)onpoint(pt);
    if (!point)
        return;
    if (m_40 == 0) {
        clearSelList();
        m_512.append(point);
        m_40++;
    } else if (m_40 == 1) {
        m_512.append(point);
        m_40++;
    } else if (m_40 == 2) {
        m_512.append(point);
        m_428 = new DMSAngleMark(m_52);
        m_428->setPoint1((DMSPoint *)m_512.at(0));
        m_428->setPoint2((DMSPoint *)m_512.at(1));
        m_428->setPoint3((DMSPoint *)m_512.at(2));
        m_428->setAangle();
        m_428->show();
        m_40 = 0;
        m_428->setAngleArcType(2);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_428);
        m_428->setDmsNameStr(allotName(NameAngle));
        m_428->setDmsHideName(false);
        m_428->AnimateFocus(animatetime, intervaltime);
    }
}

void DMSHandle::addDoubleArcAngleMark(QPoint pt)
{
    DMSPoint *point = (DMSPoint *)onpoint(pt);
    if (!point)
        return;
    if (m_40 == 0) {
        clearSelList();
        m_512.append(point);
        m_40++;
    } else if (m_40 == 1) {
        m_512.append(point);
        m_40++;
    } else if (m_40 == 2) {
        m_512.append(point);
        m_428 = new DMSAngleMark(m_52);
        m_428->setPoint1((DMSPoint *)m_512.at(0));
        m_428->setPoint2((DMSPoint *)m_512.at(1));
        m_428->setPoint3((DMSPoint *)m_512.at(2));
        m_428->setAangle();
        m_428->show();
        m_40 = 0;
        m_428->setAngleArcType(4);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_428);
        m_428->setDmsNameStr(allotName(NameAngle));
        m_428->setDmsHideName(false);
        m_428->AnimateFocus(animatetime, intervaltime);
    }
}

void DMSHandle::addAngleMark(QPoint pt)
{
    DMSPoint *point = (DMSPoint *)onpoint(pt);
    if (!point)
        return;
    if (m_40 == 0) {
        clearSelList();
        m_512.append(point);
        m_40++;
    } else if (m_40 == 1) {
        m_512.append(point);
        m_40++;
    } else if (m_40 == 2) {
        m_512.append(point);
        m_428 = new DMSAngleMark(m_52);
        m_428->setPoint1((DMSPoint *)m_512.at(0));
        m_428->setPoint2((DMSPoint *)m_512.at(1));
        m_428->setPoint3((DMSPoint *)m_512.at(2));
        m_428->setAangle();
        m_428->show();
        m_40 = 0;
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_428);
        m_428->setDmsNameStr(allotName(NameAngle));
        m_428->setDmsHideName(false);
        m_428->AnimateFocus(animatetime, intervaltime);
    }
}

QString DMSHandle::openImageDialog()
{
    QString name;
    if (s_fileBrowser)
        return name;
    s_fileBrowser = new NMFileBrowser(0, 0, false, 0);
    QString dir = QObject::tr(DMSPATH);
#ifdef NOAH_HOST_PORT
    QString filter = "*.png;*.xpm;*.bmp;*.jpg";     // the dialog reads them too
#else
    QString filter = "*.png;*.xpm;*.bmp";
#endif
    s_fileBrowser->setDir(dir);
    s_fileBrowser->setNameFilter(filter);
    s_fileBrowser->setMultiSelection(false);
    s_fileBrowser->exec(1);
    if (s_fileBrowser->result() == 1) {
        if (!s_fileBrowser->isMultiSelection() && s_fileBrowser->selectedItem()) {
            name = s_fileBrowser->selectedItem()->getFilePath();
            s_fileBrowser->close();
        }
    }
    if (s_fileBrowser)
        delete s_fileBrowser;
    s_fileBrowser = 0;
    return name;
}

void DMSHandle::ResetConfig(const char *config)
{
    m_510 = QString(QChar(config[0])).toInt();
    m_508 = QString(QChar(config[1])).toInt();
    setAxes(QString(QChar(config[2])).toInt());
    DMSLine::AntiSawTooth = QString(QChar(config[3])).toInt();
    Pointnumber = QString(QChar(config[4])).toInt();
    isIntegerPoint = QString(QChar(config[5])).toInt();
    PicLevelPresion = QString(QChar(config[6])).toInt();
    m_488->setDmsHideAndEnable(m_509 || !m_504->m_171);
    m_496->setDmsHideAndEnable(m_509);
    m_492->setDmsHideAndEnable(m_509);
    ComputeAll = 1;
    if (m_52)
        m_52->update();
}

void DMSHandle::DrawAxesObjects()
{
    m_488 = new DMSParameterPoint(m_52);
    m_488->m_532 = false;
    m_488->m_533 = false;
    m_488->setParameterX(0);
    m_488->setParameterY(0);
    m_488->setExpShow(true);
    m_488->setXY(XtoScreenX(0), YtoScreenY(0), true);
    m_488->setDmsNameStr("原点O");
    m_488->setDmsHideName(false);
    m_488->m_416 = true;
    m_488->m_412 = 0;
    m_488->show();
    DMSPoint *x1 = new DMSPoint(m_52);
    x1->m_416 = true;
    x1->m_412 = 0;
    x1->setXY(XtoScreenX(-1), YtoScreenY(0), true);
    DMSPoint *x2 = new DMSPoint(m_52);
    x2->m_416 = true;
    x2->m_412 = 0;
    x2->setXY(XtoScreenX(1), YtoScreenY(0), true);
    DMSPoint *y1 = new DMSPoint(m_52);
    y1->setXY(XtoScreenX(0), YtoScreenY(-1), true);
    y1->m_416 = true;
    y1->m_412 = 0;
    DMSPoint *y2 = new DMSPoint(m_52);
    y2->setXY(XtoScreenX(0), YtoScreenY(1), true);
    y2->m_416 = true;
    y2->m_412 = 0;
    m_492 = new DMSZLine(m_52);
    m_492->setStartPoint(x1);
    m_492->setEndPoint(x2);
    m_492->setDmsNameStr("X轴");
    m_492->setDmsHideName(false);
    m_492->setDms80(0);
    m_492->show();
    m_496 = new DMSZLine(m_52);
    m_496->setStartPoint(y1);
    m_496->setEndPoint(y2);
    m_496->setDmsNameStr("Y轴");
    m_496->setDmsHideName(false);
    m_496->setDms80(0);
    m_496->show();
    m_488->setDmsHideAndEnable(m_509);
    m_496->setDmsHideAndEnable(true);
    m_492->setDmsHideAndEnable(true);
    m_488->forceSetDmsID(-10);
    x1->forceSetDmsID(-11);
    x2->forceSetDmsID(-12);
    y1->forceSetDmsID(-13);
    y2->forceSetDmsID(-14);
    m_492->forceSetDmsID(-15);
    m_496->forceSetDmsID(-16);
    m_488->getTextx()->forceSetDmsID(-17);
    m_488->getTexty()->forceSetDmsID(-18);
    m_568.append(m_488);
    m_568.append(x1);
    m_568.append(x2);
    m_568.append(y1);
    m_568.append(y2);
    m_568.append(m_492);
    m_568.append(m_496);
    m_568.append(m_488->getTextx());
    m_568.append(m_488->getTexty());
    m_488->initObjectID();
}

void DMSHandle::initializeNoUpdate()
{
    initCartoonStatus();
    if (DMSTangramDlg::currentObj)
        DMSTangramDlg::currentObj->SelfKilled();
    clearSelList();
    RecoverState();
    m_80 = 1;
    m_460 = 0;
    m_456 = 0;
    initNameIndex();
    m_40 = 0;
    m_468 = "";
    m_dmeasureTexty = -15;
    m_dmeasureTextx = 0;
    DMSBaseAttribute::clearItemList();
    variablelist.setAutoDelete(false);
    variablelist.clear();
    if (m_pDMSObjectList)
        m_pDMSObjectList->initialize();
    m_504->initAxes();
    if (m_phandle)
        m_phandle->DeleteAxesObjects();
    if (m_phandle)
        m_phandle->DrawAxesObjects();
    readConfig();
    repaintAxesAndGrid();
}

void DMSHandle::initialize()
{
    initializeNoUpdate();
    MainWindow *window = m_pMainWin;
    if (window) {
        if (window->m_492)
            delete window->m_492;
        window->m_492 = 0;
    }
    QApplication::postEvent(m_pDMathView, new QCustomEvent(1100));
}

void DMSHandle::initAxes()
{
    m_460 = 0;
    m_509 = true;
    m_510 = false;
    m_508 = true;
    m_504 = new DMSAxesAndGridItem(m_52);
    m_504->setZ(-5);
    m_504->setVisible(true);
    DrawAxesObjects();
}

DMSHandle::DMSHandle(QCanvas *canvas)
    : QObject()
    , m_52(canvas)
    , m_476(0, 0)
{
    m_80 = 1;
    m_36 = 0;
    m_40 = 0;
    intervaltime = 200;
    animatetime = 2;
    isaliasedLine = 1;
    Pointnumber = 2;
    m_220 = 0;
    m_408 = 0;
    m_456 = 0;
    m_568.setAutoDelete(false);
    m_pTracePixmap = new DMSTracePixmap(m_52);
    m_pTracePixmap->m_60 = this;
    initAxes();
    m_pDMSObjectList = new DMSObjectList();
    m_276.setAutoDelete(true);
    m_308.setAutoDelete(true);
    m_340.setAutoDelete(true);
    variablelist.setAutoDelete(false);
    m_48 = new QCanvasRectangle(0, 0, 0, 0, m_52);
    m_48->setPen(QPen(Qt::red, 1, DashLine));
    m_48->setVisible(false);
    m_dmeasureTexty = -15;
    m_dmeasureTextx = 0;
    m_544 = 288;
    m_548 = 210;
    m_511 = true;
    m_560 = 30;
    m_552 = 144;
    m_556 = 105;
    m_512.setAutoDelete(false);
    m_460 = 0;
    m_72 = 0;
    m_76 = 0;
    m_500 = 0;
    readConfig();
}

void DMSHandle::addMoveObject(QPoint pt, double x, double y)
{
    int found = 0;      // 1: something that does not move, 2: m_412
    QCanvasItemList list = m_52->collisions(SelectedRect);
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        int kind = (*it)->rtti();
        if (kind < 16 || kind == 0x200)
            continue;
        if (kind == 0x305) {
            m_412 = (DMSPoint *)*it;
            found = 2;
            break;
        } else if (kind == 0x302) {
            int relation = ((DMSConstrainPoint *)*it)->m_488;
            found = 1;
            if (relation == 2055)
                found = 2;
            else if (relation == 2056)
                found = 2;
            else if (relation == 2057)
                found = 2;
            else if (relation == 2058)
                found = 2;
            if (found == 2) {
                m_412 = (DMSPoint *)*it;
                break;
            }
        } else if (kind == 0x307) {
            m_412 = (DMSPoint *)*it;
            found = 2;
            break;
        } else {
            found = 1;
        }
    }
    if (found == 2) {
        if (!m_408)
            m_408 = new DMSCartoonDlg();
        if (m_408->isHidden())
            m_408->move(0, 0);
        m_408->show();
        m_408->addMovingObject(m_412);
        m_412->m_133 = true;
    } else if (found == 1) {
        QMessageBox::information(0, QObject::tr("警告"), QObject::tr("此对象不能运动!!!"));
    }
}

int DMSHandle::getInputRealLenght(double *result)
{
    int ok = 0;
    double lenght = 1;
    DMSSetSegmentLengthDlg *dialog = new DMSSetSegmentLengthDlg(m_pMainWin);
    dialog->setCaption(QObject::tr("设置长度"));
    QString label = QObject::tr("长轴或实轴长度(2a):");
    dialog->setDispInfoLabel(label);
    dialog->setLineEditDefault(lenght);
    dialog->setFixedSize(QSize(dialog->width(), dialog->height()));
    if (dialog->exec(0) == 1) {
        lenght = dialog->m_232;
        if (lenght < 0 || lenght > (DmsWidth + DmsWidth) / DmsZoom) {
            QMessageBox::information(0, QObject::tr("警告"), QObject::tr("长度不能为负或者超出屏幕范围!!!"));
            ok = getInputRealLenght(&lenght);
        } else {
            ok = 1;
        }
    }
    delete dialog;
    *result = lenght;
    return ok;
}

QString DMSHandle::getInputAngle()
{
    QString angle = "";
    DMSDialog *dialog = new DMSDialog(0, m_pMainWin);
    if (dialog->exec(0) == 1)
        angle = dialog->getValueVal();
    if (dialog)
        delete dialog;
    return angle;
}

void DMSHandle::addLineConstAngle(QPoint pt)
{
    if (m_40 == 0) {
        clearSelList();
        DMSLine *line = (DMSLine *)onsegment(pt);
        if (line) {
            m_512.append(line);
            m_40 = 1;
        }
    } else if (m_40 == 1) {
        SelectedRect = QRect(pt.x() - 4, pt.y() - 4, 8, 8);
        QCanvasItemList list = m_52->collisions(SelectedRect);
        bool found = false;
        for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
            if (((*it)->rtti() & 0xff00) == 0x300) {
                DMSLine *line = (DMSLine *)m_512.at(0);
                if (*it == line->m_368 || *it == line->m_372) {
                    m_512.append((DMSPoint *)*it);
                    m_40 = 0;
                    found = true;
                    break;
                }
            }
        }
        if (!found)
            QMessageBox::information(0, QObject::tr("警告"), QObject::tr("此点必须是线段的一个端点!!!"));
    }
    if (m_512.count() == 2) {
        DMSDialog *dialog = new DMSDialog(0, m_pMainWin);
        if (dialog->exec(0) == 1) {
            m_212 = new DMSLineConstAngle(m_52);
            m_212->setDmsNameStr(allotName(NameAngle));
            m_212->m_428 = dialog->m_412 == 2;
            m_212->setLine((DMSLine *)m_512.at(0));
            m_212->setPoint((DMSPoint *)m_512.at(1));
            m_212->setConstAngle(dialog->getValueVal());
            m_212->setAangle();
            m_212->setDmsHide(true);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_212);
            m_452 = new DMSCalculate(m_52);
            m_452->setQitem(m_212);
            m_452->m_408 = dialog->m_412 == 2;
            m_452->setvariablename(m_212->dmsName());
            m_452->setvariableexp(m_212->angleText());
            m_452->setDmsHide(true);
            m_452->setDmsNameStr(allotName(NameCalculate));
            m_452->setDmsHideName(false);
            if (m_52)
                m_52->update();
            variablelist.append(m_452);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_452);
            allotmeasureTextPos();
            m_452->m_432 = true;
            m_452->setXY(m_dmeasureTextx, m_dmeasureTexty);
            if (dialog)
                delete dialog;
        } else {
            if (dialog)
                delete dialog;
        }
        m_40 = 0;
        clearSelList();
    }
}

DMSPoint *DMSHandle::addUnMovePoint(int, QPoint pt, bool on)
{
    DMSPoint *point = new DMSUnMovePoint(m_52);
    if (pt.x() == 0 && pt.y() == 0) {
#ifdef __mips__
        point->setXY(rand() % 300, rand() % 200, true);
#else
        int x = rand() % 300;       // the device takes the left argument first, x86 the right one
        point->setXY(x, rand() % 200, true);
#endif
    } else
        point->setXY(pt.x(), pt.y(), true);
    point->setDmsHide(false);
    point->m_412 = 0;
    point->setDmsNameStr(allotName(NamePoint));
    if (!on)
        point->setDmsHideName(false);
    return point;
}

DMSPoint *DMSHandle::addUnMovePoint(QPoint pt, bool on)
{
    DMSPoint *point = new DMSUnMovePoint(m_52);
    if (pt.x() == 0 && pt.y() == 0) {
#ifdef __mips__
        point->setXY(rand() % 300, rand() % 200, true);
#else
        int x = rand() % 300;       // the device takes the left argument first, x86 the right one
        point->setXY(x, rand() % 200, true);
#endif
    } else
        point->setXY(pt.x(), pt.y(), true);
    point->setDmsHide(false);
    point->m_412 = 0;
    point->setDmsNameStr(allotName(NamePoint));
    point->setDmsHideName(false);
    if (m_pDMSObjectList)
        m_pDMSObjectList->addToList(point);
    return point;
}

void DMSHandle::addperbisectorLine(QPoint pt)
{
    if (m_40 == 0) {
        DMSPoint *point = (DMSPoint *)onpoint(pt);
        if (point) {
            m_512.append(point);
            m_40 = 0;
        } else {
            DMSLine *line = (DMSLine *)onsegment(pt);
            if (line) {
                DMSPerBisector *bisector = new DMSPerBisector(m_52);
                bisector->setSegment(line);
                bisector->setVisible(true);
                bisector->m_492 = 2;
                bisector->setModified(true);
                if (m_pDMSObjectList)
                    m_pDMSObjectList->addToList(bisector);
                bisector->setDmsNameStr(allotName((NameType)1));
                m_40 = 0;
                clearSelList();
            }
        }
    } else if (m_40 == 1) {
        DMSPoint *point = (DMSPoint *)onpoint(pt);
        if (m_512.at(0) == point)
            return;
        if (point) {
            m_512.append(point);
            m_40 = 0;
        } else {
            DMSLine *line = (DMSLine *)onsegment(pt);
            if (line) {
                DMSPerBisector *bisector = new DMSPerBisector(m_52);
                bisector->setSegment(line);
                bisector->setVisible(true);
                bisector->m_492 = 2;
                bisector->setModified(true);
                if (m_pDMSObjectList)
                    m_pDMSObjectList->addToList(bisector);
                bisector->setDmsNameStr(allotName((NameType)1));
                m_40 = 0;
                clearSelList();
            }
        }
    }
    if (m_512.count() == 2) {
        DMSPerBisector *bisector = new DMSPerBisector(m_52);
        bisector->setPoint1((DMSPoint *)m_512.at(0));
        bisector->setPoint2((DMSPoint *)m_512.at(1));
        bisector->setVisible(true);
        bisector->m_492 = 1;
        bisector->setModified(true);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(bisector);
        bisector->setDmsNameStr(allotName((NameType)1));
        m_40 = 0;
        clearSelList();
    }
}

void DMSHandle::MakePointByFunctionLine(DMSFunction *function, DMSLine *line)
{
    DMSTranslate translate;
    Tag_CDMSLine l1 HOST_ZERO;
    Tag_CDMSLine l2 HOST_ZERO;
    translate.FillStruct((DMSLine *)m_436, &l2);
    l1 = Coefficient(function->getFunctionLine());
    l2 = Coefficient(l2);
    l1.type = 0;
    l2.type = 0;
    int count = 0;
    tag_CDMSPOINT *p = IntersectLines(l1, l2, &count);
    if (count == 2) {
        double x = p->x;
        double y = p->y;
        DMSPoint *point = addUnMovePoint(QPoint(0, 0), true);
        DMSIntersectPoint *object = new DMSIntersectPoint(m_52);
        object->AddChild(point);
        m_pDMSObjectList->addToList(object);
        object->Watch(function, line, 31, 5);
        if (m_52 && dmsInt(x) >= 0 && dmsInt(y) >= 0 && dmsInt(x) < m_52->width() && dmsInt(y) < m_52->height())
            m_52->update();
        else
            QMessageBox::information(0, QObject::tr("提示"), QObject::tr("两线交点在画布之外。\n现在您无法看到。"));
    }
    if (count == 1)
        QMessageBox::warning(0, QObject::tr("注意"), QObject::tr("两线平行或者重合。"));
    if (count == 0)
        QMessageBox::warning(0, QObject::tr("注意"), QObject::tr("两线无交点。"));
    free(p);
}

void DMSHandle::MakePointByConicFunction(DMSBaseAttribute *conic, DMSFunction *function, bool all, QPoint pt)
{
    double x0;
    int index;
    if (function->getFunctionStruct() == 1) {
        Tag_CDMSLine line = function->getFunctionLine();
        line = LineToPoints(line);
        line.type = 0;
        tag_CDMSPOINT *p = IntersectLineConic(line, DMSIntersectPoint::GetConic(conic));
        if (!p) {
            QMessageBox::information(0, QObject::tr("提示"), QObject::tr("两者没有交点。"));
            return;
        }
        QList<DMSPoint> list;
        if (all) {
            if (p[0].x == p[1].x && p[0].y == p[1].y) {
                list.append(addUnMovePoint(QPoint(0, 0), true));
                index = 0;
            } else {
                list.append(addUnMovePoint(QPoint(0, 0), true));
                list.append(addUnMovePoint(QPoint(0, 0), true));
                index = 5;
            }
        } else {
            x0 = XtoScreenX(p[0].x);
            double y0 = YtoScreenY(p[0].y);
            double x1 = XtoScreenX(p[1].x);
            double y1 = YtoScreenY(p[1].y);
            if (QPoint(dmsPix(x0) - pt.x(), dmsPix(y0) - pt.y()).manhattanLength() > QPoint(dmsPix(x1) - pt.x(), dmsPix(y1) - pt.y()).manhattanLength())
                index = 1;
            else
                index = 0;
            list.append(addUnMovePoint(QPoint(0, 0), true));
            list.at(0)->setXY(XtoScreenX(p[index].x), YtoScreenY(p[index].y), true);
        }
        DMSIntersectPoint *object = new DMSIntersectPoint(m_52);
        for (int i = 0; i < (int)list.count(); i++)
            object->AddChild(list.at(i));
        object->Watch(conic, function, 35, index);
        m_pDMSObjectList->addToList(object);
        object->m_600 = function->getFunctionStruct() - 1;
        if (m_52)
            m_52->update();
        delete p;
    } else if (function->getFunctionStruct() == 2) {
        tag_CDMSPOINT p[4];
        int count = IntersectConics(DMSIntersectPoint::GetConic(conic), function->getFunctionConic(), p);
        if (count <= 0) {
            QMessageBox::warning(0, QObject::tr("结果"), QObject::tr("两曲线没有交点"));
            return;
        }
        QList<DMSPoint> list;
        if (all) {
            for (int i = 0; i < 4; i++) {
                DMSPoint *point = addUnMovePoint(QPoint(0, 0), true);
                list.append(point);
                if (point->dmsNameItem())
                    point->dmsNameItem()->setVisible(i < count);
                point->setDmsHide(i < count);
            }
            index = 0;
        } else {
            index = 0;
            for (int i = 1; i < count; i++) {
                x0 = XtoScreenX(p[index].x);
                double y0 = YtoScreenY(p[index].y);
                double x1 = XtoScreenX(p[i].x);
                double y1 = YtoScreenY(p[i].y);
                if (QPoint(dmsPix(x0) - pt.x(), dmsPix(y0) - pt.y()).manhattanLength() > QPoint(dmsPix(x1) - pt.x(), dmsPix(y1) - pt.y()).manhattanLength())
                    index = i;
            }
            list.append(addUnMovePoint(QPoint(0, 0), true));
            list.at(0)->setXY(XtoScreenX(p[index].x), YtoScreenY(p[index].y), true);
        }
        DMSIntersectPoint *object = new DMSIntersectPoint(m_52);
        for (int i = 0; i < (int)list.count(); i++)
            object->AddChild(list.at(i));
        if (all)
            object->Watch(conic, function, 35, 5);
        else
            object->Watch(conic, function, 35, index);
        m_pDMSObjectList->addToList(object);
        object->m_600 = function->getFunctionStruct() - 1;
        if (m_52)
            m_52->update();
    }
}

void DMSHandle::MakePointByCircleFunction(DMSCircle *circle, DMSFunction *function, bool all, QPoint pt)
{
    tag_CDMSCIRCLE c;
    c.r = circle->m_384 / DmsZoom;
    c.center.x = ScreenXtoX(circle->getCenter()->m_368);
    c.center.y = ScreenYtoY(circle->getCenter()->m_376);
    if (function->getFunctionStruct() == 1) {
        Tag_CDMSLine line = function->getFunctionLine();
        line = LineToPoints(line);
        line.type = 0;
        tag_CDMSPOINT *p = IntersectLineCircle(line, c);
        if (!p) {
            QMessageBox::warning(0, QObject::tr("结果"), QObject::tr("两者没有交点。"));
        } else {
            QList<DMSPoint> list;
            int index;
            if (all) {
                if (p[0].x == p[1].x && p[0].y == p[1].y) {
                    list.append(addUnMovePoint(QPoint(0, 0), true));
                    index = 0;
                } else {
                    list.append(addUnMovePoint(QPoint(0, 0), true));
                    list.append(addUnMovePoint(QPoint(0, 0), true));
                    index = 5;
                }
            } else {
                if (p[0].x == p[1].x && p[0].y == p[1].y) {
                    list.append(addUnMovePoint(QPoint(0, 0), true));
                    index = 0;
                } else {
                    double x0 = XtoScreenX(p[0].x);
                    double y0 = YtoScreenY(p[0].y);
                    double x1 = XtoScreenX(p[1].x);
                    double y1 = YtoScreenY(p[1].y);
                    if (QPoint(dmsPix(x0) - pt.x(), dmsPix(y0) - pt.y()).manhattanLength() > QPoint(dmsPix(x1) - pt.x(), dmsPix(y1) - pt.y()).manhattanLength())
                        index = 1;
                    else
                        index = 0;
                    list.append(addUnMovePoint(QPoint(0, 0), true));
                    list.at(0)->setXY(XtoScreenX(p[index].x), YtoScreenY(p[index].y), true);
                }
            }
            DMSIntersectPoint *object = new DMSIntersectPoint(m_52);
            for (int i = 0; i < (int)list.count(); i++)
                object->AddChild(list.at(i));
            object->Watch(circle, function, 23, index);
            m_pDMSObjectList->addToList(object);
            object->m_600 = function->getFunctionStruct() - 1;
            if (m_52)
                m_52->update();
        }
        delete p;
    } else if (function->getFunctionStruct() == 2) {
        tag_CDMSPOINT p[4];
        int count = IntersectCircleConic(c, function->getFunctionConic(), p);
        if (count > 0) {
            QList<DMSPoint> list;
            int index;
            if (all) {
                for (int i = 0; i < 4; i++) {
                    DMSPoint *point = addUnMovePoint(QPoint(0, 0), true);
                    list.append(point);
                    point->setVisible(i < count);
                    if (point->dmsNameItem())
                        point->dmsNameItem()->setVisible(i < count);
                }
                index = 0;
            } else {
                index = 0;
                for (int i = 1; i < count; i++) {
                    double x0 = XtoScreenX(p[index].x);
                    double y0 = YtoScreenY(p[index].y);
                    double x1 = XtoScreenX(p[i].x);
                    double y1 = YtoScreenY(p[i].y);
                    if (QPoint(dmsPix(x0) - pt.x(), dmsPix(y0) - pt.y()).manhattanLength() > QPoint(dmsPix(x1) - pt.x(), dmsPix(y1) - pt.y()).manhattanLength())
                        index = i;
                }
                list.append(addUnMovePoint(QPoint(0, 0), true));
                list.at(0)->setXY(XtoScreenX(p[index].x), YtoScreenY(p[index].y), true);
            }
            DMSIntersectPoint *object = new DMSIntersectPoint(m_52);
            for (int i = 0; i < (int)list.count(); i++)
                object->AddChild(list.at(i));
            if (all)
                object->Watch(circle, function, 23, 5);
            else
                object->Watch(circle, function, 23, index);
            m_pDMSObjectList->addToList(object);
            object->m_600 = function->getFunctionStruct() - 1;
            if (m_52)
                m_52->update();
        } else {
            QMessageBox::warning(0, QObject::tr("结果"), QObject::tr("两者没有交点。"));
        }
    } else {
        QMessageBox::warning(0, QObject::tr("注意"), QObject::tr("只有一次和二次函数可以求交点"));
    }
}

void DMSHandle::MakePointByFunctionFunction(DMSFunction *first, DMSFunction *second, bool all, QPoint pt)
{
    Tag_CDMSLine l1;
    if (first->getFunctionStruct() == 1 && second->getFunctionStruct() == 1) {
        Tag_CDMSLine l2;
        l1 = first->getFunctionLine();
        l1 = LineToPoints(l1);
        l1.type = 0;
        l2 = second->getFunctionLine();
        l2 = LineToPoints(l2);
        l2.type = 0;
        int count;     // IntersectLines sets it always
        tag_CDMSPOINT *p = IntersectLines(l1, l2, &count);
        if (count == 2) {
            double x = XtoScreenX(p->x);
            double y = YtoScreenY(p->y);
            DMSPoint *point = addUnMovePoint(QPoint(0, 0), true);
            DMSIntersectPoint *object = new DMSIntersectPoint(m_52);
            object->AddChild(point);
            m_pDMSObjectList->addToList(object);
            object->Watch(first, second, 33, 5);
            object->m_600 = ((first->getFunctionStruct() - 1) << 1) | (second->getFunctionStruct() - 1);
            if (m_52 && dmsInt(x) >= 0 && dmsInt(y) >= 0 && dmsInt(x) < m_52->width() && dmsInt(y) < m_52->height())
                m_52->update();
            else
                QMessageBox::information(0, QObject::tr("提示"), QObject::tr("两线交点在画布之外。\n现在您无法看到。"));
        }
        if (count == 1)
            QMessageBox::warning(0, QObject::tr("注意"), QObject::tr("两线平行或者重合。"));
        if (count == 0)
            QMessageBox::warning(0, QObject::tr("注意"), QObject::tr("两线无交点。"));
        free(p);
    } else if (first->getFunctionStruct() == 1 && second->getFunctionStruct() == 2) {
        l1 = first->getFunctionLine();
        l1 = LineToPoints(l1);
        l1.type = 0;
        tag_CDMSPOINT *p = IntersectLineConic(l1, second->getFunctionConic());
        if (!p) {
            QMessageBox::information(0, QObject::tr("提示"), QObject::tr("两者没有交点。"));
            return;
        }
        QList<DMSPoint> list;
        int index;
        if (all) {
            if (p[0].x == p[1].x && p[0].y == p[1].y) {
                list.append(addUnMovePoint(QPoint(0, 0), true));
                index = 0;
            } else {
                list.append(addUnMovePoint(QPoint(0, 0), true));
                list.append(addUnMovePoint(QPoint(0, 0), true));
                index = 5;
            }
        } else {
            double x0 = XtoScreenX(p[0].x);
            double y0 = YtoScreenY(p[0].y);
            double x1 = XtoScreenX(p[1].x);
            double y1 = YtoScreenY(p[1].y);
            if (QPoint(dmsPix(x0) - pt.x(), dmsPix(y0) - pt.y()).manhattanLength() > QPoint(dmsPix(x1) - pt.x(), dmsPix(y1) - pt.y()).manhattanLength())
                index = 1;
            else
                index = 0;
            list.append(addUnMovePoint(QPoint(0, 0), true));
            list.at(0)->setXY(XtoScreenX(p[index].x), YtoScreenY(p[index].y), true);
        }
        DMSIntersectPoint *object = new DMSIntersectPoint(m_52);
        for (int i = 0; i < (int)list.count(); i++)
            object->AddChild(list.at(i));
        object->Watch(first, second, 33, index);
        m_pDMSObjectList->addToList(object);
        object->m_600 = ((first->getFunctionStruct() - 1) << 1) | (second->getFunctionStruct() - 1);
        if (m_52)
            m_52->update();
        delete p;
    } else if (first->getFunctionStruct() == 2 && second->getFunctionStruct() == 1) {
        Tag_CDMSLine l2;
        l2 = second->getFunctionLine();
        l2 = LineToPoints(l2);
        l2.type = 0;
        tag_CDMSPOINT *p = IntersectLineConic(l2, first->getFunctionConic());
        if (!p) {
            QMessageBox::information(0, QObject::tr("提示"), QObject::tr("两者没有交点。"));
            return;
        }
        QList<DMSPoint> list;
        int index;
        if (all) {
            if (p[0].x == p[1].x && p[0].y == p[1].y) {
                list.append(addUnMovePoint(QPoint(0, 0), true));
                index = 0;
            } else {
                list.append(addUnMovePoint(QPoint(0, 0), true));
                list.append(addUnMovePoint(QPoint(0, 0), true));
                index = 5;
            }
        } else {
            double x0 = XtoScreenX(p[0].x);
            double y0 = YtoScreenY(p[0].y);
            double x1 = XtoScreenX(p[1].x);
            double y1 = YtoScreenY(p[1].y);
            if (QPoint(dmsPix(x0) - pt.x(), dmsPix(y0) - pt.y()).manhattanLength() > QPoint(dmsPix(x1) - pt.x(), dmsPix(y1) - pt.y()).manhattanLength())
                index = 1;
            else
                index = 0;
            list.append(addUnMovePoint(QPoint(0, 0), true));
            list.at(0)->setXY(XtoScreenX(p[index].x), YtoScreenY(p[index].y), true);
        }
        DMSIntersectPoint *object = new DMSIntersectPoint(m_52);
        for (int i = 0; i < (int)list.count(); i++)
            object->AddChild(list.at(i));
        object->Watch(first, second, 33, index);
        m_pDMSObjectList->addToList(object);
        object->m_600 = ((first->getFunctionStruct() - 1) << 1) | (second->getFunctionStruct() - 1);
        if (m_52)
            m_52->update();
        delete p;
    } else if (first->getFunctionStruct() == 2 && second->getFunctionStruct() == 2) {
        tag_CDMSPOINT p[4];
        int count = IntersectConics(first->getFunctionConic(), second->getFunctionConic(), p);
        if (count <= 0) {
            QMessageBox::warning(0, QObject::tr("结果"), QObject::tr("两曲线没有交点"));
            return;
        }
        QList<DMSPoint> list;
        int index;
        if (all) {
            for (int i = 0; i < 4; i++) {
                DMSPoint *point = addUnMovePoint(QPoint(0, 0), true);
                list.append(point);
                if (point->dmsNameItem())
                    point->dmsNameItem()->setVisible(i < count);
                point->setDmsHide(i < count);
            }
            index = 0;
        } else {
            index = 0;
            for (int i = 1; i < count; i++) {
                double x0 = XtoScreenX(p[index].x);
                double y0 = YtoScreenY(p[index].y);
                double x1 = XtoScreenX(p[i].x);
                double y1 = YtoScreenY(p[i].y);
                if (QPoint(dmsPix(x0) - pt.x(), dmsPix(y0) - pt.y()).manhattanLength() > QPoint(dmsPix(x1) - pt.x(), dmsPix(y1) - pt.y()).manhattanLength())
                    index = i;
            }
            list.append(addUnMovePoint(QPoint(0, 0), true));
            list.at(0)->setXY(XtoScreenX(p[index].x), YtoScreenY(p[index].y), true);
        }
        DMSIntersectPoint *object = new DMSIntersectPoint(m_52);
        for (int i = 0; i < (int)list.count(); i++)
            object->AddChild(list.at(i));
        if (all)
            object->Watch(first, second, 33, 5);
        else
            object->Watch(first, second, 33, index);
        m_pDMSObjectList->addToList(object);
        object->m_600 = ((first->getFunctionStruct() - 1) << 1) | (second->getFunctionStruct() - 1);
        if (m_52)
            m_52->update();
    }
}

void DMSHandle::MakePointByLineFunction(DMSLine *line, DMSFunction *function, bool all, QPoint pt)
{
    DMSTranslate translate;
    Tag_CDMSLine l1 HOST_ZERO, l2 HOST_ZERO;
    translate.FillStruct(line, &l1);
    l1 = Coefficient(l1);
    if (function->getFunctionStruct() == 1) {
        l2 = function->getFunctionLine();
        l2 = LineToPoints(l2);
        l2.x1 = XtoScreenX(l2.x1);
        l2.x2 = XtoScreenX(l2.x2);
        l2.y1 = YtoScreenY(l2.y1);
        l2.y2 = YtoScreenY(l2.y2);
        l1.type = GetLineType(line->rtti());
        l2.type = 0;
        int count = 0;
        tag_CDMSPOINT *p = IntersectLines(l1, l2, &count);
        if (count == 2 && !DMSIntersectPoint::Test_PointOnLine(*p, l1))
            count = 0;
        if (count == 2) {
            double x = p->x;
            double y = p->y;
            DMSPoint *point = addUnMovePoint(QPoint(0, 0), true);
            DMSIntersectPoint *object = new DMSIntersectPoint(m_52);
            object->AddChild(point);
            m_pDMSObjectList->addToList(object);
            object->Watch(line, function, 13, 5);
            object->m_600 = function->getFunctionStruct() - 1;
            if (m_52 && dmsInt(x) >= 0 && dmsInt(y) >= 0 && dmsInt(x) < m_52->width() && dmsInt(y) < m_52->height())
                m_52->update();
            else
                QMessageBox::information(0, QObject::tr("提示"), QObject::tr("两线交点在画布之外。\n现在您无法看到。"));
        }
        if (count == 1)
            QMessageBox::warning(0, QObject::tr("注意"), QObject::tr("两线平行或者重合。"));
        if (count == 0)
            QMessageBox::warning(0, QObject::tr("注意"), QObject::tr("两线无交点。"));
    } else if (function->getFunctionStruct() == 2) {
        Tag_CDMSLine l;
        tag_CDMSPOINT a;
        tag_CDMSPOINT b;
        a.x = ScreenXtoX(l1.x1);
        a.y = ScreenYtoY(l1.y1);
        b.x = ScreenXtoX(l1.x2);
        b.y = ScreenYtoY(l1.y2);
        l = Coefficient_two(a, b);
        l.type = 0;
        tag_CDMSPOINT *p = IntersectLineConic(l, function->getFunctionConic());
        l.type = GetLineType(line->rtti());
        if (p && !DMSIntersectPoint::Test_PointOnLine(p[0], l)) {
            if (!DMSIntersectPoint::Test_PointOnLine(p[1], l)) {
                delete p;
                p = 0;
            }
        }
        if (!p) {
            QMessageBox::information(0, QObject::tr("提示"), QObject::tr("两者没有交点。"));
            return;
        }
        QList<DMSPoint> list;
        int index;
        if (all) {
            if (p[0].x == p[1].x && p[0].y == p[1].y) {
                list.append(addUnMovePoint(QPoint(0, 0), true));
                index = 0;
            } else {
                list.append(addUnMovePoint(QPoint(0, 0), true));
                list.append(addUnMovePoint(QPoint(0, 0), true));
                index = 5;
            }
        } else {
            double x0 = XtoScreenX(p[0].x);
            double y0 = YtoScreenY(p[0].y);
            double x1 = XtoScreenX(p[1].x);
            double y1 = YtoScreenY(p[1].y);
            if (QPoint(dmsPix(x0) - pt.x(), dmsPix(y0) - pt.y()).manhattanLength() > QPoint(dmsPix(x1) - pt.x(), dmsPix(y1) - pt.y()).manhattanLength())
                index = 1;
            else
                index = 0;
            list.append(addUnMovePoint(QPoint(0, 0), true));
            list.at(0)->setXY(XtoScreenX(p[index].x), YtoScreenY(p[index].y), true);
        }
        DMSIntersectPoint *object = new DMSIntersectPoint(m_52);
        for (int i = 0; i < (int)list.count(); i++)
            object->AddChild(list.at(i));
        qDebug("kk=%d", index);
        object->Watch(line, function, 13, index);
        m_pDMSObjectList->addToList(object);
        object->m_600 = function->getFunctionStruct() - 1;
        if (m_52)
            m_52->update();
        delete p;
    } else {
        l1.x1 = ScreenXtoX(l1.x1);
        l1.x2 = ScreenXtoX(l1.x2);
        l1.y1 = ScreenYtoY(l1.y1);
        l1.y2 = ScreenYtoY(l1.y2);
        l1 = Coefficient(l1);
        qDebug("cl1.a=%12.f,cl1.b=%12.f,cl1.c=%12.f", l1.a, l1.b, l1.c);
        if (fabs(l1.a) < 1e-10 && fabs(l1.c) < 1e-10) {     // the x axis: a zero of the function
            QString text = function->GetNoParaExpress();
            QString derived = function->GetNoParaDeriveExpress();
            tag_CDMSPOINT p;
            if (!(derived == "") && !(text == "")
                && NewtonRaphsonMethodSolveFounction((char *)text.latin1(), (char *)derived.latin1(), ScreenXtoX(pt.x()), 1e-05, 100, &p) == 1) {
                qDebug("1111111111111");
                double x = XtoScreenX(p.x);
                double y = YtoScreenY(p.y);
                DMSPoint *point = addUnMovePoint(QPoint(0, 0), true);
                point->setXY(pt.x(), pt.y(), true);
                DMSIntersectPoint *object = new DMSIntersectPoint(m_52);
                object->AddChild(point);
                m_pDMSObjectList->addToList(object);
                object->Watch(line, function, 13, 5);
                object->m_600 = function->getFunctionStruct() - 1;
                if (m_52 && dmsInt(x) >= 0 && dmsInt(y) >= 0 && dmsInt(x) < m_52->width() && dmsInt(y) < m_52->height())
                    m_52->update();
                else
                    QMessageBox::information(0, QObject::tr("提示"), QObject::tr("两线交点在画布之外。\n现在您无法看到。"));
            } else {
                QMessageBox::warning(0, QObject::tr("注意"), QObject::tr("交点无法确定"));
            }
        }
    }
}

void DMSHandle::MakePointByLineLine(DMSLine *first, DMSLine *second)
{
    DMSTranslate translate;
    Tag_CDMSLine l1 HOST_ZERO;
    Tag_CDMSLine l2 HOST_ZERO;
    translate.FillStruct((DMSLine *)m_432, &l1);
    translate.FillStruct((DMSLine *)m_436, &l2);
    l1 = Coefficient(l1);
    l2 = Coefficient(l2);
    l1.type = GetLineType(m_432->rtti());
    l2.type = GetLineType(m_436->rtti());
    int count = 0;
    tag_CDMSPOINT *p = IntersectLines(l1, l2, &count);
    if (count == 2) {
        if (!DMSIntersectPoint::Test_PointOnLine(*p, l1) || !DMSIntersectPoint::Test_PointOnLine(*p, l2))
            count = 0;
    }
    if (count == 2) {
        double x = p->x;
        double y = p->y;
        DMSPoint *point = addUnMovePoint(QPoint(0, 0), true);
        DMSIntersectPoint *object = new DMSIntersectPoint(m_52);
        object->AddChild(point);
        m_pDMSObjectList->addToList(object);
        object->Watch(first, second, 11, 5);
        if (m_52 && dmsInt(x) >= 0 && dmsInt(y) >= 0 && dmsInt(x) < m_52->width() && dmsInt(y) < m_52->height())
            m_52->update();
        else
            QMessageBox::information(0, QObject::tr("提示"), QObject::tr("两线交点在画布之外。\n现在您无法看到。"));
    }
    if (count == 1)
        QMessageBox::warning(0, QObject::tr("注意"), QObject::tr("两线平行或者重合。"));
    if (count == 0)
        QMessageBox::warning(0, QObject::tr("注意"), QObject::tr("两线无交点。"));
    free(p);
}

void DMSHandle::MakePointByLineCircle(DMSLine *line, DMSCircle *circle, bool all, QPoint pt)
{
    if (!line->visible())
        return;
    DMSTranslate translate;
    Tag_CDMSLine l HOST_ZERO;
    translate.FillStruct(line, &l);
    tag_CDMSPOINT a;
    tag_CDMSPOINT b;
    a.x = ScreenXtoX(l.x1);
    a.y = ScreenYtoY(l.y1);
    b.x = ScreenXtoX(l.x2);
    b.y = ScreenYtoY(l.y2);
    l = Coefficient_two(a, b);
    l.type = GetLineType(line->rtti());
    tag_CDMSCIRCLE c;
    c.r = circle->m_384 / DmsZoom;
    c.center.x = ScreenXtoX(circle->getCenter()->m_368);
    c.center.y = ScreenYtoY(circle->getCenter()->m_376);
    tag_CDMSPOINT *p = IntersectLineCircle(l, c);
    if (p) {
        bool on = DMSIntersectPoint::Test_PointOnLine(p[0], l) || DMSIntersectPoint::Test_PointOnLine(p[1], l);
        if (!on) {
            delete p;
            p = 0;
        }
    }
    if (!p) {
        QMessageBox::warning(0, QObject::tr("结果"), QObject::tr("两者没有交点。"));
    } else {
        QList<DMSPoint> list;
        int index;
        if (all) {
            if (p[0].x == p[1].x && p[0].y == p[1].y) {
                list.append(addUnMovePoint(QPoint(0, 0), true));
                index = 0;
            } else {
                list.append(addUnMovePoint(QPoint(0, 0), true));
                list.append(addUnMovePoint(QPoint(0, 0), true));
                index = 5;
            }
        } else {
            if (p[0].x == p[1].x && p[0].y == p[1].y) {
                list.append(addUnMovePoint(QPoint(0, 0), true));
                index = 0;
            } else {
                double x0 = XtoScreenX(p[0].x);
                double y0 = YtoScreenY(p[0].y);
                double x1 = XtoScreenX(p[1].x);
                double y1 = YtoScreenY(p[1].y);
                if (QPoint(dmsPix(x0) - pt.x(), dmsPix(y0) - pt.y()).manhattanLength() > QPoint(dmsPix(x1) - pt.x(), dmsPix(y1) - pt.y()).manhattanLength())
                    index = 1;
                else
                    index = 0;
                list.append(addUnMovePoint(QPoint(0, 0), true));
                list.at(0)->setXY(XtoScreenX(p[index].x), YtoScreenY(p[index].y), true);
            }
        }
        DMSIntersectPoint *object = new DMSIntersectPoint(m_52);
        for (int i = 0; i < (int)list.count(); i++)
            object->AddChild(list.at(i));
        object->Watch(line, circle, 12, index);
        m_pDMSObjectList->addToList(object);
        if (m_52)
            m_52->update();
    }
    delete p;
}

void DMSHandle::MakePointByCircleCircle(DMSCircle *first, DMSCircle *second, bool all, QPoint pt)
{
    tag_CDMSCIRCLE c1;
    c1.r = first->m_384 / DmsZoom;
    c1.center.x = ScreenXtoX(first->getCenter()->m_368);
    c1.center.y = ScreenYtoY(first->getCenter()->m_376);
    tag_CDMSCIRCLE c2;
    c2.r = second->m_384 / DmsZoom;
    c2.center.x = ScreenXtoX(second->getCenter()->m_368);
    c2.center.y = ScreenYtoY(second->getCenter()->m_376);
    tag_CDMSPOINT *p = IntersectCircles(c1, c2);
    if (!p) {
        QMessageBox::warning(0, QObject::tr("结果"), QObject::tr("两圆没有交点。"));
    } else {
        QList<DMSPoint> list;
        if (all) {
            DMSIntersectPoint *object;
            if (p[0].x == p[1].x && p[0].y == p[1].y) {
                list.append(addUnMovePoint(QPoint(0, 0), true));
                object = new DMSIntersectPoint(m_52);
                object->AddChild(list.at(0));
                m_pDMSObjectList->addToList(object);
                object->Watch(first, second, 22, 0);
            } else {
                list.append(addUnMovePoint(QPoint(0, 0), true));
                list.append(addUnMovePoint(QPoint(0, 0), true));
                object = new DMSIntersectPoint(m_52);
                object->AddChild(list.at(0));
                object->AddChild(list.at(1));
                m_pDMSObjectList->addToList(object);
                object->Watch(first, second, 22, 5);
            }
            list.clear();
        } else {
            int index;
            double x0 = XtoScreenX(p[0].x);
            double y0 = YtoScreenY(p[0].y);
            double x1 = XtoScreenX(p[1].x);
            double y1 = YtoScreenY(p[1].y);
            if (QPoint(dmsPix(x0) - pt.x(), dmsPix(y0) - pt.y()).manhattanLength() > QPoint(dmsPix(x1) - pt.x(), dmsPix(y1) - pt.y()).manhattanLength())
                index = 1;
            else
                index = 0;
            list.append(addUnMovePoint(QPoint(0, 0), true));
            DMSIntersectPoint *object = new DMSIntersectPoint(m_52);
            object->AddChild(list.at(0));
            m_pDMSObjectList->addToList(object);
            object->m_364.at(0)->setXY(XtoScreenX(p[index].x), YtoScreenY(p[index].y), true);
            object->Watch(first, second, 22, index);
        }
        if (m_52)
            m_52->update();
    }
    delete p;
}

void DMSHandle::MakePointByCircleConic(DMSCircle *circle, DMSBaseAttribute *conic, bool all, QPoint pt)
{
    tag_CDMSCIRCLE c;
    c.r = circle->m_384 / DmsZoom;
    c.center.x = ScreenXtoX(circle->getCenter()->m_368);
    c.center.y = ScreenYtoY(circle->getCenter()->m_376);
    tag_CDMSPOINT p[4];
    int count = IntersectCircleConic(c, DMSIntersectPoint::GetConic(conic), p);
    if (count > 0) {
        QList<DMSPoint> list;
        int index;
        if (all) {
            for (int i = 0; i < 4; i++) {
                DMSPoint *point = addUnMovePoint(QPoint(0, 0), true);
                list.append(point);
                point->setVisible(i < count);
                if (point->dmsNameItem())
                    point->dmsNameItem()->setVisible(i < count);
            }
            index = 0;
        } else {
            index = 0;
            for (int i = 1; i < count; i++) {
                double x0 = XtoScreenX(p[index].x);
                double y0 = YtoScreenY(p[index].y);
                double x1 = XtoScreenX(p[i].x);
                double y1 = YtoScreenY(p[i].y);
                if (QPoint(dmsPix(x0) - pt.x(), dmsPix(y0) - pt.y()).manhattanLength() > QPoint(dmsPix(x1) - pt.x(), dmsPix(y1) - pt.y()).manhattanLength())
                    index = i;
            }
            list.append(addUnMovePoint(QPoint(0, 0), true));
            list.at(0)->setXY(XtoScreenX(p[index].x), YtoScreenY(p[index].y), true);
        }
        DMSIntersectPoint *object = new DMSIntersectPoint(m_52);
        for (int i = 0; i < (int)list.count(); i++)
            object->AddChild(list.at(i));
        if (all)
            object->Watch(circle, conic, 25, 5);
        else
            object->Watch(circle, conic, 25, index);
        m_pDMSObjectList->addToList(object);
        if (m_52)
            m_52->update();
    } else {
        QMessageBox::warning(0, QObject::tr("结果"), QObject::tr("两者没有交点。"));
    }
}

void DMSHandle::MakePointByConicConic(DMSBaseAttribute *first, DMSBaseAttribute *second, bool all, QPoint pt)
{
    tag_CDMSPOINT p[4];
    int count = IntersectConics(DMSIntersectPoint::GetConic(first), DMSIntersectPoint::GetConic(second), p);
    if (count > 0) {
        QList<DMSPoint> list;
        int index;
        if (all) {
            for (int i = 0; i < 4; i++) {
                DMSPoint *point = addUnMovePoint(QPoint(0, 0), true);
                list.append(point);
                if (point->dmsNameItem())
                    point->dmsNameItem()->setVisible(i < count);
                point->setDmsHide(i < count);
            }
            index = 0;
        } else {
            index = 0;
            for (int i = 1; i < count; i++) {
                double x0 = XtoScreenX(p[index].x);
                double y0 = YtoScreenY(p[index].y);
                double x1 = XtoScreenX(p[i].x);
                double y1 = YtoScreenY(p[i].y);
                if (QPoint(dmsPix(x0) - pt.x(), dmsPix(y0) - pt.y()).manhattanLength() > QPoint(dmsPix(x1) - pt.x(), dmsPix(y1) - pt.y()).manhattanLength())
                    index = i;
            }
            list.append(addUnMovePoint(QPoint(0, 0), true));
            list.at(0)->setXY(XtoScreenX(p[index].x), YtoScreenY(p[index].y), true);
        }
        DMSIntersectPoint *object = new DMSIntersectPoint(m_52);
        for (int i = 0; i < (int)list.count(); i++)
            object->AddChild(list.at(i));
        if (all)
            object->Watch(first, second, 55, 5);
        else
            object->Watch(first, second, 55, index);
        m_pDMSObjectList->addToList(object);
        if (m_52)
            m_52->update();
    } else {
        QMessageBox::warning(0, QObject::tr("结果"), QObject::tr("两曲线没有交点"));
    }
}

void DMSHandle::MakePointByLineConic(DMSLine *line, DMSBaseAttribute *conic, bool all, QPoint pt)
{
    if (!line->visible())
        return;
    DMSTranslate translate;
    Tag_CDMSLine l HOST_ZERO;
    translate.FillStruct(line, &l);
    tag_CDMSPOINT a;
    tag_CDMSPOINT b;
    a.x = ScreenXtoX(l.x1);
    a.y = ScreenYtoY(l.y1);
    b.x = ScreenXtoX(l.x2);
    b.y = ScreenYtoY(l.y2);
    l = Coefficient_two(a, b);
    l.type = 0;
    tag_CDMSPOINT *p = IntersectLineConic(l, DMSIntersectPoint::GetConic(conic));
    l.type = GetLineType(line->rtti());
    if (p) {
        bool on = DMSIntersectPoint::Test_PointOnLine(p[0], l) || DMSIntersectPoint::Test_PointOnLine(p[1], l);
        if (!on) {
            delete p;
            p = 0;
        }
    }
    if (!p) {
        QMessageBox::information(0, QObject::tr("提示"), QObject::tr("两者没有交点。"));
        return;
    }
    QList<DMSPoint> list;
    int index;
    if (all) {
        if (p[0].x == p[1].x && p[0].y == p[1].y) {
            list.append(addUnMovePoint(QPoint(0, 0), true));
            index = 0;
        } else {
            list.append(addUnMovePoint(QPoint(0, 0), true));
            list.append(addUnMovePoint(QPoint(0, 0), true));
            index = 5;
        }
    } else {
        double x0 = XtoScreenX(p[0].x);
        double y0 = YtoScreenY(p[0].y);
        double x1 = XtoScreenX(p[1].x);
        double y1 = YtoScreenY(p[1].y);
        if (QPoint(dmsPix(x0) - pt.x(), dmsPix(y0) - pt.y()).manhattanLength() > QPoint(dmsPix(x1) - pt.x(), dmsPix(y1) - pt.y()).manhattanLength())
            index = 1;
        else
            index = 0;
        list.append(addUnMovePoint(QPoint(0, 0), true));
        list.at(0)->setXY(XtoScreenX(p[index].x), YtoScreenY(p[index].y), true);
    }
    DMSIntersectPoint *object = new DMSIntersectPoint(m_52);
    for (int i = 0; i < (int)list.count(); i++)
        object->AddChild(list.at(i));
    object->Watch(line, conic, 15, index);
    m_pDMSObjectList->addToList(object);
    if (m_52)
        m_52->update();
    delete p;
}

void DMSHandle::ShowIntersectPoint(QPoint pt)
{
    SelectedRect = QRect(pt.x() - 4, pt.y() - 4, 8, 8);
    QCanvasItemList list = m_52->collisions(SelectedRect);
    QCanvasItem *first = m_432;
    GetConics(pt);
    if (!m_436) {
        for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
            if (!(((*it)->rtti() & 0xff00) == 0x500 || ((*it)->rtti() & 0xfff0) == 0x410 || ((*it)->rtti() & 0xfff0) == 0x440 || (*it)->rtti() == 0xc50))
                continue;
            qDebug("5555555555555");
            QCanvasItem *item = *it;
            if (item->rtti() == 0xc50) {
                if (!((DMSFunction *)*it)->isOnFuction(pt))
                    continue;
            } else if (((*it)->rtti() & 0xff00) != 0x500) {
                m_220 = (DMSCircle *)*it;
                double dx = m_220->getCenter()->x() - pt.x();
                double dy = m_220->getCenter()->y() - pt.y();
                if (fabs(sqrtf(dx * dx + dy * dy) - m_220->m_384) > 10)
                    continue;
            }
            if (!m_432) {
                m_432 = item;
                if (m_432->rtti() == 0xc50)
                    ItemToBase(m_432, 0)->AnimateFocus(4, 500);
                else
                    ItemToBase(m_432, 0)->AnimateFocus(animatetime, intervaltime);
            } else {
                m_436 = item;
                if (m_436->rtti() == 0xc50)
                    ItemToBase(m_436, 0)->AnimateFocus(4, 500);
                else
                    ItemToBase(m_436, 0)->AnimateFocus(animatetime, intervaltime);
                break;
            }
        }
    }
    if (!m_436)
        return;
    if (m_432 == m_436) {
        QMessageBox::warning(0, QObject::tr("信息"), QObject::tr("选择了同一物体。"));
        m_436 = 0;
        return;
    }
    QCanvasItemList items = m_52->allItems();
    QList<DMSIntersectPoint> objects;
    QString names = "";
    for (QCanvasItemList::Iterator it = items.begin(); it != items.end(); ++it) {
        if ((*it)->rtti() == 0xc70) {
            DMSIntersectPoint *object = (DMSIntersectPoint *)*it;
            if ((object->m_396 == ItemToBase(m_432, 0) && object->m_400 == ItemToBase(m_436, 0))
                || (object->m_396 == ItemToBase(m_436, 0) && object->m_400 == ItemToBase(m_432, 0))) {
                objects.append(object);
                QList<DMSPoint> points = object->m_364;
                for (int i = 0; i < (int)points.count(); i++) {
                    if (points.at(i)->dmsExist())
                        names += (names == "" ? "" : ",") + points.at(i)->dmsName();
                }
            }
        }
    }
    bool all = first != 0;
    if (objects.count()) {
        for (int i = 0; (uint)i < objects.count(); i++) {
            if (objects.at(i)->m_596 == 5) {
                QList<DMSPoint> points = objects.at(i)->m_364;
                for (int k = 0; (uint)k < points.count(); k++)
                    points.at(k)->AnimateFocus(2, 200);
                m_432 = 0;
                m_436 = 0;
                return;
            } else if (!all) {
                DMSPoint *point = objects.at(i)->m_364.at(0);
                if (QPoint(dmsPix(point->m_368) - pt.x(), dmsPix(point->m_376) - pt.y()).manhattanLength() < 10) {
                    point->AnimateFocus(2, 200);
                    m_432 = 0;
                    m_436 = 0;
                    return;
                }
            }
        }
    }
    int kinds;
    if ((m_432->rtti() & 0xfff0) == 0x410 || (m_432->rtti() & 0xfff0) == 0x440)
        kinds = 20;
    else if ((m_432->rtti() & 0xff00) == 0x500 && m_432->rtti() != 0x573)
        kinds = 10;
    else if (m_432->rtti() == 0xc50)
        kinds = 30;
    else
        kinds = 50;
    if ((m_436->rtti() & 0xfff0) == 0x410 || (m_436->rtti() & 0xfff0) == 0x440)
        kinds += 2;
    else if ((m_436->rtti() & 0xff00) == 0x500 && m_436->rtti() != 0x573)
        kinds += 1;
    else if (m_436->rtti() == 0xc50)
        kinds += 3;
    else
        kinds += 5;
    qDebug("5555555555555model=%d", kinds);
    DMSMessageBox::s_iIntersectType = kinds;
    switch (kinds) {
    case 11:
        MakePointByLineLine((DMSLine *)m_432, (DMSLine *)m_436);
        break;
    case 12:
        MakePointByLineCircle((DMSLine *)m_432, (DMSCircle *)m_436, all, pt);
        break;
    case 13:
        MakePointByLineFunction((DMSLine *)m_432, (DMSFunction *)m_436, all, pt);
        break;
    case 15:
        MakePointByLineConic((DMSLine *)m_432, ItemToBase(m_436, 0), all, pt);
        break;
    case 21:
        MakePointByLineCircle((DMSLine *)m_436, (DMSCircle *)m_432, all, pt);
        break;
    case 22:
        MakePointByCircleCircle((DMSCircle *)m_436, (DMSCircle *)m_432, all, pt);
        break;
    case 23:
        MakePointByCircleFunction((DMSCircle *)m_432, (DMSFunction *)m_436, all, pt);
        break;
    case 25:
        MakePointByCircleConic((DMSCircle *)m_432, ItemToBase(m_436, 0), all, pt);
        break;
    case 31:
        MakePointByLineFunction((DMSLine *)m_436, (DMSFunction *)m_432, all, pt);
        break;
    case 32:
        MakePointByCircleFunction((DMSCircle *)m_436, (DMSFunction *)m_432, all, pt);
        break;
    case 33:
        MakePointByFunctionFunction((DMSFunction *)m_432, (DMSFunction *)m_436, all, pt);
        break;
    case 35:
        MakePointByConicFunction(ItemToBase(m_436, 0), (DMSFunction *)m_432, all, pt);
        break;
    case 51:
        MakePointByLineConic((DMSLine *)m_436, ItemToBase(m_432, 0), all, pt);
        break;
    case 52:
        MakePointByCircleConic((DMSCircle *)m_436, ItemToBase(m_432, 0), all, pt);
        break;
    case 53:
        MakePointByConicFunction(ItemToBase(m_432, 0), (DMSFunction *)m_436, all, pt);
        break;
    case 55:
        MakePointByConicConic(ItemToBase(m_432, 0), ItemToBase(m_436, 0), all, pt);
        break;
    }
    m_432 = 0;
    m_436 = 0;
}

DMSPoint *DMSHandle::addfreePoint(QPoint pt)
{
    DMSPoint *point;
    QCanvasItem *item;
    QCanvasItemList list = m_52->collisions(SelectedRect);
    if (onpoint(pt)) {
        point = (DMSPoint *)onpoint(pt);
    } else if ((item = online(pt))) {
        DMSONPoint *onPoint = new DMSONPoint(m_52);
        onPoint->m_484 = false;
        onPoint->setVisible(true);
        onPoint->drawonpoint(pt.x(), pt.y(), item);
        onPoint->AnimateFocus(animatetime, intervaltime);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(onPoint);
        onPoint->setDmsNameStr(allotName(NamePoint));
        onPoint->setModified(true);
        point = onPoint;
    } else if ((item = oncircle(pt))) {
        DMSONPoint *onPoint = new DMSONPoint(m_52);
        onPoint->m_484 = false;
        onPoint->setVisible(true);
        onPoint->drawonpoint(pt.x(), pt.y(), oncircle(pt));
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(onPoint);
        onPoint->setDmsNameStr(allotName(NamePoint));
        ((DMSCircle *)item)->AnimateFocus(2, 500);
        point = onPoint;
    } else if ((item = onarc(pt))) {
        DMSONPoint *onPoint = new DMSONPoint(m_52);
        onPoint->m_484 = false;
        onPoint->setVisible(true);
        onPoint->drawonpoint(pt.x(), pt.y(), onarc(pt));
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(onPoint);
        onPoint->setDmsNameStr(allotName(NamePoint));
        ((DMSArc *)item)->AnimateFocus(4, 500);
        point = onPoint;
    } else if ((item = onfan(pt))) {
        DMSONPoint *onPoint = new DMSONPoint(m_52);
        onPoint->m_484 = false;
        onPoint->setVisible(true);
        onPoint->drawonpoint(pt.x(), pt.y(), onfan(pt));
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(onPoint);
        onPoint->setDmsNameStr(allotName(NamePoint));
        ((DMSFan *)item)->AnimateFocus(4, 500);
        point = onPoint;
    } else if (onEllipse(pt)) {
        DMSONPoint *onPoint = new DMSONPoint(m_52);
        onPoint->m_484 = false;
        onPoint->setVisible(true);
        onPoint->drawonpoint(pt.x(), pt.y(), onEllipse(pt));
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(onPoint);
        onPoint->setDmsNameStr(allotName(NamePoint));
        point = onPoint;
    } else if (onParabola(pt)) {
        DMSONPoint *onPoint = new DMSONPoint(m_52);
        onPoint->m_484 = false;
        onPoint->setVisible(true);
        onPoint->drawonpoint(pt.x(), pt.y(), onParabola(pt));
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(onPoint);
        onPoint->setDmsNameStr(allotName(NamePoint));
        point = onPoint;
    } else if (onHyperbola(pt)) {
        DMSONPoint *onPoint = new DMSONPoint(m_52);
        onPoint->m_484 = false;
        onPoint->setVisible(true);
        onPoint->drawonpoint(pt.x(), pt.y(), onHyperbola(pt));
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(onPoint);
        onPoint->setDmsNameStr(allotName(NamePoint));
        point = onPoint;
    } else if (onFiveConic(pt)) {
        DMSONPoint *onPoint = new DMSONPoint(m_52);
        onPoint->m_484 = false;
        onPoint->setVisible(true);
        onPoint->drawonpoint(pt.x(), pt.y(), onFiveConic(pt));
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(onPoint);
        onPoint->setDmsNameStr(allotName(NamePoint));
        point = onPoint;
    } else if (onFunctionConic(pt)) {
        DMSONPoint *onPoint = new DMSONPoint(m_52);
        onPoint->m_484 = false;
        onPoint->setVisible(true);
        onPoint->drawonpoint(pt.x(), pt.y(), onFunctionConic(pt));
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(onPoint);
        onPoint->setDmsNameStr(allotName(NamePoint));
        point = onPoint;
    } else if (onFunction(pt)) {
        DMSONPoint *onPoint = new DMSONPoint(m_52);
        onPoint->m_484 = false;
        onPoint->setVisible(true);
        onPoint->drawonpoint(pt.x(), pt.y(), onFunction(pt));
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(onPoint);
        onPoint->setDmsNameStr(allotName(NamePoint));
        point = onPoint;
    } else if (onFunctionReal(pt)) {
        DMSONPoint *onPoint = new DMSONPoint(m_52);
        onPoint->m_484 = false;
        onPoint->setVisible(true);
        onPoint->drawonpoint(pt.x(), pt.y(), onFunctionReal(pt));
        m_pDMSObjectList->addToList(onPoint);
        onPoint->setDmsNameStr(allotName(NamePoint));
        point = onPoint;
    } else {
        point = new DMSPoint(m_52);
        if (isIntegerPoint == 1)
            point->m_484 = true;
        point->setDmsHide(true);
        point->setZ(0);
        point->setXY(pt.x(), pt.y(), true);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(point);
        point->setDmsNameStr(allotName(NamePoint));
        point->AnimateFocus(animatetime, 100);
    }
    return point;
}

DMSPoint *DMSHandle::selectpoint(QPoint pt)
{
    if (onpoint(pt))
        m_84 = (DMSPoint *)onpoint(pt);
    else
        m_84 = addfreePoint(pt);
    m_84->AnimateFocus(animatetime, 100);
    return (DMSPoint *)m_84;
}

void DMSHandle::addRatioLine(QPoint pt)
{
    if (m_40 == 0) {
        clearSelList();
        DMSLine *line = (DMSLine *)online(pt);
        if (!line) {
            QMessageBox::warning(0, QObject::tr("警告"), QObject::tr("请先选择直线!!"));
            return;
        }
        m_512.append(line);
        m_40++;
    } else {
        DMSPoint *point = selectpoint(pt);
        point->AnimateFocus(animatetime, intervaltime);
        m_512.append(point);
        m_40++;
    }
    if (m_512.count() == 4) {
        if (!testRatioLine(m_512)) {
            QMessageBox::warning(0, QObject::tr("警告"), QObject::tr("线段比例必须具备:线和此线上面的\n三个点,点依次为:P,P1,P2,比例是\nP1P2"));
        } else {
            DMSLineRatio *ratio = new DMSLineRatio(m_52);
            ratio->setLine((DMSLine *)m_512.at(0));
            ratio->setRootPoint((DMSPoint *)m_512.at(1));
            ratio->setPointP1((DMSPoint *)m_512.at(2));
            ratio->setPointP2((DMSPoint *)m_512.at(3));
            ratio->drawLineRatio();
            ratio->setDmsHide(true);
            ratio->setDmsHideName(false);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(ratio);
            allotmeasureTextPos();
            ratio->m_432 = true;
            ratio->setXY(m_dmeasureTextx, m_dmeasureTexty);
            variablelist.append(ratio);
            clearSelList();
        }
    }
}

int DMSHandle::selectdrawpoint(QPoint pt)
{
    DMSPoint *point = selectpoint(pt);
    for (int i = 0; i < (int)m_512.count(); i++) {
        DMSBaseAttribute *p = m_512.at(i);
        if (p == point)
            return 0;
    }
    if (point)
        m_512.append(point);
    return 1;
}

void DMSHandle::addTrapezoidRA(QPoint pt)
{
    selectdrawpoint(pt);
    if (m_512.count() >= 3) {
        m_416 = new DMSTrapezoidRA(m_52);
        for (int i = 0; i < 3; i++)
            m_416->BindPoint((DMSPoint *)m_512.at(i), -1);
        m_416->BindPoint(addUnMovePoint(0, QPoint(0, 0), true), -1);
        m_416->setDmsNameStr(allotName((NameType)6));
        m_416->ShowMe();
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_416);
        m_416 = 0;
        m_512.clear();
    }
    if (m_52)
        m_52->update();
}

void DMSHandle::addTrapezoidIS(QPoint pt)
{
    selectdrawpoint(pt);
    if (m_512.count() >= 3) {
        m_416 = new DMSTrapezoidIS(m_52);
        for (int i = 0; i < 3; i++)
            m_416->BindPoint((DMSPoint *)m_512.at(i), -1);
        m_416->BindPoint(addUnMovePoint(0, QPoint(0, 0), true), -1);
        m_416->setDmsNameStr(allotName((NameType)6));
        m_416->ShowMe();
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_416);
        m_416 = 0;
        m_512.clear();
    }
    if (m_52)
        m_52->update();
}

void DMSHandle::addTrapezoid(QPoint pt)
{
    selectdrawpoint(pt);
    if (m_512.count() >= 3) {
        DMSInput::result = "2";
        QString value = "2";
        DMSInput *input = new DMSInput(QObject::tr("底边和顶边的比例："), value, m_pMainWin);
        input->m_212->setMaxLength(4);
        bool ok = false;
        do {
            input->exec(0);
            if (DMSInput::result.toDouble(&ok) > 0 && DMSInput::result.toDouble(&ok) < 1000)
                value = DMSInput::result;
            else
                ok = false;
            if (ok && iRecordFlag == 1) {
                DMSRecordItem *item = new DMSRecordItem(6, "DMSInput");
                item->m_8.push_back("Trapezoid");
                item->m_8.push_back(QString(value));
                m_pRecordObj->addCurrOperObj(item);
            }
            if (!ok) {
                QMessageBox::warning(0, QString(QObject::tr("注意")), QObject::tr("请输入0.01~999或使用默认值。"));
                DMSInput::result = value;
            }
        } while (!ok);
        if (DMSInput::result.toDouble() == 1)
            QMessageBox::information(0, QObject::tr("注意"), QObject::tr("两边比例为1:1,\n所得图形为平行四边形。"));
        if (DMSInput::result.toDouble() == 0)
            QMessageBox::information(0, QObject::tr("注意"), QObject::tr("两边比例为0,\n所得图形退化为三角形。"));
        DMSTrapezoid *trapezoid = new DMSTrapezoid(m_52);
        m_416 = trapezoid;
        trapezoid->m_472 = value.toDouble();
        for (int i = 0; i < 3; i++)
            m_416->BindPoint((DMSPoint *)m_512.at(i), -1);
        DMSPoint *point = addUnMovePoint(0, QPoint(0, 0), true);
        m_416->BindPoint(point, -1);
        if (DMSInput::result.toDouble() == 0) {
            point->setDmsHideName(false);
            point->setDmsHide(false);
        }
        m_416->setDmsNameStr(allotName((NameType)6));
        m_416->ShowMe();
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_416);
        m_416 = 0;
        m_512.clear();
        delete input;
    }
    if (m_52)
        m_52->update();
}

void DMSHandle::addRectangle(QPoint pt)
{
    selectdrawpoint(pt);
    if (m_512.count() >= 2) {
        QString value = "2";
        DMSInput::result = value;
        DMSInput *input = new DMSInput(QObject::tr("请输入长宽比例："), DMSInput::result, m_pMainWin);
        input->m_212->setMaxLength(4);
        bool ok = false;
        do {
            input->exec(0);
            if (DMSInput::result.toDouble(&ok) > 0 && DMSInput::result.toDouble(&ok) < 1000)
                value = DMSInput::result;
            else
                ok = false;
            if (ok && iRecordFlag == 1) {
                DMSRecordItem *item = new DMSRecordItem(6, "DMSInput");
                item->m_8.push_back("Rectangle");
                item->m_8.push_back(QString(value));
                m_pRecordObj->addCurrOperObj(item);
            }
            if (!ok) {
                QMessageBox::warning(0, QString(QObject::tr("注意")), QObject::tr("请输入0.01~999或使用默认值。"));
                DMSInput::result = value;
            }
        } while (!ok);
        DMSRectangle *rectangle = new DMSRectangle(m_52);
        m_416 = rectangle;
        rectangle->setRate(value.toDouble());
        for (int i = 0; i < 2; i++)
            m_416->BindPoint((DMSPoint *)m_512.at(i), -1);
        m_416->BindPoint(addUnMovePoint(0, QPoint(0, 0), true), -1);
        m_416->BindPoint(addUnMovePoint(0, QPoint(0, 0), true), -1);
        m_416->setDmsNameStr(allotName((NameType)6));
        m_416->ShowMe();
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_416);
        m_416 = 0;
        m_512.clear();
        delete input;
    }
    if (m_52)
        m_52->update();
}

void DMSHandle::addSquare(QPoint pt)
{
    selectdrawpoint(pt);
    if (m_512.count() >= 2) {
        m_416 = new DMSSquare(m_52);
        for (int i = 0; i < 2; i++)
            m_416->BindPoint((DMSPoint *)m_512.at(i), -1);
        m_416->BindPoint(addUnMovePoint(0, QPoint(0, 0), true), -1);
        m_416->BindPoint(addUnMovePoint(0, QPoint(0, 0), true), -1);
        m_416->setDmsNameStr(allotName((NameType)6));
        m_416->ShowMe();
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_416);
        m_416 = 0;
        m_512.clear();
    }
    if (m_52)
        m_52->update();
}

void DMSHandle::addParallelogram(QPoint pt)
{
    selectdrawpoint(pt);
    if (m_512.count() >= 3) {
        m_416 = new DMSParallelogram(m_52);
        for (int i = 0; i < 3; i++)
            m_416->BindPoint((DMSPoint *)m_512.at(i), -1);
        m_416->BindPoint(addUnMovePoint(0, QPoint(0, 0), true), -1);
        m_416->setDmsNameStr(allotName((NameType)6));
        m_416->ShowMe();
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_416);
        m_416 = 0;
        m_512.clear();
    }
    if (m_52)
        m_52->update();
}

void DMSHandle::add4P(QPoint pt)
{
    selectdrawpoint(pt);
    // The vendor's 43: it never happens, the polygon is not made this way. Not corrected.
    if (m_512.count() >= 43) {
        m_416 = new DMS4P(m_52);
        for (int i = 0; i < 4; i++)
            m_416->BindPoint((DMSPoint *)m_512.at(i), -1);
        m_416->ShowMe();
        m_416 = 0;
        m_512.clear();
    }
    if (m_52)
        m_52->update();
}

void DMSHandle::addradiusfan(QPoint pt)
{
    if (m_40 == 0) {
        clearSelList();
        if (selectdrawpoint(pt))
            m_40++;
    } else if (m_40 == 1) {
        if (selectdrawpoint(pt))
            m_40++;
    } else if (m_40 == 2) {
        if (selectdrawpoint(pt))
            m_40 = 0;
    }
    if (m_512.count() == 3) {
        m_188 = new DMSRadiusFan(m_52);
        m_188->setCenter((DMSPoint *)m_512.at(0));
        m_188->setStartArc((DMSPoint *)m_512.at(1));
        m_188->setEndArc((DMSPoint *)m_512.at(2));
        m_188->setVisible(true);
        m_40 = 0;
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_188);
        clearSelList();
    }
}

void DMSHandle::addradiusarc(QPoint pt)
{
    if (m_40 == 0) {
        clearSelList();
        if (selectdrawpoint(pt))
            m_40++;
    } else if (m_40 == 1) {
        if (selectdrawpoint(pt))
            m_40++;
    } else if (m_40 == 2) {
        if (selectdrawpoint(pt))
            m_40 = 0;
    }
    if (m_512.count() == 3) {
        m_176 = new DMSRadiusArc(m_52);
        m_176->setCenter((DMSPoint *)m_512.at(0));
        m_176->setFirstPoint((DMSPoint *)m_512.at(1));
        m_176->setSecondPoint((DMSPoint *)m_512.at(2));
        ((DMSPoint *)m_512.at(1))->SetFocus(true);
        m_176->setVisible(true);
        m_40 = 0;
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_176);
        clearSelList();
    }
}

void DMSHandle::addthreefan(QPoint pt, double x, double y)
{
    if (m_40 == 0) {
        clearSelList();
        if (selectdrawpoint(pt))
            m_40++;
    } else if (m_40 == 1) {
        if (selectdrawpoint(pt))
            m_40++;
    } else if (m_40 == 2) {
        if (selectdrawpoint(pt))
            m_40 = 0;
    }
    if (m_512.count() == 3) {
        DMSThreeFan *fan = new DMSThreeFan(m_52);
        fan->setFirstPoint((DMSPoint *)m_512.at(0));
        fan->setSecondPoint((DMSPoint *)m_512.at(1));
        fan->setThirdPoint((DMSPoint *)m_512.at(2));
        fan->setVisible(true);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(fan);
        fan->setDmsNameStr(allotName((NameType)3));
        clearSelList();
    }
}

void DMSHandle::addarcpress(QPoint pt, double x, double y)
{
    if (m_40 == 0) {
        clearSelList();
        if (selectdrawpoint(pt))
            m_40++;
    } else if (m_40 == 1) {
        if (selectdrawpoint(pt))
            m_40 = 0;
    }
    if (m_512.count() == 2) {
        DMSDiameterArc *arc = new DMSDiameterArc(m_52);
        arc->setFirstPoint((DMSPoint *)m_512.at(0));
        arc->setSecondPoint((DMSPoint *)m_512.at(1));
        arc->setVisible(true);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(arc);
        arc->setDmsNameStr(allotName((NameType)3));
        clearSelList();
    }
}

void DMSHandle::addthreeBow(QPoint pt, double x, double y)
{
    if (m_40 == 0) {
        clearSelList();
        if (selectdrawpoint(pt))
            m_40++;
    } else if (m_40 == 1) {
        if (selectdrawpoint(pt))
            m_40++;
    } else if (m_40 == 2) {
        if (selectdrawpoint(pt))
            m_40 = 0;
    }
    if (m_512.count() == 3) {
        DMSThreePointsBow *bow = new DMSThreePointsBow(m_52);
        bow->setFirstPoint((DMSPoint *)m_512.at(0));
        bow->setSecondPoint((DMSPoint *)m_512.at(1));
        bow->setThirdPoint((DMSPoint *)m_512.at(2));
        bow->setVisible(true);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(bow);
        bow->setBowName();
        bow->drawBow();
        bow->setDmsHideName(false);
        clearSelList();
    }
}

void DMSHandle::addthreearc(QPoint pt, double x, double y)
{
    if (m_40 == 0) {
        clearSelList();
        if (selectdrawpoint(pt))
            m_40++;
    } else if (m_40 == 1) {
        if (selectdrawpoint(pt))
            m_40++;
    } else if (m_40 == 2) {
        if (selectdrawpoint(pt))
            m_40 = 0;
    }
    if (m_512.count() == 3) {
        DMSThreeArc *arc = new DMSThreeArc(m_52);
        arc->setFirstPoint((DMSPoint *)m_512.at(0));
        arc->setMiddlePoint((DMSPoint *)m_512.at(1));
        arc->setSecondPoint((DMSPoint *)m_512.at(2));
        arc->setVisible(true);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(arc);
        arc->setArcName();
        arc->setDmsHideName(false);
        clearSelList();
    }
}

void DMSHandle::addthreecircle(QPoint pt, double x, double y)
{
    if (m_40 == 0) {
        clearSelList();
        if (selectdrawpoint(pt))
            m_40++;
    } else if (m_40 == 1) {
        selectdrawpoint(pt);
        m_40++;
    } else if (m_40 == 2) {
        if (selectdrawpoint(pt))
            m_40 = 0;
    }
    if (m_512.count() == 3) {
        m_164 = new DMSThreeCircle(m_52);
        m_164->setFirstPoint((DMSPoint *)m_512.at(0));
        m_164->setSecondPoint((DMSPoint *)m_512.at(1));
        m_164->setThirdPoint((DMSPoint *)m_512.at(2));
        m_164->setDmsHide(true);
        m_40 = 0;
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_164);
        clearSelList();
    }
}

void DMSHandle::addvectorpress(QPoint pt, double x, double y)
{
    if (m_40 == 0) {
        clearSelList();
        if (selectdrawpoint(pt))
            m_40 = 1;
    } else if (m_40 == 1) {
        if (selectdrawpoint(pt))
            m_40 = 0;
    }
    if (m_512.count() == 2) {
        m_112 = new DMSVector(m_52);
        m_112->setStartPoint((DMSPoint *)m_512.at(0));
        m_112->setEndPoint((DMSPoint *)m_512.at(1));
        m_112->setVisible(true);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_112);
        m_112->setDmsNameStr(allotName(NameVector));
    }
}

void DMSHandle::selectPointAndLine(int kind, int mask, QPoint pt)
{
    if (m_40 == 0) {
        clearSelList();
        QCanvasItem *item = online(pt);
        if (item && (item->rtti() & mask) == kind) {
            DMSLine *line = (DMSLine *)item;
            line->SetFocus(true);
            m_512.append(line);
            m_40 = 1;
        } else {
            DMSPoint *point = (DMSPoint *)onpoint(pt);
            if (!point)
                point = selectpoint(pt);
            point->SetFocus(true);
            m_512.append(point);
            m_40 = 1;
        }
    } else if (m_40 == 1) {
        if ((m_512.at(0)->getRTTI() & 0xff00) == 0x300) {
            DMSLine *line = (DMSLine *)online(pt);
            if (line && (line->rtti() & mask) == kind) {
                m_512.append(line);
                line->SetFocus(true);
                m_40 = 0;
            }
        } else if ((m_512.at(0)->getRTTI() & mask) == kind) {
            DMSPoint *point = (DMSPoint *)onpoint(pt);
            if (!point)
                point = selectpoint(pt);
            m_512.append(point);
            point->SetFocus(true);
            m_40 = 0;
        }
    }
}

void DMSHandle::addparallelSegment(QPoint pt, double x, double y)
{
    selectPointAndLine(0x530, 0xfff0, pt);
    if (m_512.count() == 2) {
        DMSParallelSegment *line = new DMSParallelSegment(m_52);
        SetTwolineItem(line);
        line->setVisible(true);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(line);
        line->setDmsNameStr(allotName((NameType)1));
        line->m_488 = allotName(NamePoint);
        clearSelList();
    }
}

void DMSHandle::addperpendicularSegment(QPoint pt, double x, double y)
{
    selectPointAndLine(0x500, 0xff00, pt);
    if (m_512.count() == 2) {
        DMSPerSegment *line = new DMSPerSegment(m_52);
        SetTwolineItem(line);
        line->setVisible(true);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(line);
        line->setDmsNameStr(allotName((NameType)1));
        line->m_488 = allotName(NamePoint);
        clearSelList();
    }
}

void DMSHandle::addperpendicularLine(QPoint pt, double x, double y)
{
    selectPointAndLine(0x500, 0xff00, pt);
    if (m_512.count() == 2) {
        DMSPerpendicularLine *line = new DMSPerpendicularLine(m_52);
        SetTwolineItem(line);
        line->setVisible(true);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(line);
        line->setDmsNameStr(allotName((NameType)1));
        clearSelList();
    }
}

void DMSHandle::addparallelline(QPoint pt, double x, double y)
{
    selectPointAndLine(0x500, 0xff00, pt);
    if (m_512.count() == 2) {
        DMSParallelLine *line = new DMSParallelLine(m_52);
        SetTwolineItem(line);
        line->setVisible(true);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(line);
        line->setDmsNameStr(allotName((NameType)1));
        clearSelList();
    }
}

void DMSHandle::addAngleNBisector(QPoint pt)
{
    DMSPoint *point = selectpoint(pt);
    point->AnimateFocus(animatetime, intervaltime);
    if (m_40 == 0) {
        clearSelList();
        m_512.append(point);
        m_40++;
    } else {
        m_512.append(point);
        m_40++;
    }
    if (m_512.count() == 3) {
        DMSSetSegmentLengthDlg *dialog = new DMSSetSegmentLengthDlg(m_pMainWin);
        dialog->setCaption(QObject::tr("设置N等分角"));
        QString label = QObject::tr("请输入N值:");
        dialog->setDispInfoLabel(label);
        dialog->setLineEditDefault(3);
        while (1) {
            dialog->setFixedSize(QSize(dialog->width(), dialog->height()));
            if (dialog->exec(0) == 1) {
                int number = dialog->m_240;
                if (!(number >= 2 && number <= 20)) {
                    QMessageBox::information(0, QObject::tr("警告"), QObject::tr("输入不合法!!!请输入[2，20]\n范围的整数!!!"));
                } else {
                    delete dialog;
                    if (number > 1) {
                        if (iRecordFlag == 1) {
                            DMSRecordItem *item = new DMSRecordItem(6, "DMSSetSegmentLengthDlg");
                            item->m_8.push_back("AngleNBisector");
                            item->m_8.push_back(QString::number(number));
                            m_pRecordObj->addCurrOperObj(item);
                        }
                        m_216 = new DMSBisectorAngle(m_52);
                        m_216->setPoint1((DMSPoint *)m_512.at(0));
                        m_216->setPoint2((DMSPoint *)m_512.at(1));
                        m_216->setPoint3((DMSPoint *)m_512.at(2));
                        m_216->setBisectorNumber(number);
                        m_216->setDmsNameStr(allotName(NameAngle));
                        m_216->setDmsHideName(false);
                        m_216->setDmsHide(true);
                        m_216->setAangle();
                        if (m_pDMSObjectList)
                            m_pDMSObjectList->addToList(m_216);
                    }
                    break;
                }
            } else {
                delete dialog;
                break;
            }
        }
        m_40 = 0;
        clearSelList();
    }
}

void DMSHandle::addAngleBisector(QPoint pt)
{
    DMSPoint *point = selectpoint(pt);
    point->AnimateFocus(animatetime, intervaltime);
    if (m_40 == 0) {
        clearSelList();
        m_512.append(point);
        m_40++;
    } else {
        m_512.append(point);
        m_40++;
    }
    if (m_512.count() == 3) {
        m_216 = new DMSBisectorAngle(m_52);
        m_216->setPoint1((DMSPoint *)m_512.at(0));
        m_216->setPoint2((DMSPoint *)m_512.at(1));
        m_216->setPoint3((DMSPoint *)m_512.at(2));
        m_216->setBisectorNumber(2);
        m_216->setDmsNameStr(allotName(NameAngle));
        m_216->setDmsHideName(false);
        m_216->setDmsHide(true);
        m_216->setAangle();
        m_40 = 0;
        clearSelList();
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_216);
    }
}

void DMSHandle::addTwoPointConstAngle(QPoint pt)
{
    DMSPoint *point = selectpoint(pt);
    if (m_40 == 0) {
        clearSelList();
        m_512.append(point);
        m_40++;
    } else {
        m_512.append(point);
        m_40++;
    }
    if (m_512.count() == 2) {
        DMSDialog *dialog = new DMSDialog(0, m_pMainWin);
        dialog->setCaption(QObject::tr("设置角度"));
        if (dialog->exec(0) == 1) {
            if (iRecordFlag == 1) {
                DMSRecordItem *item = new DMSRecordItem(6, "DMSDialog");
                item->m_8.push_back("TwoPointConstAngle");
                item->m_8.push_back(dialog->getValueVal());
                m_pRecordObj->addCurrOperObj(item);
            }
            m_208 = new DMSTwoPointConstAngle(m_52);
            m_208->m_432 = dialog->m_412 == 2;
            m_208->setPoint1((DMSPoint *)m_512.at(0));
            m_208->setDmsNameStr(allotName(NameAngle));
            m_208->setPoint2((DMSPoint *)m_512.at(1));
            m_208->setConstAngle(dialog->getValueVal());
            m_208->setAangle();
            m_208->show();
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_208);
            m_452 = new DMSCalculate(m_52);
            m_452->m_408 = dialog->m_412 == 2;
            m_452->setvariablename(m_208->dmsName());
            m_452->setQitem(m_208);
            m_452->setvariableexp(dialog->getValueVal());
            m_452->setAngleLabel(1);
            m_452->compute();
            m_452->setDmsHide(true);
            m_452->setDmsNameStr(allotName(NameCalculate));
            m_452->setDmsHideName(false);
            variablelist.append(m_452);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_452);
            allotmeasureTextPos();
            m_452->m_432 = true;
            m_452->setXY(m_dmeasureTextx, m_dmeasureTexty);
            if (m_52)
                m_52->update();
        }
        delete dialog;
        m_40 = 0;
        clearSelList();
    }
}

void DMSHandle::addThreePointAngle(QPoint pt)
{
    DMSPoint *point = selectpoint(pt);
    if (m_40 == 0) {
        clearSelList();
        m_512.append(point);
        m_40++;
    } else {
        m_512.append(point);
        m_40++;
    }
    if (m_512.count() == 3) {
        m_204 = new DMSThreePointAngle(m_52);
        m_204->setPoint1((DMSPoint *)m_512.at(0));
        m_204->setPoint2((DMSPoint *)m_512.at(1));
        m_204->setPoint3((DMSPoint *)m_512.at(2));
        m_204->setDmsNameStr(allotName(NameAngle));
        m_204->setDmsHide(true);
        m_204->setAangle();
        m_40 = 0;
        clearSelList();
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_204);
    }
}

void DMSHandle::addMeasureMentAcuteAngle(QPoint pt)
{
    DMSPoint *point = selectpoint(pt);
    if (m_40 == 0) {
        clearSelList();
        m_512.append(point);
        m_40++;
    } else {
        m_512.append(point);
        m_40++;
    }
    if (m_512.count() == 3) {
        m_200 = new DMSMeasureMentAcuteAngle(m_52);
        m_200->setPoint1((DMSPoint *)m_512.at(0));
        m_200->setPoint2((DMSPoint *)m_512.at(1));
        m_200->setPoint3((DMSPoint *)m_512.at(2));
        m_200->setDmsNameStr(allotName(NameAngle));
        m_200->setDmsHideName(true);
        m_200->setAangle();
        m_200->show();
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_200);
        m_40 = 0;
        clearSelList();
    }
}

void DMSHandle::addMeasureMentAngle(QPoint pt)
{
    DMSPoint *point = selectpoint(pt);
    if (m_40 == 0) {
        clearSelList();
        m_512.append(point);
        m_40++;
    } else {
        m_512.append(point);
        m_40++;
    }
    if (m_512.count() == 3) {
        m_196 = new DMSMeasureMentAngle(m_52);
        m_196->setPoint1((DMSPoint *)m_512.at(0));
        m_196->setPoint2((DMSPoint *)m_512.at(1));
        m_196->setPoint3((DMSPoint *)m_512.at(2));
        m_196->setDmsNameStr(allotName(NameAngle));
        m_196->setAangle();
        m_196->show();
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_196);
        m_40 = 0;
        clearSelList();
    }
}

void DMSHandle::addThreePointHyperbola(QPoint pt)
{
    DMSPoint *point = selectpoint(pt);
    if (m_40 == 0) {
        clearSelList();
        m_512.append(point);
        m_40++;
    } else {
        m_512.append(point);
        m_40++;
    }
    if (m_512.count() == 3) {
        m_244 = new DMSHyperbolaFocusOnPoint(m_52);
        m_244->setPoint1((DMSPoint *)m_512.at(0));
        m_244->setPoint2((DMSPoint *)m_512.at(1));
        m_244->setPoint3((DMSPoint *)m_512.at(2));
        m_244->setDmsHide(true);
        m_244->setDmsNameStr(allotName((NameType)4));
        m_244->drawHyperbola();
        m_40 = 0;
        clearSelList();
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_244);
    }
}

void DMSHandle::addFocusAndOnLineParabola(QPoint pt)
{
    DMSPoint *point = selectpoint(pt);
    if (m_40 == 0) {
        clearSelList();
        m_512.append(point);
        m_40++;
    } else {
        m_512.append(point);
        m_40++;
    }
    if (m_512.count() == 3) {
        m_240 = new DMSParabolaFocusOnLinePoint(m_52);
        m_240->setPoint1((DMSPoint *)m_512.at(0));
        m_240->setPoint2((DMSPoint *)m_512.at(1));
        m_240->setPoint3((DMSPoint *)m_512.at(2));
        m_240->setDmsNameStr(allotName((NameType)4));
        m_240->setDmsHide(true);
        m_240->drawParabola();
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_240);
        m_40 = 0;
        clearSelList();
    }
}

void DMSHandle::addFocusAndLineParabola(QPoint pt)
{
    DMSPoint *point;
    DMSLine *line = (DMSLine *)online(pt);
    bool isLine;
    if (line) {
        isLine = true;
    } else {
        point = selectpoint(pt);
        isLine = false;
    }
    if (m_40 == 0) {
        clearSelList();
        if (isLine)
            m_512.append(line);
        else
            m_512.append(point);
        m_40++;
    } else {
        int kind = m_512.at(0)->getRTTI() & 0xff00;
        if (kind == 0x500) {
            if (isLine) {
                point = selectpoint(pt);
                if (!point)
                    return;
            }
            m_236 = new DMSParabolaFocusLine(m_52);
            m_236->setLine((DMSLine *)m_512.at(0));
            m_236->setPoint(point);
            m_236->setDmsNameStr(allotName((NameType)4));
            m_236->setDmsHide(true);
            m_236->drawParabola();
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_236);
            m_40 = 0;
            clearSelList();
        } else if (kind == 0x300) {
            if (!isLine)
                return;
            m_236 = new DMSParabolaFocusLine(m_52);
            m_236->setLine(line);
            m_236->setPoint((DMSPoint *)m_512.at(0));
            m_236->setDmsNameStr(allotName((NameType)4));
            m_236->setDmsHide(true);
            m_236->drawParabola();
            m_40 = 0;
            clearSelList();
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_236);
        }
    }
}

void DMSHandle::addFocusAndOnElliplse(QPoint pt)
{
    DMSPoint *point = selectpoint(pt);
    if (m_40 == 0) {
        clearSelList();
        m_512.append(point);
        m_40++;
    } else {
        m_512.append(point);
        m_40++;
    }
    if (m_512.count() == 3) {
        m_228 = new DMSEllipseThreePoint(m_52);
        m_228->m_1880 = (DMSPoint *)m_512.at(0);
        m_228->m_1884 = (DMSPoint *)m_512.at(1);
        m_228->setPoint3((DMSPoint *)m_512.at(2));
        m_228->setDmsNameStr(allotName((NameType)4));
        m_228->setDmsHide(true);
        m_228->drawEllipse();
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_228);
        m_40 = 0;
        clearSelList();
    }
}

void DMSHandle::addFiveConic(QPoint pt, double x, double y)
{
    DMSPoint *point = selectpoint(pt);
    if (m_40 == 0) {
        clearSelList();
        m_512.append(point);
        m_40++;
    } else {
        m_512.append(point);
        m_40++;
    }
    if (m_512.count() == 5) {
        m_192 = new DMSFiveConic(m_52);
        m_192->addPoint((DMSPoint *)m_512.at(0));
        m_192->addPoint((DMSPoint *)m_512.at(1));
        m_192->addPoint((DMSPoint *)m_512.at(2));
        m_192->addPoint((DMSPoint *)m_512.at(3));
        m_192->addPoint((DMSPoint *)m_512.at(4));
        m_192->setDmsNameStr(allotName((NameType)4));
        m_192->setDmsHide(true);
        m_192->drawFiveConic();
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_192);
        m_40 = 0;
        clearSelList();
    }
}

void DMSHandle::DrawItemByStruct(tag_CDMSPOINT point)
{
    selectpoint(QPoint(dmsPix(point.x), dmsPix(point.y)));
}

void DMSHandle::addregion(QPoint pt)
{
    if (m_40 == 0) {
        if (onpoint(pt)) {
            m_456 = new DMSRegion(m_52);
            m_456->setDmsFillColor(s_dmsColors[m_72 % 10]);
            m_72++;
            m_456->addPoint((DMSPoint *)onpoint(pt));
            m_56 = pt.x();
            m_60 = pt.y();
            m_40++;
        }
    } else if (onpoint(pt)) {
        if (issame(m_56, m_60, selectpoint(pt))) {
            m_40 = 0;
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_456);
            m_460 = m_456;
            m_456->setRegionName();
            m_456->setDmsHideName(false);
        } else {
            m_456->addPoint((DMSPoint *)onpoint(pt));
            m_456->setVisible(true);
            m_456->drawregion();
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_456);
            m_40++;
            if (m_40 >= 3) {
                if (m_pDMSObjectList)
                    m_pDMSObjectList->addToList(m_456);
                m_460 = m_456;
                m_456->setRegionName();
                m_456->setDmsHideName(false);
            }
        }
    }
}

void DMSHandle::addpolygon(QPoint pt)
{
    if (m_40 == 0) {
        m_136 = new DMSPolygon(m_52);
        m_136->setVisible(false);
        m_136->addPoint(selectpoint(pt));
        m_56 = pt.x();
        m_60 = pt.y();
        m_40++;
    } else {
        DMSPoint *point = selectpoint(pt);
        if (!issame(m_56, m_60, point)) {
            m_136->addPoint(point);
            if (m_136->m_424 > 1) {
                if (m_pDMSObjectList)
                    m_pDMSObjectList->addToList(m_136);
                m_136->setVisible(true);
                m_136->drawpolygon();
                m_136->adjustEdgeLineID();
            }
            m_40++;
        } else if (m_136->m_424 > 2) {
            m_40 = 0;
            m_136->drawendedge();
            m_136->setDmsHideName(false);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_136);
            m_136->adjustEdgeLineID();
        }
    }
}

void DMSHandle::addtangentcircle(char type, QPoint pt)
{
    if (m_40 == 0) {
        clearSelList();
        DMSCircle *circle = (DMSCircle *)oncircle(pt);
        if (circle) {
            circle->AnimateFocus(animatetime, intervaltime);
            circle->SetFocus(true);
            m_40 = 1;
            m_512.append(circle);
        } else {
            DMSPoint *point = selectpoint(pt);
            if (point) {
                point->AnimateFocus(animatetime, intervaltime);
                point->SetFocus(true);
                m_40 = 1;
                m_512.append(point);
            }
        }
    } else if (m_40 == 1) {
        if ((m_512.at(0)->getThisPointer()->rtti() & 0xff00) == 0x300) {
            DMSCircle *circle = (DMSCircle *)oncircle(pt);
            if (circle) {
                circle->AnimateFocus(animatetime, intervaltime);
                m_512.append(circle);
                m_40 = 0;
            }
        } else {
            DMSPoint *point = selectpoint(pt);
            m_512.append(point);
            m_40 = 0;
        }
    }
    if (m_512.count() == 2) {
        DMSTangentCircle *circle = new DMSTangentCircle(m_52);
        if (type == 0 || type == 1 || type == 2)
            circle->setCircleType(type);
        for (int i = 0; i < 2; i++) {
            if ((m_512.at(i)->getThisPointer()->rtti() & 0xff00) == 0x300)
                circle->setRelPoint((DMSPoint *)m_512.at(i));
            else
                circle->setRelCircle((DMSCircle *)m_512.at(i));
        }
        circle->setVisible(true);
        m_40 = 0;
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(circle);
        circle->setDmsNameString();
        circle->setModified(true);
        clearSelList();
    }
}

void DMSHandle::addtangentline(QPoint pt)
{
    if (m_40 == 0) {
        clearSelList();
        DMSCircle *circle = (DMSCircle *)oncircle(pt);
        if (circle) {
            circle->AnimateFocus(animatetime, intervaltime);
            circle->SetFocus(true);
            m_40 = 1;
            m_512.append(circle);
            DMSMessageBox::s_iTangentLineType = 1;
        } else {
            DMSEllipse *ellipse = (DMSEllipse *)onEllipse(pt);
            if (ellipse) {
                ellipse->AnimateFocus(animatetime, intervaltime);
                ellipse->SetFocus(true);
                m_40 = 1;
                m_512.append(ellipse);
                DMSMessageBox::s_iTangentLineType = 2;
            } else {
                DMSParabola *parabola = (DMSParabola *)onParabola(pt);
                if (parabola) {
                    parabola->AnimateFocus(animatetime, intervaltime);
                    parabola->SetFocus(true);
                    m_40 = 1;
                    m_512.append(parabola);
                    DMSMessageBox::s_iTangentLineType = 2;
                } else {
                    DMSHyperbola *hyperbola = (DMSHyperbola *)onHyperbola(pt);
                    if (hyperbola) {
                        hyperbola->AnimateFocus(animatetime, intervaltime);
                        hyperbola->SetFocus(true);
                        m_40 = 1;
                        m_512.append(hyperbola);
                        DMSMessageBox::s_iTangentLineType = 2;
                    } else {
                        DMSFiveConic *conic = (DMSFiveConic *)onFiveConic(pt);
                        if (conic) {
                            conic->AnimateFocus(animatetime, intervaltime);
                            conic->SetFocus(true);
                            m_40 = 1;
                            m_512.append(conic);
                            DMSMessageBox::s_iTangentLineType = 2;
                        } else {
                            DMSFunction *function = (DMSFunction *)onFunction(pt);
                            if (function) {
                                function->AnimateFocus(animatetime, intervaltime);
                                function->SetFocus(true);
                                m_40 = 1;
                                m_512.append(function);
                                DMSMessageBox::s_iTangentLineType = 3;
                            } else {
                                DMSFunctionConic *functionConic = (DMSFunctionConic *)onFunctionConic(pt);
                                if (functionConic) {
                                    functionConic->AnimateFocus(animatetime, intervaltime);
                                    functionConic->SetFocus(true);
                                    m_40 = 1;
                                    m_512.append(functionConic);
                                    DMSMessageBox::s_iTangentLineType = 2;
                                } else {
                                    DMSPoint *point = selectpoint(pt);
                                    if (point) {
                                        point->SetFocus(true);
                                        m_40 = 1;
                                        m_512.append(point);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else if (m_40 == 1) {
        if ((m_512.at(0)->getThisPointer()->rtti() & 0xff00) == 0x300) {
            DMSCircle *circle = (DMSCircle *)oncircle(pt);
            if (circle) {
                circle->AnimateFocus(animatetime, intervaltime);
                m_512.append(circle);
                m_40 = 0;
                DMSMessageBox::s_iTangentLineType = 1;
            } else {
                DMSEllipse *ellipse = (DMSEllipse *)onEllipse(pt);
                if (ellipse) {
                    ellipse->AnimateFocus(animatetime, intervaltime);
                    m_512.append(ellipse);
                    m_40 = 0;
                    DMSMessageBox::s_iTangentLineType = 2;
                } else {
                    DMSParabola *parabola = (DMSParabola *)onParabola(pt);
                    if (parabola) {
                        parabola->AnimateFocus(animatetime, intervaltime);
                        m_512.append(parabola);
                        m_40 = 0;
                        DMSMessageBox::s_iTangentLineType = 2;
                    } else {
                        DMSHyperbola *hyperbola = (DMSHyperbola *)onHyperbola(pt);
                        if (hyperbola) {
                            hyperbola->AnimateFocus(animatetime, intervaltime);
                            m_512.append(hyperbola);
                            m_40 = 0;
                            DMSMessageBox::s_iTangentLineType = 2;
                        } else {
                            DMSFiveConic *conic = (DMSFiveConic *)onFiveConic(pt);
                            if (conic) {
                                conic->AnimateFocus(animatetime, intervaltime);
                                m_512.append(conic);
                                m_40 = 0;
                                DMSMessageBox::s_iTangentLineType = 2;
                            } else {
                                DMSFunction *function = (DMSFunction *)onFunction(pt);
                                if (function) {
                                    function->AnimateFocus(animatetime, intervaltime);
                                    m_512.append(function);
                                    m_40 = 0;
                                    DMSMessageBox::s_iTangentLineType = 3;
                                } else {
                                    DMSFunctionConic *functionConic = (DMSFunctionConic *)onFunctionConic(pt);
                                    if (functionConic) {
                                        functionConic->AnimateFocus(animatetime, intervaltime);
                                        m_512.append(functionConic);
                                        m_40 = 0;
                                        DMSMessageBox::s_iTangentLineType = 2;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        } else {
            DMSPoint *point = selectpoint(pt);
            m_512.append(point);
            m_40 = 0;
        }
    }
    if (m_512.count() == 2) {
        DMSTangentLine *line = new DMSTangentLine(m_52);
        for (int i = 0; i < 2; i++) {
            if ((m_512.at(i)->getThisPointer()->rtti() & 0xff00) == 0x300)
                line->setRelPoint((DMSPoint *)m_512.at(i));
            else if ((m_512.at(i)->getThisPointer()->rtti() & 0xfff0) == 0x410 || (m_512.at(i)->getThisPointer()->rtti() & 0xfff0) == 0x440)
                line->setRelCircle((DMSCircle *)m_512.at(i));
            else if ((m_512.at(i)->getThisPointer()->rtti() & 0xfff0) == 0x620)
                line->setRelEllipse((DMSEllipse *)m_512.at(i));
            else if ((m_512.at(i)->getThisPointer()->rtti() & 0xfff0) == 0x640)
                line->setRelParabola((DMSParabola *)m_512.at(i));
            else if ((m_512.at(i)->getThisPointer()->rtti() & 0xfff0) == 0x630)
                line->setRelHyperbola((DMSHyperbola *)m_512.at(i));
            else if ((m_512.at(i)->getThisPointer()->rtti() & 0xfff0) == 0x610)
                line->setRelFiveConic((DMSFiveConic *)m_512.at(i));
            else if (m_512.at(i)->getThisPointer()->rtti() == 0xc50)
                line->setRelFunction((DMSFunction *)m_512.at(i));
            else if ((m_512.at(i)->getThisPointer()->rtti() & 0xfff0) == 0x650)
                line->setRelFunctionConic((DMSFunctionConic *)m_512.at(i));
        }
        line->setVisible(true);
        m_40 = 0;
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(line);
        line->setDmsNameStr(allotName((NameType)1));
        line->setModified(true);
        clearSelList();
    }
}

void DMSHandle::addcirclepress(QPoint pt, double x, double y)
{
    if (m_40 == 0) {
        clearSelList();
        DMSPoint *point = selectpoint(pt);
        if (point) {
            m_512.append(point);
            m_40++;
        }
    } else if (m_40 == 1) {
        DMSPoint *point = selectpoint(pt);
        if (point) {
            m_512.append(point);
            m_40 = 0;
        }
    }
    if (m_512.count() == 2) {
        DMSCircle *circle = 0;
        switch (m_80) {
        case 769: {
            circle = new DMSRadiusCircle(m_52);
            DMSRadiusCircle *radiusCircle = (DMSRadiusCircle *)circle;
            radiusCircle->setCenter((DMSPoint *)m_512.at(0));
            radiusCircle->setCirclePoint((DMSPoint *)m_512.at(1));
            break;
        }
        case 770: {
            circle = new DMSDiameterCircle(m_52);
            DMSDiameterCircle *diameterCircle = (DMSDiameterCircle *)circle;
            diameterCircle->setFirstPoint((DMSPoint *)m_512.at(0));
            diameterCircle->setSecondPoint((DMSPoint *)m_512.at(1));
            break;
        }
        }
        circle->setVisible(true);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(circle);
        clearSelList();
    }
}

void DMSHandle::addparallelvector(QPoint pt, double x, double y)
{
    if (m_40 == 0) {
        clearSelList();
        if (onpoint(pt)) {
            m_512.append((DMSPoint *)onpoint(pt));
            m_40 = 1;
        } else if (onvector(pt)) {
            m_512.append((DMSVector *)onvector(pt));
            m_40 = 1;
        }
    } else if (m_40 == 1) {
        if ((m_512.at(0)->getRTTI() & 0xff00) == 0x300) {
            if (onvector(pt)) {
                m_512.append((DMSVector *)onvector(pt));
                m_40 = 0;
            }
        } else if ((m_512.at(0)->getRTTI() & 0xfff0) == 0x520) {
            m_84 = selectpoint(pt);
            if (m_84) {
                m_512.append(m_84);
                m_40 = 0;
            }
        }
    }
    if (m_512.count() == 2) {
        m_124 = new DMSParallelVector(m_52);
        if ((m_512.at(0)->getRTTI() & 0xff00) == 0x300)
            m_124->setRelPoint((DMSPoint *)m_512.at(0));
        else
            m_124->setRelVector((DMSVector *)m_512.at(0));
        if ((m_512.at(1)->getRTTI() & 0xfff0) == 0x520)
            m_124->setRelVector((DMSVector *)m_512.at(1));
        else
            m_124->setRelPoint((DMSPoint *)m_512.at(1));
        m_124->setVisible(true);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_124);
        m_124->setDmsNameStr(allotName(NameVector));
        clearSelList();
    }
}

void DMSHandle::addraypress(QPoint pt, double x, double y)
{
    if (m_40 == 0) {
        clearSelList();
        DMSPoint *point = selectpoint(pt);
        if (point) {
            m_512.append(point);
            m_40 = 1;
        }
    } else if (m_40 == 1) {
        DMSPoint *point = selectpoint(pt);
        if (point) {
            if (m_512.at(0) == point)
                return;
            m_512.append(point);
            m_40 = 0;
        }
    }
    if (m_512.count() == 2) {
        m_104 = new DMSRay(m_52);
        m_104->setStartPoint((DMSPoint *)m_512.at(0));
        m_104->setEndPoint((DMSPoint *)m_512.at(1));
        m_104->setDmsHide(true);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_104);
        m_104->setDmsNameStr(allotName((NameType)1));
    }
}

void DMSHandle::addlinepress(QPoint pt)
{
    int first = m_40 == 0;
    if (first) {
        clearSelList();
        DMSPoint *point = selectpoint(pt);
        m_512.append(point);
        m_40 = 1;
    } else if (m_40 == 1) {
        DMSPoint *point = selectpoint(pt);
        if (point == m_512.at(0))
            return;
        m_512.append(point);
        m_40 = 0;
    }
    if (m_512.count() == 2) {
        DMSZLine *line = new DMSZLine(m_52);
        line->setStartPoint((DMSPoint *)m_512.at(0));
        line->setEndPoint((DMSPoint *)m_512.at(1));
        line->setVisible(true);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(line);
        line->setDmsNameStr(allotName((NameType)1));
    }
}

void DMSHandle::addsegmentpress(QPoint pt)
{
    if (m_40 == 0) {
        clearSelList();
        DMSPoint *point = selectpoint(pt);
        m_512.append(point);
        m_40 = 1;
    } else if (m_40 == 1) {
        DMSPoint *point = selectpoint(pt);
        if (m_512.at(0) == point)
            return;
        m_512.append(point);
        m_40 = 0;
    }
    if (m_512.count() != 2)
        return;
    DMSLine *line = new DMSLine(m_52);
    line->setStartPoint((DMSPoint *)m_512.at(0));
    line->setEndPoint((DMSPoint *)m_512.at(1));
    line->setVisible(true);
    if (m_pDMSObjectList)
        m_pDMSObjectList->addToList(line);
    line->setDmsNameStr(allotName((NameType)1));
    clearSelList();
}

void DMSHandle::addmiddlePoint(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    if (m_40 != 0) {
        if (m_40 == 1) {
            m_512.append(selectpoint(pt));
            m_40 = 0;
        }
    } else {
        clearSelList();
        if (!onpoint(pt)) {
            QList<QCanvasItem> segments;
            QCanvasItemList items = m_52->collisions(SelectedRect);
            for (QCanvasItemList::Iterator it = items.begin(); it != items.end(); ++it) {
                if (((*it)->rtti() & 0xfff0) == 0x530 || ((*it)->rtti() & 0xfff0) == 0x540)
                    segments.append(*it);
            }
            DMSLine *line = 0;
            if (segments.count() == 1) {
                line = (DMSLine *)segments.at(0);
            } else if (segments.count() > 1) {
                DMSNamePosDlg *dialog = new DMSNamePosDlg();
                dialog->setItems(segments);
                dialog->displayDLG();
                if (dialog->exec(0) == 1)
                    line = (DMSLine *)dialog->m_248;
                if (dialog)
                    delete dialog;
            }
            if (line) {
                m_108 = new DMSMPoint(m_52);
                m_108->setComputed();
                m_108->m_516 = true;
                m_108->setStartPoint(line->m_368);
                m_108->setEndPoint(line->m_372);
                m_108->setratio("1");
                m_108->setDmsHide(true);
                if (m_pDMSObjectList)
                    m_pDMSObjectList->addToList(m_108);
                m_108->setDmsNameStr(allotName(NamePoint));
                return;
            }
        }
        m_512.append(selectpoint(pt));
        m_40 = 1;
    }
    if (m_512.count() == 2) {
        m_108 = new DMSMPoint(m_52);
        m_108->setComputed();
        m_108->m_516 = true;
        m_108->setStartPoint((DMSPoint *)m_512.at(0));
        m_108->setEndPoint((DMSPoint *)m_512.at(1));
        m_108->setratio("1");
        m_108->setDmsHide(true);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_108);
        m_108->setDmsNameStr(allotName(NamePoint));
        clearSelList();
    }
}

void DMSHandle::selectitem(QPoint pt)
{
    if (m_40 == 0) {
        if (onpoint(pt)) {
            m_116 = new DMSTwoLine(0);
            m_116->setRelPoint((DMSPoint *)onpoint(pt));
            m_116->m_484->SetFocus(true);
            m_40 = 1;
        } else if (online(pt)) {
            m_116 = new DMSTwoLine(0);
            m_116->setRelLine((DMSLine *)online(pt));
            m_116->m_480->SetFocus(true);
            m_40 = 1;
        }
    } else if (m_116->m_478) {
        if (online(pt)) {
            m_116->setRelLine((DMSLine *)online(pt));
            m_116->m_480->SetFocus(true);
            m_40 = 0;
        }
    } else {
        if (!onpoint(pt)) {
            addfreePoint(pt);
            if (!onpoint(pt))
                return;
        }
        m_116->setRelPoint((DMSPoint *)onpoint(pt));
        m_116->m_478 = true;
        m_116->m_484->SetFocus(true);
        m_40 = 0;
    }
}

void DMSHandle::ShowIterateHandle(DMSGroup *group)
{
    if (!group) {
        QList<DMSBaseAttribute> *objects = &((DMSCanvas *)m_52)->m_132;
        int found = 0;
        for (int i = 0; i < (int)objects->count(); i++) {
            if (objects->at(i)->getRTTI() == 0xc21) {
                group = (DMSGroup *)objects->at(i);
                found++;
            }
        }
        if (!group) {
            QMessageBox::information(0, QObject::tr("提示"), QObject::tr("当前画布没有迭代象。"));
            return;
        }
        if (found > 1)
            QMessageBox::information(0, QObject::tr("提示"), QObject::tr("当前画布有多个迭代象，\n除一个外，其他将会隐藏。"));
    }
    if (DMSTangramDlg::currentObj)
        DMSTangramDlg::currentObj->SelfKilled();
    DMSTangramDlg::currentObj = new DMSTangramDlg(m_pDMathView);
    DMSTangramDlg::currentObj->setFocusPolicy(QWidget::NoFocus);
    QLCDNumber *number = new QLCDNumber(2, DMSTangramDlg::currentObj);
    number->setFocusPolicy(QWidget::NoFocus);
    number->setBackgroundColor(Qt::white);
    number->setFixedSize(30, 30);
    number->display(std::min(99, group->depth()));
    connect(group, SIGNAL(Iterated(int)), number, SLOT(display(int)));
    QPushButton *button = new QPushButton(DMSTangramDlg::currentObj, "+");
    button->setText(QObject::tr("迭代+"));
    button->setFocusPolicy(QWidget::NoFocus);
    button->setFixedSize(40, 30);
    button->move(30, 0);
    connect(button, SIGNAL(clicked()), group, SLOT(IterateIncrease()));
    button = new QPushButton(DMSTangramDlg::currentObj, "-");
    button->setText(QObject::tr("迭代-"));
    button->setFocusPolicy(QWidget::NoFocus);
    button->setFixedSize(40, 30);
    button->move(70, 0);
    connect(button, SIGNAL(clicked()), group, SLOT(IterateDecrease()));
    button = new QPushButton(DMSTangramDlg::currentObj, "-");
    button->setText(QObject::tr("关闭"));
    button->setFocusPolicy(QWidget::NoFocus);
    button->setFixedSize(40, 30);
    button->move(110, 0);
    DMSTangramDlg::currentObj->move(std::max(m_pDMathView->width() - 130, 0), m_pDMathView->height());
    connect(button, SIGNAL(clicked()), DMSTangramDlg::currentObj, SLOT(SelfKilled()));
    DMSTangramDlg::currentObj->show();
}

void DMSHandle::DmsMouseMoveEvent(QPoint pt)
{
    m_pRecordObj->addCurrOperObj(5, "MouseMoveEvent", pt.x(), pt.y());
    isaliasedLine = 0;
    switch (m_80) {
    case 0xa00:
        if (!m_472)
            return;
        if (m_472->rtti() == 0x301) {
            DMSPoint *point = (DMSPoint *)m_472;
            m_84 = point;
            if (point->m_412 == 1) {
                double x = pt.x() - m_64;
                if (x < 1)
                    x = 1;
                else if (x > DmsWidth - 1)
                    x = DmsWidth - 1;
                double y = pt.y() - m_68;
                if (y < 1)
                    y = 1;
                else if (y > DmsHeigth - 1)
                    y = DmsHeigth - 1;
                point->setXY(x, y, true);
            }
        } else if (m_472->rtti() == 0x302) {
            m_88 = (DMSConstrainPoint *)m_472;
            m_88->setXY(pt.x(), pt.y());
        } else if (m_472->rtti() == 0x305) {
            DMSONPoint *point = (DMSONPoint *)m_472;
            point->drawMoveing(pt);
        } else if (m_472->rtti() == 0x307) {
            DMSObjectPoint *point = (DMSObjectPoint *)m_472;
            point->drawMoveing(pt);
        }
        break;
    case 2049:
    case 2050:
    case 2051:
    case 2052:
    case 2053:
    case 2059:
    case 2607:
        if (!m_511)
            return;
        m_48->setVisible(true);
        m_48->setSize(pt.x() - dmsInt(m_48->x()), pt.y() - dmsInt(m_48->y()));
        doSelectionByRect();
        break;
    case 2060:
    case 2579:
        if (m_472) {
            if (!((m_472->rtti() & 0xff00) == 0x500 || (m_472->rtti() & 0xff00) == 0x400 || (m_472->rtti() & 0xff00) == 0x600 || m_472->rtti() == 0xc50 || m_472->rtti() == 0xc95)) {
                if ((m_472->rtti() & 0xff00) == 0xa00) {
                    m_448 = m_472;
                    ((DMSVariables *)m_472)->setXY(pt.x() - m_64, pt.y() - m_68);
                } else if (m_472->rtti() == 0xb01) {
                    m_440 = m_472;
                    if (!((DMSText *)m_472)->m_380)
                        return;
                    ((DMSText *)m_472)->setXY(pt.x() - m_64, pt.y() - m_68);
                } else if (m_472->rtti() == 0xb02) {
                    DMSImage *image = (DMSImage *)m_472;
                    if (!image->m_376)
                        return;
                    image->setX(pt.x() - m_64);
                    image->setY(pt.y() - m_68);
                } else if (m_472->rtti() == 0xc97) {
                    DMSTranslate::TranslateItem((DMSLine *)m_472, 0, (DMSLine *)m_472, 20203, pt.x() - m_64 - m_472->x(), pt.y() - m_68 - m_472->y());
                    m_64 = pt.x() - dmsInt(m_472->x());
                    m_68 = pt.y() - dmsInt(m_472->y());
                } else if (m_472->rtti() == 0xb03) {
                    ((DMSExpressionText *)m_472)->move(pt.x() - m_64, pt.y() - m_68);
                } else if (m_472->rtti() == 0xb04) {
                    ((DMSFormulaImage *)m_472)->move(pt.x() - m_64, pt.y() - m_68);
                }
            } else {
                if (m_472->rtti() == 0x416 || m_472->rtti() == 0x516 || m_472->rtti() == 0x517)
                    return;
                if (!CheckItemMoveable(m_472))
                    return;
                if (ItemToBase(m_472, 0)->dms80() == 0)
                    return;
                int index = GetMyIndex(m_472);
                DMSTranslate::TranslateItem(ItemToBase(m_472, 0), 0, ItemToBase(m_472, 0), index * 1010 + 3, pt.x() - m_64 - m_472->x(), pt.y() - m_68 - m_472->y());
                if ((m_472->rtti() & 0xff00) != 0x400) {
                    m_64 = pt.x() - dmsInt(m_472->x());
                    m_68 = pt.y() - dmsInt(m_472->y());
                }
            }
        } else if (m_456) {
            m_456->Peel();
            if (!CheckItemMoveable(m_456))
                return;
            double dx = pt.x() - m_64 - m_456->x();
            double dy = pt.y() - m_68 - m_456->y();
            DMSTranslate::TranslateItem(m_456, 0, m_456, 70703, dx, dy);
            m_64 = pt.x() - dmsInt(m_456->x());
            m_68 = pt.y() - dmsInt(m_456->y());
        } else {
            return;
        }
        break;
    case 2602:
        m_608.drawLine(m_476, pt);
        m_476 = pt;
        break;
    case 2569: {
        double dx = pt.x() - m_476.x();
        double dy = pt.y() - m_476.y();
        DmsSysX += dx;
        DmsSysY += dy;
        repaintAxesAndGrid();
        QCanvasItemList list = m_52->allItems();
        for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
            if ((*it)->rtti() == 0x301 || (*it)->rtti() == 0x303) {
                DMSPoint *point = (DMSPoint *)*it;
                point->setXY(point->m_368 + dx, point->m_376 + dy, true);
            }
        }
        m_476 = pt;
        if (m_52)
            m_52->update();
        return;
    }
    case 2578:
        if (!m_472)
            return;
        if ((m_472->rtti() & 0xff00) == 0x300) {
            if (!m_84) {
                m_84 = ((DMSPoint *)m_472)->getCopy();
                ((DMSPoint *)m_84)->m_416 = true;
                ((DMSPoint *)m_84)->m_412 = 0;
                m_84->setDmsHideName(true);
                ((DMSPoint *)m_84)->show();
                m_pDMSObjectList->addToList(m_84);
            }
            DMSTranslate::TranslateItem(m_84, 0, m_84, 10103, pt.x() - m_64 - ((DMSPoint *)m_84)->x(), pt.y() - m_68 - ((DMSPoint *)m_84)->y());
            m_64 = pt.x() - dmsInt(((DMSPoint *)m_84)->x());
            m_68 = pt.y() - dmsInt(((DMSPoint *)m_84)->y());
        } else if ((m_472->rtti() & 0xff00) == 0x500) {
            if (!m_96) {
                m_96 = ((DMSLine *)m_472)->getCopy();
                ((DMSLine *)m_96)->setDms80(0);
                if (((DMSLine *)m_96)->m_368 && ((DMSLine *)m_96)->m_372) {
                    ((DMSLine *)m_96)->m_368->setDmsHide(((DMSLine *)m_472)->m_368->dmsShown());
                    ((DMSLine *)m_96)->m_368->setDmsHideName(((DMSLine *)m_472)->m_368->dmsNameShown());
                    ((DMSLine *)m_96)->m_372->setDmsHide(((DMSLine *)m_472)->m_372->dmsShown());
                    ((DMSLine *)m_96)->m_372->setDmsHideName(((DMSLine *)m_472)->m_372->dmsNameShown());
                }
                ((DMSLine *)m_96)->setDmsHideName(true);
                m_96->show();
                if (m_pDMSObjectList)
                    m_pDMSObjectList->addToList((DMSLine *)m_96);
            }
            DMSTranslate::TranslateItem((DMSLine *)m_96, 0, (DMSLine *)m_96, 20203, pt.x() - m_64 - m_96->x(), pt.y() - m_68 - m_96->y());
            m_64 = pt.x() - dmsInt(m_96->x());
            m_68 = pt.y() - dmsInt(m_96->y());
        } else if (m_472->rtti() == 0x740) {
            if (!m_456) {
                m_456 = ((DMSRegion *)m_472)->getCopy();
                m_456->setDmsHideName(false);
                for (int i = 0; i < (int)m_456->points().count(); i++)
                    m_456->points().at(i)->setDmsHideName(true);
                m_456->show();
                if (m_pDMSObjectList)
                    m_pDMSObjectList->addToList(m_456);
            }
            double dx = pt.x() - m_64 - m_456->x();
            double dy = pt.y() - m_68 - m_456->y();
            DMSTranslate::TranslateItem(m_456, 0, m_456, 70703, dx, dy);
            m_64 = pt.x() - dmsInt(m_456->x());
            m_68 = pt.y() - dmsInt(m_456->y());
        }
        break;
    default:
        return;
    }
    if (m_52)
        m_52->update();
}

DMSFan *DMSHandle::MakeNewFan()
{
    DMSFan *fan = new DMSFan(m_52);
    if (m_pDMSObjectList)
        m_pDMSObjectList->addToList(fan);
    fan->show();
    QString root = ItemToBase(m_432, 0)->dmsName();
    QString name = root;
    if (root.find("(") + root.find(")") >= 0) {
        while (nameCollionCheck(name))
            name += "'";
    } else {
        name = "(" + root + ")'";
        while (nameCollionCheck(name))
            name += "'";
    }
    fan->setDmsNameStr(name);
    fan->setDmsHideName(ItemToBase(m_432, 0)->dmsNameShown());
    fan->setDms80(0);
    return fan;
}

// "2x" -> "2*x": a sign of multiplication after names, x, e, PI and numbers
QString fillMultiplicationSymbol(QString text)
{
    QString s(text);
    uint i = 0;
    while (i < s.length()) {
        if (s.latin1()[i] == '+' || s.latin1()[i] == '-' || s.latin1()[i] == '*' || s.latin1()[i] == '/' || s.latin1()[i] == '^')
            i++;
        for (; i < s.length(); i++)
            if (s.latin1()[i] != '(')
                break;
        if (i >= s.length())
            return s;
        bool found = false;
        for (int k = 0; k < (int)variablelist.count(); k++) {
            QString name = variablelist.at(k)->m_376;
            if ((int)i == s.find(name, i)) {
                i += name.length();
                found = true;
                break;
            }
        }
        if (found) {
            uint j = i;
            for (; j < s.length(); j++)
                if (s.latin1()[j] != ')')
                    break;
            if (j >= s.length())
                return s;
            if (s.latin1()[j] != '+' && s.latin1()[j] != '-' && s.latin1()[j] != '*' && s.latin1()[j] != '/' && s.latin1()[j] != '^')
                s.insert(j, '*');
            i = j + 1;
        } else if (s.latin1()[i] == 'x' || s.latin1()[i] == 'e') {
            uint j = i + 1;
            for (; j < s.length(); j++)
                if (s.latin1()[j] != ')')
                    break;
            if (j >= s.length())
                return s;
            if (s.latin1()[j] != '+' && s.latin1()[j] != '-' && s.latin1()[j] != '*' && s.latin1()[j] != '/' && s.latin1()[j] != '^')
                s.insert(j, '*');
            i = j + 1;
        } else if ((int)i == s.find("PI", i)) {
            uint j = i + 2;
            for (; j < s.length(); j++)
                if (s.latin1()[j] != ')')
                    break;
            if (j >= s.length())
                return s;
            if (s.latin1()[j] != '+' && s.latin1()[j] != '-' && s.latin1()[j] != '*' && s.latin1()[j] != '/' && s.latin1()[j] != '^')
                s.insert(j, '*');
            i = j + 1;
        } else if (s.latin1()[i] >= '0' && s.latin1()[i] <= '9') {
            uint j = i + 1;
            for (; j < s.length(); j++)
                if ((s.latin1()[j] < '0' || s.latin1()[j] > '9') && s.latin1()[j] != '.')
                    break;
            for (; j < s.length(); j++)
                if (s.latin1()[j] != ')')
                    break;
            if (j >= s.length())
                return s;
            if (s.latin1()[j] != '+' && s.latin1()[j] != '-' && s.latin1()[j] != '*' && s.latin1()[j] != '/' && s.latin1()[j] != '^')
                s.insert(j, '*');
            i = j + 1;
        } else {
            i++;
        }
    }
    return s;
}

// a coordinate as text with Pointnumber decimals
QString PointSavePos(double value)
{
#ifndef __mips__
    if (value != value)
        value = fabs(value);        // "nan" as on the device; an undefined result has a sign on x86
#endif
    if (value > 1e+100)
        value += 0.0;
    QString exponent;
    if (fabs(value) < 1e-100 || fabs(value) < 1e-10) {
        switch (Pointnumber) {
        case 0:
            return "0";
        case 1:
            return "0.0";
        case 2:
            return "0.00";
        case 3:
            return "0.000";
        case 4:
            return "0.0000";
        default:
            return "0";
        }
    } else {
        QString number = QString::number(value);
        bool hasExponent = false;
        if (number.find("e") > 0) {
            exponent = number.right(number.length() - number.find("e"));
            value = number.left(number.find("e")).toDouble();
            hasExponent = true;
        }
        bool negative = false;
        if (value < 0) {
            value = 0 - value;
            negative = true;
        }
        double step = 1;
        for (int i = Pointnumber; i > 0; i--)
            step *= 0.1;
        QString s = QString::number(value);
        int dot = s.find(".");
        if (dot == -1) {
            s = s + ".000000";
            dot = s.find(".");
        }
        if (Pointnumber == 0) {
            if (s.mid(dot + 1, 1).toInt() >= 5)
                s = QString::number(value + step);
            s.truncate(s.find("."));
        } else {
            if ((int)(s.length() - dot - 1) < Pointnumber)
                s += QString("000000");
            if (s.mid(dot + Pointnumber + 1, 1).toInt() >= 5)
                s = QString::number(value + step);
            s.truncate(s.find(".") + Pointnumber + 1);
        }
        if (negative)
            s = s.insert(0, QString("-"));
        if (hasExponent)
            s += exponent;
        return s;
    }
}

// The names of the variables in text -> their values, for the interpreter: text is what is
// calculated (angles in degrees), display the same as the user sees it. 0: a value is infinite.
int ReplaceVariables(QString &result, QString text, QString &display)
{
    QString s = "¤" + text + "¤";
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->m_376;
        if (!name.length())
            continue;
        QString pattern = "[¤,(,+,*,^,/,-]" + name + "[¤,),^,+,*,/,-]";
        int pos = s.find(QRegExp(pattern), 0);
        while (pos != -1) {
            if (fabs(variable->getvariablevalue()) == 1e+100) {
                if (variable->getvariablevalue() < 0)
                    s = s.replace(pos + 1, name.length(), QObject::tr("(未定义)"));
                else
                    s = s.replace(pos + 1, name.length(), QObject::tr("(未定义)"));
                result = s;
                return 0;
            }
            if (fabs(variable->getvariablevalue()) < 0.0001) {
                s = s.replace(pos + 1, name.length(), QString("(0)"));
                result = s;
            } else {
                s = s.replace(pos + 1, name.length(), "(" + QString::number(variable->getvariablevalue(), 'g', 15) + ")");
            }
            pos = s.find(QRegExp(pattern), pos + 1);
        }
    }
    s = s.replace(QRegExp("π"), "PI");
    s = s.replace(QRegExp("¤"), "");
    display = s;
    result = s;
    int pos;
    while ((pos = result.find('^', 0)) >= 0)
        result = result.replace(pos, 1, "**");
    QString inside = "[¤,(,+,*,^,/,-]x[¤,),^,+,*,/,-]";
    QString inverse[3] = { "asin", "acos", "atan" };
    s = "";
    int from = 0;
    for (int i = 0; i < 3; i++) {
        s = inverse[i];
#ifdef NOAH_HOST_PORT
        from = 0;       // the vendor goes on behind the last one: cos(30) in front of a sin(30) was not converted
#endif
        while ((pos = result.find(s, from)) >= 0) {
            uint end = pos + 4;
            int depth = 0;
            // Vendor bug: this loop and that below have no end when the brackets do not match
            for (;; end++) {
#ifndef __mips__
                if (end >= result.length())
                    return 1;       // refused by the interpreter
#endif
                ushort c = result.at(end).unicode();
                if (c == '(') {
                    depth++;
                } else if (c == ')') {
                    depth--;
                    if (depth == 0)
                        break;
                }
            }
            result = result.insert(end + 1, "*(180/PI)");
            from = end + 9;
        }
    }
    QString normal[3] = { "sin", "cos", "tan" };
    s = "";
    from = 0;
    for (int i = 0; i < 3; i++) {
        s = normal[i];
#ifdef NOAH_HOST_PORT
        from = 0;       // the vendor goes on behind the last one: cos(30) in front of a sin(30) was not converted
#endif
        while ((pos = result.find(s, from)) >= 0) {
            if (pos != 0) {
                if (result.at(pos - 1).unicode() == 'a') {
                    // the vendor's: what follows an asin is not looked at any more
                    from = pos + 3;
#ifdef NOAH_HOST_PORT
                    continue;
#else
                    break;
#endif
                }
            }
            int start = pos + 3;
            int depth = 0;
            uint end;
            for (end = start;; end++) {
#ifndef __mips__
                if (end >= result.length())
                    return 1;       // refused by the interpreter
#endif
                ushort c = result.at(end).unicode();
                if (c == '(') {
                    depth++;
                } else if (c == ')') {
                    depth--;
                    if (depth <= 0)
                        break;
                }
            }
            QString pattern = "¤" + result.mid(start, end - start) + "¤";
            from = end;
            if (pattern.find(QRegExp(inside), 0) == -1) {
                result = result.insert(end, ")*(PI/180)");
                result = result.insert(start, "(");
#ifdef NOAH_HOST_PORT
                from = start;           // sin(sin(30))
#else
                from = end + 11;
#endif
            }
        }
    }
    return 1;
}

DMSArc *DMSHandle::MakeNewArc()
{
    DMSArc *arc = new DMSArc(m_52);
    arc->m_456 = true;
    if (m_pDMSObjectList)
        m_pDMSObjectList->addToList(arc);
    arc->show();
    QString root = ItemToBase(m_432, 0)->dmsName();
    QString name = root;
    if (root.find("(") + root.find(")") >= 0) {
        while (nameCollionCheck(name))
            name += "'";
    } else {
        name = "(" + root + ")'";
        while (nameCollionCheck(name))
            name += "'";
    }
    arc->setDmsNameStr(name);
    arc->setDmsHideName(ItemToBase(m_432, 0)->dmsNameShown());
    arc->setDms80(0);
    return arc;
}

void DMSHandle::MakeTangram()
{
    if (m_pDMSObjectList && m_pDMSObjectList->m_68) {
        if (QMessageBox::warning(0, QObject::tr("信息"), QObject::tr("请先保存更改。") + "\n" + QObject::tr("是否忽略更改而继续?"), QObject::tr("确定"), QObject::tr("返回"), 0, 0, 1) != 0)
            return;
    }
    if (m_pDMathView)
        m_pDMathView->initialize();
    if (m_pMainWin)
        m_pMainWin->m_208->hide();
    if (m_408) {
        delete m_408;
        m_408 = 0;
    }
    DMSTangram *tangram = new DMSTangram(m_52);
    DMSTangram::defaultAng = 45;
    m_460 = 0;
    QPoint corners[10] = { QPoint(10, 100), QPoint(110, 100), QPoint(85, 125), QPoint(60, 150), QPoint(35, 175),
        QPoint(85, 175), QPoint(110, 150), QPoint(10, 200), QPoint(60, 200), QPoint(110, 200) };
    DMSPoint *points[10];
    for (int i = 0; i < 10; i++) {
        DMSPoint *point = new DMSPoint(m_52);
        point->setXY(corners[i].x(), corners[i].y(), true);
        point->setDmsNameStr(allotName((NameType)0));
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(point);
        point->setDmsHide(false);
        point->setDmsHideName(false);
        points[i] = point;
    }
    DMSRegion *regions[7];
    DMSRegion *region0 = new DMSRegion(m_52);
    region0->addPoint(points[3]);
    region0->addPoint(points[0]);
    region0->addPoint(points[1]);
    region0->setVisible(true);
    region0->setDmsBrush(QBrush(Qt::red));
    region0->drawregion();
    regions[0] = region0;
    DMSRegion *region1 = new DMSRegion(m_52);
    region1->addPoint(points[3]);
    region1->addPoint(points[7]);
    region1->addPoint(points[0]);
    region1->setVisible(true);
    region1->setDmsBrush(QBrush(Qt::yellow));
    region1->drawregion();
    regions[1] = region1;
    DMSRegion *region2 = new DMSRegion(m_52);
    region2->addPoint(points[3]);
    region2->addPoint(points[2]);
    region2->addPoint(points[5]);
    region2->setVisible(true);
    region2->setDmsBrush(QBrush(Qt::blue));
    region2->drawregion();
    regions[2] = region2;
    DMSRegion *region3 = new DMSRegion(m_52);
    region3->addPoint(points[2]);
    region3->addPoint(points[1]);
    region3->addPoint(points[6]);
    region3->addPoint(points[5]);
    region3->setVisible(true);
    region3->setDmsBrush(QBrush(Qt::yellow));
    region3->drawregion();
    regions[3] = region3;
    DMSRegion *region4 = new DMSRegion(m_52);
    region4->addPoint(points[3]);
    region4->addPoint(points[5]);
    region4->addPoint(points[8]);
    region4->addPoint(points[4]);
    region4->setVisible(true);
    region4->setDmsBrush(QBrush(Qt::red));
    region4->drawregion();
    regions[4] = region4;
    DMSRegion *region5 = new DMSRegion(m_52);
    region5->addPoint(points[4]);
    region5->addPoint(points[8]);
    region5->addPoint(points[7]);
    region5->setVisible(true);
    region5->setDmsBrush(QBrush(Qt::green));
    region5->drawregion();
    regions[5] = region5;
    DMSRegion *region6 = new DMSRegion(m_52);
    region6->addPoint(points[9]);
    region6->addPoint(points[8]);
    region6->addPoint(points[6]);
    region6->setVisible(true);
    region6->setDmsBrush(QBrush(Qt::blue));
    region6->drawregion();
    regions[6] = region6;
    for (int i = 0; i < 7; i++) {
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(regions[i]);
        regions[i]->Peel();
        regions[i]->setZ(i + 10);
    }
    QString labels[9] = { QObject::tr("逆转"), QObject::tr("顺转"), QObject::tr("翻转"), QObject::tr("金鱼"), QObject::tr("兔子"),
        QObject::tr("狐狸"), QObject::tr("帆船"), QObject::tr("清除"), QObject::tr("退出") };
    DMSTangramDlg *dialog = new DMSTangramDlg();
    tangram->m_56.append(dialog);
    dialog->m_168 = tangram;
    for (int i = 0; i < 9; i++) {
        QWidget *parent = i < 3 ? (QWidget *)m_pDMathView : (QWidget *)dialog;
        QPushButton *button = new QPushButton(parent);
        button->move(i * 40, 0);
        button->setFixedSize(40, 30);
        button->show();
        button->setText(labels[i]);
        if (i < 3) {
            tangram->m_56.append(button);
            button->move(i == 0 ? 240 : 280, i == 2 ? 165 : 190);
            button->setFixedSize(40, 25);
        }
        switch (i) {
        case 0:
            connect(button, SIGNAL(clicked()), tangram, SLOT(RotateRegionSelf()));
            break;
        case 1:
            connect(button, SIGNAL(clicked()), tangram, SLOT(ReverseRotateRegionSelf()));
            break;
        case 2:
            connect(button, SIGNAL(clicked()), tangram, SLOT(MirrorRegionSelf()));
            break;
        case 3:
            connect(button, SIGNAL(clicked()), tangram, SLOT(DrawFish()));
            break;
        case 4:
            connect(button, SIGNAL(clicked()), tangram, SLOT(DrawRabbit()));
            break;
        case 5:
            connect(button, SIGNAL(clicked()), tangram, SLOT(DrawFox()));
            break;
        case 6:
            connect(button, SIGNAL(clicked()), tangram, SLOT(DrawBoat()));
            break;
        case 7:
            connect(button, SIGNAL(clicked()), tangram, SLOT(Clear()));
            break;
        case 8:
            connect(button, SIGNAL(clicked()), tangram, SLOT(Exit()));
            break;
        }
    }
    tangram->m_36 = &m_460;
    tangram->DrawFish();
    m_510 = false;
    m_508 = false;
    setAxes(false);
    m_488->setDmsHideAndEnable(m_509);
    m_496->setDmsHideAndEnable(m_509);
    m_492->setDmsHideAndEnable(m_509);
    dialog->show();
    dialog->setBackgroundColor(Qt::white);
    if (m_pDMathView)
        dialog->move(m_pDMathView->width() - dialog->width() + 100, 0);
    if (m_52)
        m_52->update();
}

void DMSHandle::addFocusLenghtHyperbola(QPoint pt)
{
    DMSPoint *point = selectpoint(pt);
    if (m_40 == 0) {
        clearSelList();
        m_512.append(point);
        m_40++;
    } else {
        m_512.append(point);
        m_40++;
    }
    if (m_512.count() == 2) {
        DMSDialog *dialog = new DMSDialog(0, m_pMainWin);
        dialog->setCaption(QObject::tr("双曲线"));
        dialog->setLabelText(QObject::tr("请输入实轴长度："));
        if (dialog->exec(0) == 1) {
            if (iRecordFlag == 1) {
                DMSRecordItem *item = new DMSRecordItem(6, "DMSDialog");
                item->m_8.push_back("FocusLenghtHyperbola");
                item->m_8.push_back(dialog->getValueVal());
                m_pRecordObj->addCurrOperObj(item);
            }
            if (dialog->m_412 == 2) {
                if (dialog->getValueVal().toDouble() <= 0) {
                    QMessageBox::warning(0, QObject::tr("警告"), QObject::tr("双曲线实轴长度不能小于0!") + "\n" + QObject::tr("对象创建失败。"));
                    return;
                }
            }
            m_248 = new DMSHyperbolaFocusLenght(m_52);
            m_248->m_1916 = dialog->m_412 == 2;
            m_248->setPoint1((DMSPoint *)m_512.at(0));
            m_248->setPoint2((DMSPoint *)m_512.at(1));
            m_248->setLenght(dialog->getValueVal());
            m_248->setDmsNameStr(allotName((NameType)4));
            m_248->setDmsHide(true);
            m_248->drawHyperbola();
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_248);
            m_452 = new DMSCalculate(m_52);
            m_452->m_408 = dialog->m_412 == 2;
            m_452->setvariablename(m_248->dmsName());
            m_452->setQitem(m_248);
            m_452->setvariableexp(dialog->getValueVal());
            m_452->setDmsHide(true);
            m_452->setDmsNameStr(allotName(NameCalculate));
            m_452->setDmsHideName(false);
            if (m_52)
                m_52->update();
            variablelist.append(m_452);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_452);
            allotmeasureTextPos();
            m_452->m_432 = true;
            m_452->setXY(m_dmeasureTextx, m_dmeasureTexty);
        }
        delete dialog;
        m_40 = 0;
        clearSelList();
    }
}

void DMSHandle::addlengthline(QPoint pt, double x, double y)
{
    DMSDialog *dialog = new DMSDialog(0, m_pMainWin);
    dialog->setCaption(QObject::tr("设置长度"));
    dialog->setLabelText(QObject::tr("请输入线段长度表达式："));
    if (dialog->exec(0) == 1) {
        if (iRecordFlag == 1) {
            DMSRecordItem *item = new DMSRecordItem(6, "DMSDialog");
            item->m_8.push_back("LengthLine");
            item->m_8.push_back(dialog->getValueVal());
            m_pRecordObj->addCurrOperObj(item);
        }
        if (dialog->m_412 == 2) {
            if (dialog->getValueVal().toDouble() <= 0) {
                QMessageBox::information(0, QObject::tr("警告"), QObject::tr("长度不能为负!!!"));
                return;
            }
        }
        DMSPoint *point = selectpoint(pt);
        DMSLengthSegment *line = new DMSLengthSegment(m_52);
        line->m_512 = dialog->m_412 == 2;
        line->setDmsNameStr(allotName((NameType)1));
        line->setLengthStartPoint(point);
        line->setlength(dialog->getValueVal());
        line->setVisible(true);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(line);
        m_452 = new DMSCalculate(m_52);
        m_452->m_408 = dialog->m_412 == 2;
        m_452->setQitem(line);
        m_452->setvariablename("线段" + line->dmsName() + "长度");
        m_452->setvariableexp(dialog->valueText());
        m_452->setVisible(true);
        m_452->setDmsNameStr(allotName(NameCalculate));
        m_452->setDmsHideName(false);
        if (m_52)
            m_52->update();
        variablelist.append(m_452);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_452);
        allotmeasureTextPos();
        m_452->m_432 = true;
        m_452->setXY(m_dmeasureTextx, m_dmeasureTexty);
    }
    delete dialog;
}

void DMSHandle::addDiamond(QPoint pt)
{
    selectdrawpoint(pt);
    if (m_512.count() >= 2) {
        DMSInput *input;
        QString value = "60";
        DMSInput::result = value;
        bool ok = false;
        do {
            input = new DMSInput(QObject::tr("请输入菱形夹角："), DMSInput::result, m_pMainWin);
            input->exec(0);
            if (DMSInput::result.toDouble(&ok) > 0 && DMSInput::result.toDouble(&ok) < 180)
                value = DMSInput::result;
            else
                ok = false;
            if (ok && iRecordFlag == 1) {
                DMSRecordItem *item = new DMSRecordItem(6, "DMSInput");
                item->m_8.push_back("NDiamond");
                item->m_8.push_back(QString(value));
                m_pRecordObj->addCurrOperObj(item);
            }
            if (!ok) {
                QMessageBox::warning(0, QString(QObject::tr("注意")), QObject::tr("输入为小于180的正数!") + "\n" + QObject::tr("请重新输入或使用默认值。"));
                DMSInput::result = value;
            }
        } while (!ok);
        DMSDiamond *diamond = new DMSDiamond(m_52);
        m_416 = diamond;
        diamond->m_472 = value.toDouble();
        for (int i = 0; i < 2; i++)
            m_416->BindPoint((DMSPoint *)m_512.at(i), -1);
        m_416->BindPoint(addUnMovePoint(pt, true), -1);
        m_416->m_368.at(2)->setDmsHideName(true);
        m_416->m_368.at(2)->setDmsHide(true);
        m_416->BindPoint(addUnMovePoint(0, QPoint(0, 0), true), -1);
        m_416->m_368.at(3)->setDmsHideName(true);
        m_416->m_368.at(3)->setDmsHide(true);
        m_416->setDmsNameStr(allotName((NameType)6));
        m_416->ShowMe();
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_416);
        m_416 = 0;
        m_512.clear();
        if (input)
            delete input;
    }
    if (m_52)
        m_52->update();
}

void DMSHandle::addMidAndTopElliplse(QPoint pt)
{
    DMSPoint *point = selectpoint(pt);
    if (m_40 == 0) {
        clearSelList();
        m_512.append(point);
        m_40++;
    } else {
        m_512.append(point);
        m_40++;
    }
    if (m_512.count() == 2) {
        DMSDialog *dialog = new DMSDialog(0, m_pMainWin);
        dialog->setCaption(QObject::tr("椭圆"));
        dialog->setLabelText(QObject::tr("请输入长轴长度："));
        if (dialog->exec(0) == 1) {
            if (iRecordFlag == 1) {
                DMSRecordItem *item = new DMSRecordItem(6, "DMSDialog");
                item->m_8.push_back("MidAndTopElliplse");
                item->m_8.push_back(dialog->getValueVal());
                m_pRecordObj->addCurrOperObj(item);
            }
            if (dialog->m_412 == 2) {
                if (dialog->getValueVal().toDouble() <= 0) {
                    QMessageBox::warning(0, QObject::tr("警告"), QObject::tr("椭圆长轴长度不能小于0!") + "\n" + QObject::tr("对象创建失败。"));
                    return;
                }
            }
            m_232 = new DMSEllipseFocusLenght(m_52);
            m_232->m_1916 = dialog->m_412 == 2;
            m_232->setPoint1((DMSPoint *)m_512.at(0));
            m_232->setPoint2((DMSPoint *)m_512.at(1));
            m_232->setLenght(dialog->getValueVal());
            m_232->setDmsNameStr(allotName((NameType)4));
            m_232->setDmsHide(true);
            m_232->drawEllipse();
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_232);
            m_452 = new DMSCalculate(m_52);
            m_452->m_408 = dialog->m_412 == 2;
            m_452->setvariablename(m_232->dmsName());
            m_452->setQitem(m_232);
            m_452->setvariableexp(dialog->getValueVal());
            m_452->setDmsHide(true);
            m_452->setDmsNameStr(allotName(NameCalculate));
            m_452->setDmsHideName(false);
            if (m_52)
                m_52->update();
            variablelist.append(m_452);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_452);
            allotmeasureTextPos();
            m_452->m_432 = true;
            m_452->setXY(m_dmeasureTextx, m_dmeasureTexty);
        }
        delete dialog;
        m_40 = 0;
        clearSelList();
    }
}

void DMSHandle::ShowRegionHandle(bool ask)
{
    if (ask) {
        DMSInput::result = QString::number(DMSTangram::defaultAng, 'g', 8);
        bool ok = false;
        do {
            DMSInput *input = new DMSInput(QObject::tr("请输入默认旋转角度："), DMSInput::result, m_pDMathView);
            input->exec(0);
            if (DMSInput::result.toDouble(&ok) > 0 && DMSInput::result.toDouble(&ok) < 360)
                DMSTangram::defaultAng = DMSInput::result.toDouble();
            else
                ok = false;
            if (!ok) {
                m_416->ThrowError(QObject::tr("输入为小于360的正数!") + "\n" + QObject::tr("请重新输入或使用默认值。"));
                DMSInput::result = QString::number(DMSTangram::defaultAng, 'g', 8);
            }
        } while (!ok);
    }
    if (DMSTangramDlg::currentObj)
        DMSTangramDlg::currentObj->SelfKilled();
    DMSTangram *tangram = new DMSTangram(m_52);
    m_460 = 0;
    tangram->m_36 = &m_460;
    DMSTangramDlg::currentObj = new DMSTangramDlg();
    QString labels[4] = { QObject::tr("逆转"), QObject::tr("顺转"), QObject::tr("翻转"), QObject::tr("关闭") };
    for (int i = 0; i < 4; i++) {
        QPushButton *button = new QPushButton(DMSTangramDlg::currentObj);
        button->setText(labels[i]);
        button->setFixedSize(40, 25);
        button->move(i * 40, 0);
        switch (i) {
        case 0:
            connect(button, SIGNAL(clicked()), tangram, SLOT(RotateRegionSelf()));
            break;
        case 1:
            connect(button, SIGNAL(clicked()), tangram, SLOT(ReverseRotateRegionSelf()));
            break;
        case 2:
            connect(button, SIGNAL(clicked()), tangram, SLOT(MirrorRegionSelf()));
            break;
        case 3:
            connect(button, SIGNAL(clicked()), DMSTangramDlg::currentObj, SLOT(SelfKilled()));
            connect(button, SIGNAL(clicked()), tangram, SLOT(Close()));
            break;
        }
    }
    DMSTangramDlg::currentObj->move(m_pDMathView->width() - 160, m_pDMathView->height());
    DMSTangramDlg::currentObj->show();
}

// a tool was chosen: remember it, or do at once what needs no pen
void DMSHandle::setDMSshape(int shape)
{
    QCanvasItemList list;
    clearSelList();
    m_80 = shape;
    m_40 = 0;
    m_36 = 0;
    RecoverState();
    if (m_72 > 400)
        m_72 = 0;
    if (m_76 > 400)
        m_76 = 0;
    DMSMessageBox::s_bInitialed = true;
    if (shape == 2) {
        Config config("dms_config");
        config.setGroup("Args");
        config.writeEntry("StateShow", QString::number(m_pMainWin->m_212->isHidden()));
#ifndef NOAH_HOST_PORT
        sync();
        system("cat /proc/jz/ssfdc ");
#endif
    } else if (shape == 258) {
        DMSDialog *dialog = new DMSDialog(3, m_pMainWin);
        dialog->setCaption(QObject::tr("设置坐标"));
        dialog->setLabelName(QObject::tr("X的表达式:"));
        dialog->setLabelText(QObject::tr("Y的表达式:"));
        if (dialog->exec(0) == 1) {
            if (iRecordFlag == 1) {
                DMSRecordItem *record = new DMSRecordItem(6, "DMSDialog");
                record->m_8.push_back(QString("CoordPoint"));
                record->m_8.push_back(dialog->getValueName());
                record->m_8.push_back(dialog->getValueVal());
                m_pRecordObj->addCurrOperObj(record);
            }
            DMSParameterPoint *point = new DMSParameterPoint(m_52);
            point->setisconstx(dialog->m_412);
            point->setisconsty(dialog->m_416);
            point->m_416 = true;
            point->m_412 = 0;
            point->setParameterX(dialog->getValueName());
            point->setParameterY(dialog->getValueVal());
            point->setVisible(true);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(point);
            point->setDmsNameStr(allotName((NameType)0));
            point->AnimateFocus(animatetime, 100);
            if (m_52)
                m_52->update();
            allotmeasureTextPos();
            DMSText *text = point->getTextx();
            text->m_389 = true;
            text->setXY(m_dmeasureTextx, m_dmeasureTexty);
            allotmeasureTextPos();
            text = point->getTexty();
            text->m_389 = true;
            text->setXY(m_dmeasureTextx, m_dmeasureTexty);
        }
        if (dialog)
            delete dialog;
    } else if (shape == 2568) {
        list = m_52->allItems();
        RemoveAxeObjectFromList(list);
        bool cartoon = false;
        if (m_408 && m_408->isVisible()) {
            m_408->hide();
            cartoon = true;
        }
        DMSPropertyDlg *dialog = new DMSPropertyDlg(list);
        if (gScreenFlag == 1)
            dialog->move(80, 16);
        else
            dialog->showMaximized();
        if (dialog->exec(0) == 1) {
            if (dialog->GuganChange() && m_408)
                m_408->changeCurrentDisplay();
            if (dialog->m_388 && m_408)
                m_408->ReinitObjectComboBox();
        }
        if (iRecordFlag == 1) {
            DMSRecordItem *record = new DMSRecordItem(8, "Attribute");
            record->createByteBuffer();
            m_pRecordObj->addCurrOperObj(record);
        }
        if (dialog)
            delete dialog;
        ComputeAll = 1;
        if (m_408 && cartoon)
            m_408->show();
        if (m_52)
            m_52->update();
    } else if (shape == 2574) {
        int unitY = m_504->m_76;
        int unitX = m_504->m_80;
        DMSConfigDlg *dialog = new DMSConfigDlg(m_pMainWin);
        dialog->m_268->setCurrentItem(getFunLevelFromFile());
        dialog->SetRadian(isIntegerPoint);
        dialog->SetGrid(m_508);
        dialog->SetShowCoord(m_509);
        dialog->SetCoord(!m_510);
        dialog->SetDotNum(Pointnumber);
        dialog->setXUnit(m_504->getXUnit());
        dialog->SetOBJPresion(PicLevelPresion);
        if (dialog->exec(1) == 1) {
            if (dialog->GetRadian())
                isIntegerPoint = 1;
            else
                isIntegerPoint = 0;
            m_508 = dialog->GetGrid();
            setAxes(dialog->GetShowCoord());
            m_488->setDmsHideAndEnable(dialog->GetShowCoord() || !m_504->m_171);
            m_492->setDmsHideAndEnable(dialog->GetShowCoord());
            m_496->setDmsHideAndEnable(dialog->GetShowCoord());
            m_510 = !dialog->GetCoord();
            DmsZoomY = (float)unitY / (float)unitX * DmsZoomX;
            Pointnumber = dialog->GetDotNum();
            PicLevelPresion = dialog->GetOBJPresion();
            dialog->GetDotNum();
            int level = dialog->m_268->currentItem();
            QString names[3] = { QObject::tr("小学"), QObject::tr("初中"), QObject::tr("高中") };
            int oldLevel = getFunLevelFromFile();
            m_504->setXUnit(dialog->getXUnit());
            ComputeAll = 1;
            repaintAxesAndGrid();
            if (m_pCanvas)
                m_pCanvas->update();
            Config config("dms_config");
            config.setGroup("Args");
            config.writeEntry("FunLevel", QString::number(level));
            config.writeEntry("PolarCoodinates", QString::number(!dialog->GetCoord()));
            config.writeEntry("Grid", QString::number(dialog->GetGrid()));
            config.writeEntry("Axes", QString::number(dialog->GetShowCoord()));
            config.writeEntry("AntiSawTooth", QString::number(DMSLine::AntiSawTooth));
            config.writeEntry("Pointnumber", QString::number(Pointnumber));
            config.writeEntry("isIntegerPoint", QString::number(isIntegerPoint != 0));
            config.writeEntry("PicLevelPresion", QString::number(PicLevelPresion));
            config.writeEntry("XUnit", QString::number(dialog->getXUnit()));
#ifndef NOAH_HOST_PORT
            sync();
            system("cat /proc/jz/ssfdc ");
#endif
            if (level != oldLevel)
                QMessageBox::information(0, QObject::tr("注意"), QObject::tr("功能级别改变为『") + names[level] + QObject::tr("』!") + "\n" + QObject::tr("程序下次启动时生效。"));
        }
        if (dialog)
            delete dialog;
    } else if (shape == 2562) {
        qDebug("uuuuuuuuuuuuuuuuu");
        DMSDialog *dialog = new DMSDialog(2, m_pMainWin);
        dialog->SetSegment(false, false);
        dialog->SetValue(-4, 4);
        if (dialog->exec(0) == 1) {
            if (iRecordFlag == 1) {
                DMSRecordItem *record = new DMSRecordItem(6, "DMSDialog");
                record->m_8.push_back(QString("FuncionGf"));
                record->m_8.push_back(dialog->getValueVal());
                record->m_8.push_back(QString(dialog->getLeftSegment() ? "1" : "0"));
                record->m_8.push_back(QString(dialog->getRightSegment() ? "1" : "0"));
                record->m_8.push_back(QString::number(dialog->getLeftValue()));
                record->m_8.push_back(QString::number(dialog->getRightValue()));
                m_pRecordObj->addCurrOperObj(record);
            }
            bool left = dialog->getLeftSegment();
            bool right = dialog->getRightSegment();
            double from = dialog->getLeftValue();
            double to = dialog->getRightValue();
            int segment;
            if (left && right)
                segment = 3;
            else if (left && !right)
                segment = 1;
            else if (!left && right)
                segment = 2;
            else
                segment = 4;
            DMSFunction *function = new DMSFunction(m_52);
            function->setDmsColor(s_dmsColors[m_76 % 10]);
            m_76++;
            if (dialog->m_400) {
                function->m_456 = 1;
                function->m_420 = dialog->getCoordFunc();
            }
            function->m_376 = segment;
            function->m_460 = dialog->m_412 == 2;
            function->m_384 = from;
            function->m_392 = to;
            function->setExpress(dialog->getValueVal());
            function->setVisible(true);
            function->drawfunction();
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(function);
            function->setDmsNameStr(dialog->getValueVal());
            function->setDmsHideName(false);
            if (m_52)
                m_52->update();
        }
        if (dialog)
            delete dialog;
    } else if (shape == 2590) {
        DMSBinarySolveFunctionDlg *dialog = new DMSBinarySolveFunctionDlg(m_pMainWin, 0, true);
        if (dialog->exec(0) == 1) {
            if (iRecordFlag == 1) {
                DMSRecordItem *record = new DMSRecordItem(6, "DMSBinarySolveFunctionDlg");
                record->m_8.push_back(QString("BinarySolveFunction"));
                record->m_8.push_back(QString(dialog->m_308));
                record->m_8.push_back(QString(dialog->m_316));
                record->m_8.push_back(QString(dialog->m_320));
                record->m_8.push_back(QString::number(dialog->m_376));
                m_pRecordObj->addCurrOperObj(record);
            }
            DMSSolveFunctionRoot *root = new DMSSolveFunctionRoot(m_52);
            root->setExpress(dialog->m_308);
            root->setfunctionPara(0, dialog->m_316, dialog->m_320);
            root->m_480 = dialog->m_376;
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(root);
            root->setDmsNameStr(QString("f(x)=") + QString(dialog->m_308));
            root->setDmsHide(true);
            root->setDmsHideName(false);
            root->drawfunction();
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(root);
        }
        if (dialog)
            delete dialog;
        if (m_52)
            m_52->update();
    } else if (shape == 2591) {
        DMSNewtonSolveFunctionDlg *dialog = new DMSNewtonSolveFunctionDlg(m_pMainWin, 0, true);
        if (dialog->exec(0) == 1) {
            if (iRecordFlag == 1) {
                DMSRecordItem *record = new DMSRecordItem(6, "DMSNewtonSolveFunctionDlg");
                record->m_8.push_back(QString("NewtonSolveFunction"));
                record->m_8.push_back(QString(dialog->m_308));
                record->m_8.push_back(QString(dialog->m_316));
                record->m_8.push_back(QString::number(dialog->m_320));
                record->m_8.push_back(QString::number(dialog->m_376));
                m_pRecordObj->addCurrOperObj(record);
            }
            DMSSolveFunctionRoot *root = new DMSSolveFunctionRoot(m_52);
            root->setExpress(dialog->m_308);
            root->setfunctionPara(1, dialog->m_316, "");
            root->m_400 = dialog->m_320;
            root->m_480 = dialog->m_376;
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(root);
            root->setDmsNameStr(QString("f(x)=") + QString(dialog->m_308));
            root->setDmsHide(true);
            root->setDmsHideName(false);
            root->drawfunction();
        }
        if (dialog)
            delete dialog;
        if (m_52)
            m_52->update();
    } else if (shape == 2592) {
        DMSIntegralDlg *dialog = new DMSIntegralDlg(m_pMainWin, 0, true);
        if (dialog->exec(0) == 1) {
            if (iRecordFlag == 1) {
                DMSRecordItem *record = new DMSRecordItem(6, "DMSIntegralDlg");
                record->m_8.push_back(QString("Integral"));
                record->m_8.push_back(QString(dialog->m_308));
                record->m_8.push_back(QString(dialog->m_316));
                record->m_8.push_back(QString(dialog->m_320));
                record->m_8.push_back(QString(dialog->m_324));
                m_pRecordObj->addCurrOperObj(record);
            }
            DMSFunctionIntegral *integral = new DMSFunctionIntegral(m_52);
            integral->setfunctionPara(dialog->m_384, dialog->m_316, dialog->m_320, dialog->m_324);
            integral->setExpress(dialog->m_308);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(integral);
            integral->setDmsNameStr(allotName((NameType)4));
            integral->setDmsHide(true);
            integral->setDmsHideName(false);
            integral->drawfunction();
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(integral);
        }
        if (dialog)
            delete dialog;
        if (m_52)
            m_52->update();
    } else if (shape == 2588) {
        BuffonThrowingPin *dialog = new BuffonThrowingPin();
        dialog->exec(0);
        if (dialog)
            delete dialog;
        if (m_52)
            m_52->update();
    } else if (shape == 2599) {
    } else if (shape == 1544) {
        DMSFunctionConicDlg *dialog = new DMSFunctionConicDlg(m_pMainWin, 0, true);
        if (dialog->exec(0) == 1) {
            if (iRecordFlag == 1) {
                DMSRecordItem *record = new DMSRecordItem(6, "DMSFunctionConicDlg");
                record->m_8.push_back(QString("FunctionConic"));
                record->m_8.push_back(QString(dialog->m_212));
                m_pRecordObj->addCurrOperObj(record);
            }
            DMSFunctionConic *conic = new DMSFunctionConic(m_52);
            conic->setFunctionConicStr(dialog->m_212);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(conic);
            conic->setDmsNameStr(allotName((NameType)4));
            conic->setDmsHide(true);
            conic->drawFunctionConic();
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(conic);
        }
        if (dialog)
            delete dialog;
        if (m_52)
            m_52->update();
    } else if (shape == 2581) {
        DMSSimulateDlg *dialog = new DMSSimulateDlg(0, 0, true);
        dialog->FillData(m_52);
        if (dialog->exec(0) == 1 && ((QCollection &)dialog->m_276).count() >= 2) {
            DMSFunctionReal *function = new DMSFunctionReal(m_52);
            function->AddPoints(dialog->m_276);
            function->m_564 = dialog->m_240->currentItem();
            function->setVisible(true);
            function->drawfunction();
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(function);
            if (m_52)
                m_52->update();
        }
        if (dialog)
            delete dialog;
    } else if (shape == 1) {
        DMSDrawFuncHelpDlg *dialog;
        if (m_468 != 0 && m_468 != "")
            dialog = new DMSDrawFuncHelpDlg(m_468, 0, 0, 1);
        else
            dialog = new DMSDrawFuncHelpDlg("help", 0, 0, 0);
        dialog->showMaximized();
        dialog->exec(1);
        delete dialog;
    } else if (shape == 2054) {
        DMSPTreeDemo *demo = new DMSPTreeDemo(0, 0, 0, 1);
        demo->ShowDemo();
    } else if (shape == 2059 || shape == 2594 || shape == 2056) {
    } else if (shape == 2575) {
        DMSDialog *dialog = new DMSDialog(1, m_pMainWin);
        dialog->m_420 = true;
        if (dialog->exec(0) == 1) {
            if (iRecordFlag == 1) {
                DMSRecordItem *record = new DMSRecordItem(6, "DMSDialog");
                record->m_8.push_back(QString("Parameter"));
                record->m_8.push_back(dialog->getValueName());
                record->m_8.push_back(dialog->getValueVal());
                m_pRecordObj->addCurrOperObj(record);
            }
            DMSVariables *variable = new DMSVariables(m_52);
            variable->m_408 = dialog->m_412 == 2;
            variable->setvariablename(dialog->getValueName());
            variable->setvariableexp(dialog->getValueVal());
            variable->setVisible(true);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(variable);
            variable->setDmsNameStr(dialog->getValueName() + "=" + dialog->getValueVal());
            variable->setDmsHideName(false);
            allotmeasureTextPos();
            variable->m_432 = true;
            variable->setXY(m_dmeasureTextx, m_dmeasureTexty);
            if (m_52)
                m_52->update();
            variablelist.append(variable);
        }
        if (dialog)
            delete dialog;
        if (m_52)
            m_52->update();
    } else if (shape == 2572) {
        DMSDialog *dialog = new DMSDialog(0, m_pMainWin);
        dialog->setLabelText(QObject::tr("请输入计算表达式:"));
        if (dialog->exec(0) == 1) {
            if (iRecordFlag == 1) {
                DMSRecordItem *record = new DMSRecordItem(6, "DMSDialog");
                record->m_8.push_back(QString("CalculateExp"));
                record->m_8.push_back(dialog->getValueVal());
                m_pRecordObj->addCurrOperObj(record);
            }
            m_452 = new DMSCalculate(m_52);
            m_452->m_408 = dialog->m_412 == 2;
            m_452->setvariableexp(dialog->getValueVal());
            m_452->setVisible(true);
            m_452->showCalculate();
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_452);
            m_452->setDmsNameStr(allotName(NameCalculate));
            m_452->setDmsHideName(false);
            allotmeasureTextPos();
            m_452->m_432 = true;
            m_452->setXY(m_dmeasureTextx, m_dmeasureTexty);
        }
        if (dialog)
            delete dialog;
        if (m_52)
            m_52->update();
    } else if (shape == 2583) {
        list = m_52->allItems();
        RemoveAxeObjectFromList(list);
        DMSHideNameDlg *dialog = new DMSHideNameDlg(list, 0);
        if (dialog->exec(0) == 1) {
            if (iRecordFlag == 1) {
                DMSRecordItem *record = new DMSRecordItem(8, "HideObjects");
                record->createByteBuffer();
                m_pRecordObj->addCurrOperObj(record);
            }
        }
        if (dialog)
            delete dialog;
        ComputeAll = 1;
        if (m_52)
            m_52->update();
    } else if (shape == 2582) {
        list = m_52->allItems();
        RemoveAxeObjectFromList(list);
        DMSHideNameDlg *dialog = new DMSHideNameDlg(list, 1);
        if (dialog->exec(0) == 1) {
            if (iRecordFlag == 1) {
                DMSRecordItem *record = new DMSRecordItem(8, "HideObjectName");
                record->createByteBuffer();
                m_pRecordObj->addCurrOperObj(record);
            }
        }
        if (dialog)
            delete dialog;
        ComputeAll = 1;
        if (m_52)
            m_52->update();
    } else if (shape == 2584) {
        QString text = m_468;
        CDInputDialog *dialog = new CDInputDialog(text, 0, m_pMainWin, "", true);
        dialog->SetCaption(QObject::tr("添加帮助"));
        dialog->SetLabel(QTextCodec::codecForName("GBK")->toUnicode(""));
        dialog->setIm(31, 1);
        if (dialog->exec(0) == 1) {
            if (iRecordFlag == 1) {
                DMSRecordItem *record = new DMSRecordItem(6, "CDInputDialog");
                record->m_8.push_back(QString("HelpCommitText"));
                record->m_8.push_back(dialog->m_220->text());
                m_pRecordObj->addCurrOperObj(record);
            }
            m_468 = dialog->m_220->text();
        }
        if (dialog)
            delete dialog;
    } else if (shape == 2585) {
        if (m_pDMSObjectList && m_pDMSObjectList->m_68) {
            if (QMessageBox::warning(0, QObject::tr("信息"), QObject::tr("请先保存更改。") + "\n" + QObject::tr("是否忽略更改而继续?"), QObject::tr("确定"), QObject::tr("返回"), 0, 0, 1) != 0)
                return;
            if (m_pDMathView)
                m_pDMathView->initialize();
        }
        DMSLinearDialog *dialog = new DMSLinearDialog(0, 0);
        if (dialog->exec(1) == 1) {
            int count = dialog->coffs().count();
            if (count) {
                DMSLinearPlanning *planning = new DMSLinearPlanning(m_52);
                if (m_pDMSObjectList)
                    m_pDMSObjectList->addToList(planning);
                planning->m_476 = dialog->m_280;
                planning->m_388 = dialog->coffs();
                planning->drawregion();
                if (m_52)
                    m_52->update();
            }
        }
        if (dialog)
            delete dialog;
    } else if (shape == 2060) {
        MakeTangram();
    } else if (shape == 2586) {
        ShowIterateHandle(0);
    } else if (shape == 2587) {
        ShowRegionHandle(true);
    } else if (shape == 2597) {
        if (HOST_NOT_ZERO(m_pDMSObjectList) && m_pDMSObjectList->m_68) {
            if (QMessageBox::warning(0, QObject::tr("信息"), QObject::tr("请先保存更改。") + "\n" + QObject::tr("是否忽略更改而继续?"), QObject::tr("确定"), QObject::tr("返回"), 0, 0, 1) != 0)
                return;
            if (m_pDMathView)
                m_pDMathView->initialize();
        }
        if (m_pDMathView) {
            m_pDMathView->initialize();
            DmsSysX = 30;
            DmsSysY = 195;
            m_510 = false;
            m_508 = false;
            setAxes(true);
            m_488->setModified(true);
            m_492->m_368->setXY(XtoScreenX(-1), YtoScreenY(0), true);
            m_492->m_372->setXY(XtoScreenX(1), YtoScreenY(0), true);
            m_496->m_368->setXY(XtoScreenX(0), YtoScreenY(-1), true);
            m_496->m_372->setXY(XtoScreenX(0), YtoScreenY(1), true);
            m_488->setDmsHideAndEnable(m_509);
            m_496->setDmsHideAndEnable(m_509);
            m_492->setDmsHideAndEnable(m_509);
            m_504->Zoomin();
            m_504->Zoomin();
            m_504->Zoomin();
            m_504->Zoomin();
            m_504->Zoomin();
            m_52->setAllChanged();
            repaintAxesAndGrid();
            if (m_52)
                m_52->update();
        }
        IterateNet *net = new IterateNet(m_52);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(net);
    } else if (shape == 2589) {
        DMSDialog *dialog = new DMSDialog(4, m_pMainWin);
        dialog->setNameText("x+y^2");
        dialog->setValueText("x+y");
        dialog->SetValue(0.5, 0.5);
        dialog->SetNumValue(100);
        if (dialog->exec(0) == 1) {
            dialog->getValueName();
            dialog->getValueVal();
            dialog->getLeftValue();
            dialog->getRightValue();
            dialog->getNumValue();
            if (m_52)
                m_52->update();
        }
        if (dialog)
            delete dialog;
    } else if (shape == 2595) {
        DMSStatSettingDlg *dialog = new DMSStatSettingDlg(m_pDMathView, 0);
        dialog->exec(1);
        if (dialog)
            delete dialog;
    } else if (shape == 2596) {
        ShowStatTabel();
    } else if (shape == 2602) {
        QPen pen(s_colorConic, 2, Qt::SolidLine);
        m_608.end();
        m_608.begin(m_pTracePixmap->getTracePainter());
        m_608.setPen(pen);
    } else if (shape == 2605) {
        addFunctionTable();
    } else if (shape == 1817) {
        addInequalArea();
    } else if (shape == 2603) {
        DMSThermometer *thermometer = new DMSThermometer(m_52);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(thermometer);
        if (m_52) {
            repaintAxesAndGrid();
            m_52->update();
        }
    } else if (shape == 2608) {
        addCartoonButton();
    }
}

DMSCircle *DMSHandle::MakeNewCircle()
{
    DMSCircle *circle = new DMSCircle(m_52);
    circle->getCenter()->setZ(-16);
    if (m_pDMSObjectList)
        m_pDMSObjectList->addToList(circle);
    circle->show();
    QString root = ItemToBase(m_432, 0)->dmsName();
    QString name = root;
    if (root.find("(") + root.find(")") >= 0) {
        while (nameCollionCheck(name))
            name += "'";
    } else {
        root = root.replace(QRegExp("⊙"), "");
        name = "⊙(" + root + ")'";
        while (nameCollionCheck(name))
            name += "'";
    }
    circle->setDmsNameStr(name);
    circle->setDmsHideName(ItemToBase(m_432, 0)->dmsNameShown());
    circle->setDms80(0);
    return circle;
}

void DMSHandle::addratioPoint(QPoint pt)
{
    QCanvasItemList list = m_52->collisions(SelectedRect);
    if (m_40 == 0) {
        clearSelList();
        DMSPoint *point = selectpoint(pt);
        m_512.append(point);
        point->SetFocus(true);
        m_40 = 1;
    } else if (m_40 == 1) {
        DMSPoint *point = selectpoint(pt);
        m_512.append(point);
        m_40 = 0;
    }
    if (m_512.count() == 2) {
        DMSDialog *dialog = new DMSDialog(0, m_pMainWin);
        dialog->setCaption(QObject::tr("设置比例"));
        dialog->setLabelText(QObject::tr("请输入比例表达式："));
        if (dialog->exec(0) == 1) {
            if (dialog->m_412 == 2 && dialog->getValueVal().toDouble() == -1) {
                QMessageBox::warning(0, QObject::tr("警告"), QObject::tr("比例为-1的定比分点不存在!"));
                return;
            }
            if (iRecordFlag == 1) {
                DMSRecordItem *item = new DMSRecordItem(6, "DMSDialog");
                item->m_8.push_back("RatioPoint");
                item->m_8.push_back(dialog->getValueVal());
                m_pRecordObj->addCurrOperObj(item);
            }
            m_108 = new DMSMPoint(m_52);
            m_108->setComputed();
            m_108->m_516 = dialog->m_412 == 2;
            m_108->setStartPoint((DMSPoint *)m_512.at(0));
            m_108->setEndPoint((DMSPoint *)m_512.at(1));
            m_108->m_496->SetFocus(false);
            m_108->AnimateFocus(animatetime, intervaltime);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_108);
            m_108->setDmsNameStr(allotName(NamePoint));
            m_108->setratio(dialog->getValueVal());
            m_108->setVisible(true);
            m_452 = new DMSCalculate(m_52);
            m_452->setQitem(m_108);
            m_452->m_408 = dialog->m_412 == 2;
            m_452->setvariablename(m_108->m_496->dmsName() + m_108->dmsName() + ":" + m_108->dmsName() + m_108->m_500->dmsName());
            m_452->setvariableexp(dialog->valueText());
            m_452->setVisible(true);
            m_452->setDmsNameStr(allotName(NameCalculate));
            m_452->setDmsHideName(false);
            allotmeasureTextPos();
            m_452->m_432 = true;
            m_452->setXY(m_dmeasureTextx, m_dmeasureTexty);
            if (m_52)
                m_52->update();
            variablelist.append(m_452);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_452);
        }
        delete dialog;
        clearSelList();
    }
}

DMSPoint *DMSHandle::MakeUnMovePoint(QPoint pt, DMSPoint *root)
{
    for (int i = 0; i < (int)RootList.count(); i++) {
        if (RootList.at(i) == root)
            return CopyList.at(i);
    }
    DMSUnMovePoint *point = new DMSUnMovePoint(m_52);
    if (pt.x() == 0 && pt.y() == 0) {
#ifdef __mips__
        point->setXY(rand() % 300, rand() % 200, true);
#else
        int x = rand() % 300;       // the device takes the left argument first, x86 the right one
        point->setXY(x, rand() % 200, true);
#endif
    } else
        point->setXY(pt.x(), pt.y(), true);
    point->setDmsHide(false);
    point->m_412 = 0;
    if (root) {
        QString name = root->dmsName() + "'";
        while (nameCollionCheck(name))
            name += "'";
        point->setDmsNameStr(name);
    } else {
        point->setDmsNameStr(allotName(NamePoint));
    }
    point->setDmsHideName(false);
    if (m_pDMSObjectList) {
        m_pDMSObjectList->addToList(point);
        RootList.append(root);
        CopyList.append(point);
        return point;
    } else {
        RootList.append(root);
        CopyList.append(point);
        return point;
    }
}

DMSHyperbolaFocusLenght *DMSHandle::MakeNewHyperbolaFocusLenght()
{
    DMSHyperbolaFocusLenght *hyperbola = new DMSHyperbolaFocusLenght(m_52);
    hyperbola->setPoint1(MakeUnMovePoint(QPoint(100, 100), ((DMSHyperbolaFocusLenght *)m_432)->m_1880));
    hyperbola->setPoint2(MakeUnMovePoint(QPoint(100, 100), ((DMSHyperbolaFocusLenght *)m_432)->m_1884));
    hyperbola->setLenght(3.0);
    hyperbola->drawHyperbola();
    hyperbola->show();
    if (m_pDMSObjectList)
        m_pDMSObjectList->addToList(hyperbola);
    QString name = ItemToBase(m_432, 0)->dmsName() + "'";
    while (nameCollionCheck(name))
        name += "'";
    hyperbola->setDmsNameStr(name);
    hyperbola->setDmsHideName(ItemToBase(m_432, 0)->dmsNameShown());
    hyperbola->setDms80(0);
    return hyperbola;
}

DMSHyperbolaFocusOnPoint *DMSHandle::MakeNewHyperbolaFocusOnPoint()
{
    DMSHyperbolaFocusOnPoint *hyperbola = new DMSHyperbolaFocusOnPoint(m_52);
    hyperbola->setPoint1(MakeUnMovePoint(QPoint(100, 100), ((DMSHyperbolaFocusOnPoint *)m_432)->m_1880));
    hyperbola->setPoint2(MakeUnMovePoint(QPoint(150, 150), ((DMSHyperbolaFocusOnPoint *)m_432)->m_1884));
    hyperbola->setPoint3(MakeUnMovePoint(QPoint(110, 110), ((DMSHyperbolaFocusOnPoint *)m_432)->m_1888));
    hyperbola->drawHyperbola();
    hyperbola->show();
    if (m_pDMSObjectList)
        m_pDMSObjectList->addToList(hyperbola);
    QString name = ItemToBase(m_432, 0)->dmsName() + "'";
    while (nameCollionCheck(name))
        name += "'";
    hyperbola->setDmsNameStr(name);
    hyperbola->setDmsHideName(ItemToBase(m_432, 0)->dmsNameShown());
    hyperbola->setDms80(0);
    return hyperbola;
}

DMSParabolaFocusOnLinePoint *DMSHandle::MakeNewParabolaFocusOnLinePoint()
{
    DMSParabolaFocusOnLinePoint *parabola = new DMSParabolaFocusOnLinePoint(m_52);
    parabola->setPoint1(MakeUnMovePoint(QPoint(100, 100), ((DMSParabolaFocusOnLinePoint *)m_432)->m_764));
    parabola->setPoint2(MakeUnMovePoint(QPoint(100, 150), ((DMSParabolaFocusOnLinePoint *)m_432)->m_768));
    parabola->setPoint3(MakeUnMovePoint(QPoint(100, 200), ((DMSParabolaFocusOnLinePoint *)m_432)->m_772));
    parabola->drawParabola();
    parabola->show();
    if (m_pDMSObjectList)
        m_pDMSObjectList->addToList(parabola);
    QString name = ItemToBase(m_432, 0)->dmsName() + "'";
    while (nameCollionCheck(name))
        name += "'";
    parabola->setDmsNameStr(name);
    parabola->setDmsHideName(ItemToBase(m_432, 0)->dmsNameShown());
    parabola->setDms80(0);
    return parabola;
}

DMSEllipseFocusLenght *DMSHandle::MakeNewEllipseFocusLenght()
{
    DMSEllipseFocusLenght *ellipse = new DMSEllipseFocusLenght(m_52);
    ellipse->setPoint1(MakeUnMovePoint(QPoint(100, 100), ((DMSEllipseFocusLenght *)m_432)->m_1880));
    ellipse->setPoint2(MakeUnMovePoint(QPoint(150, 100), ((DMSEllipseFocusLenght *)m_432)->m_1884));
    ellipse->setLenght(3.0);
    ellipse->drawEllipse();
    ellipse->show();
    if (m_pDMSObjectList)
        m_pDMSObjectList->addToList(ellipse);
    QString name = ItemToBase(m_432, 0)->dmsName() + "'";
    while (nameCollionCheck(name))
        name += "'";
    ellipse->setDmsNameStr(name);
    ellipse->setDmsHideName(ItemToBase(m_432, 0)->dmsNameShown());
    ellipse->setDms80(0);
    return ellipse;
}

DMSEllipseThreePoint *DMSHandle::MakeNewEllipseThreePoint()
{
    DMSEllipseThreePoint *ellipse = new DMSEllipseThreePoint(m_52);
    ellipse->m_1880 = MakeUnMovePoint(QPoint(100, 100), ((DMSEllipseThreePoint *)m_432)->m_1880);
    ellipse->m_1884 = MakeUnMovePoint(QPoint(150, 100), ((DMSEllipseThreePoint *)m_432)->m_1884);
    ellipse->setPoint3(MakeUnMovePoint(QPoint(100, 150), ((DMSEllipseThreePoint *)m_432)->m_1888));
    ellipse->drawEllipse();
    ellipse->show();
    if (m_pDMSObjectList)
        m_pDMSObjectList->addToList(ellipse);
    QString name = ItemToBase(m_432, 0)->dmsName() + "'";
    while (nameCollionCheck(name))
        name += "'";
    ellipse->setDmsNameStr(name);
    ellipse->setDmsHideName(ItemToBase(m_432, 0)->dmsNameShown());
    ellipse->setDms80(0);
    return ellipse;
}

DMSFiveConic *DMSHandle::MakeNewFiveConic()
{
    DMSFiveConic *conic = new DMSFiveConic(m_52);
    for (int i = 0; i < 5; i++) {
        int x = rand() % 300;
        int y = rand() % 200;
        conic->addPoint(MakeUnMovePoint(QPoint(x, y), ((DMSFiveConic *)m_432)->m_360.at(i)));
    }
    conic->drawFiveConic();
    conic->setVisible(true);
    if (m_pDMSObjectList)
        m_pDMSObjectList->addToList(conic);
    QString name = ItemToBase(m_432, 0)->dmsName() + "'";
    while (nameCollionCheck(name))
        name += "'";
    conic->setDmsNameStr(name);
    conic->setDmsHideName(ItemToBase(m_432, 0)->dmsNameShown());
    conic->setDms80(0);
    return conic;
}

DMSLine *DMSHandle::MakeNewLine(DMSLine *root)
{
    DMSLine *line;
    switch (root->rtti()) {
    case 0x530:
    case 0x532:
    case 0x533:
    case 0x540:
        line = new DMSLine(m_52);
        break;
    case 0x550:
        line = new DMSRay(m_52);
        break;
    case 0x520:
    case 0x521:
    case 0x522:
    case 0x523:
    case 0x524:
        line = new DMSVector(m_52);
        break;
    case 0x510:
        line = new DMSZLine(m_52);
        break;
    default:
        line = new DMSZLine(m_52);
        break;
    }
    line->setStartPoint(MakeUnMovePoint(QPoint(0, 0), root->m_368));
    line->setEndPoint(MakeUnMovePoint(QPoint(0, 1), root->m_372));
    line->m_368->setDmsHide(false);
    line->m_372->setDmsHide(false);
    line->setDmsNameStr(line->m_368->dmsName() + line->m_372->dmsName());
    line->setDmsHideName(false);
    line->show();
    if (m_pDMSObjectList)
        m_pDMSObjectList->addToList(line);
    line->setDms80(0);
    return line;
}

DMSParabolaFocusLine *DMSHandle::MakeNewParabolaFocusLine()
{
    DMSParabolaFocusLine *parabola = new DMSParabolaFocusLine(m_52);
    parabola->setPoint(MakeUnMovePoint(QPoint(0, 0), ((DMSParabolaFocusLine *)m_432)->m_764));
    DMSLine *line = MakeNewLine(((DMSParabolaFocusLine *)m_432)->m_768);
    line->show();
    parabola->setLine(line);
    parabola->drawParabola();
    parabola->show();
    if (m_pDMSObjectList)
        m_pDMSObjectList->addToList(line);
    if (m_pDMSObjectList)
        m_pDMSObjectList->addToList(parabola);
    QString name = ItemToBase(m_432, 0)->dmsName() + "'";
    while (nameCollionCheck(name))
        name += "'";
    parabola->setDmsNameStr(name);
    parabola->setDmsHideName(ItemToBase(m_432, 0)->dmsNameShown());
    parabola->setDms80(0);
    return parabola;
}

// kind as for DMSTranslate::TranslateItem(); link: a new object that follows the old one
void DMSHandle::TranslateItem(int kind, bool link, QString a, QString b)
{
    if (kind % 10 == 3 && ItemToBase(m_432, 0)->dms80() == 0 && !link)
        return;
    QString text1 = "";
    QString text2 = "";
    QString display1 = "";
    QString display2 = "";
    double x;
    double y;
    int ok1 = ::ReplaceVariables(text1, a, display1);
    int ok2 = ::ReplaceVariables(text2, b, display2);
    if (!ok1 || !ok2) {
        QMessageBox::warning(0, QObject::tr("警告"), QObject::tr("表达式中至少有一个值为无穷大!"));
        x = 0;
        y = 0;
#ifndef __mips__
        // the vendor goes on without a DMSLink and writes into the null page
        if (link)
            return;
#endif
    } else {
        int error1;
        int error2;
        double scale = kind % 10 == 3 ? DmsZoom : 1;
        x = scale * FunctionValue(text1.latin1(), &error1);
        y = -(scale * FunctionValue(text2.latin1(), &error2));
        std::cout << x << ":" << y << std::endl;
        if (error1 == 1 || error2 == 1 || error1 == 2 || error2 == 2)
            return;
        if (link)
            m_424 = new DMSLink(m_52);
    }
    int center = (kind % 1000 - kind % 10) / 10;
    qDebug("999:type=%d", kind);
    switch ((kind - kind % 1000) / 1000) {
    case 10:
        if (link) {
            DMSPoint *copy = MakeUnMovePoint(QPoint(0, 0), (DMSPoint *)m_432);
            copy->setDmsHide(true);
            copy->setDmsHideName(ItemToBase(m_432, 0)->dmsNameShown());
            m_424->Relate((DMSPoint *)m_432, ItemToBase(m_436, center), copy, kind, a, b);
        } else {
            DMSTranslate::TranslateItem((DMSPoint *)m_432, ItemToBase(m_436, center), (DMSPoint *)m_432, kind, x, y);
        }
        break;
    case 20:
        if (link) {
            qDebug("<----");
            DMSLine *copy = MakeNewLine((DMSLine *)m_432);
            qDebug("--->");
            m_424->Relate((DMSLine *)m_432, ItemToBase(m_436, center), copy, kind, a, b);
        } else {
            DMSTranslate::TranslateItem((DMSLine *)m_432, ItemToBase(m_436, center), (DMSLine *)m_432, kind, x, y);
        }
        break;
    case 30:
        if (link) {
            DMSCircle *copy = MakeNewCircle();
            m_424->Relate((DMSCircle *)m_432, ItemToBase(m_436, center), copy, kind, a, b);
        } else {
            DMSTranslate::TranslateItem((DMSCircle *)m_432, ItemToBase(m_436, center), (DMSCircle *)m_432, kind, x, y);
        }
        break;
    case 40:
        if (link) {
            DMSArc *copy = MakeNewArc();
            m_424->Relate((DMSArc *)m_432, ItemToBase(m_436, center), copy, kind, a, b);
        } else {
            DMSTranslate::TranslateItem((DMSArc *)m_432, ItemToBase(m_436, center), (DMSArc *)m_432, kind, x, y);
        }
        break;
    case 50:
        if (link) {
            DMSFan *copy = MakeNewFan();
            m_424->Relate((DMSFan *)m_432, ItemToBase(m_436, center), copy, kind, a, b);
        } else {
            DMSTranslate::TranslateItem((DMSFan *)m_432, ItemToBase(m_436, center), (DMSFan *)m_432, kind, x, y);
        }
        break;
    case 60:
        if (link) {
            DMSFiveConic *copy = MakeNewFiveConic();
            m_424->Relate((DMSFiveConic *)m_432, ItemToBase(m_436, center), copy, kind, a, b);
        } else {
            DMSTranslate::TranslateItem((DMSFiveConic *)m_432, ItemToBase(m_436, center), (DMSFiveConic *)m_432, kind, x, y);
        }
        break;
    case 61:
        if (link) {
            DMSEllipseThreePoint *copy = MakeNewEllipseThreePoint();
            m_424->Relate((DMSEllipseThreePoint *)m_432, ItemToBase(m_436, center), copy, kind, a, b);
        } else {
            DMSTranslate::TranslateItem((DMSEllipseThreePoint *)m_432, ItemToBase(m_436, center), (DMSEllipseThreePoint *)m_432, kind, x, y);
        }
        break;
    case 62:
        if (link) {
            DMSEllipseFocusLenght *copy = MakeNewEllipseFocusLenght();
            m_424->Relate((DMSEllipseFocusLenght *)m_432, ItemToBase(m_436, center), copy, kind, a, b);
        } else {
            DMSTranslate::TranslateItem((DMSEllipseFocusLenght *)m_432, ItemToBase(m_436, center), (DMSEllipseFocusLenght *)m_432, kind, x, y);
        }
        break;
    case 63:
        if (link) {
            DMSParabolaFocusOnLinePoint *copy = MakeNewParabolaFocusOnLinePoint();
            m_424->Relate((DMSParabolaFocusOnLinePoint *)m_432, ItemToBase(m_436, center), copy, kind, a, b);
        } else {
            DMSTranslate::TranslateItem((DMSParabolaFocusOnLinePoint *)m_432, ItemToBase(m_436, center), (DMSParabolaFocusOnLinePoint *)m_432, kind, x, y);
        }
        break;
    case 64:
        if (link) {
            DMSParabolaFocusLine *copy = MakeNewParabolaFocusLine();
            m_424->Relate((DMSParabolaFocusLine *)m_432, ItemToBase(m_436, center), copy, kind, a, b);
        } else {
            DMSTranslate::TranslateItem((DMSParabolaFocusLine *)m_432, ItemToBase(m_436, center), (DMSParabolaFocusLine *)m_432, kind, x, y);
        }
        break;
    case 65:
        if (link) {
            DMSHyperbolaFocusOnPoint *copy = MakeNewHyperbolaFocusOnPoint();
            m_424->Relate((DMSHyperbolaFocusOnPoint *)m_432, ItemToBase(m_436, center), copy, kind, a, b);
        } else {
            DMSTranslate::TranslateItem((DMSHyperbolaFocusOnPoint *)m_432, ItemToBase(m_436, center), (DMSHyperbolaFocusOnPoint *)m_432, kind, x, y);
        }
        break;
    case 66:
        if (link) {
            DMSHyperbolaFocusLenght *copy = MakeNewHyperbolaFocusLenght();
            m_424->Relate((DMSHyperbolaFocusLenght *)m_432, ItemToBase(m_436, center), copy, kind, a, b);
        } else {
            DMSTranslate::TranslateItem((DMSHyperbolaFocusLenght *)m_432, ItemToBase(m_436, center), (DMSHyperbolaFocusLenght *)m_432, kind, x, y);
        }
        break;
    case 67:
        if (link) {
            DMSFunctionConic *conic = (DMSFunctionConic *)m_432;
            DMSFunctionConic *copy = new DMSFunctionConic(m_52);
            copy->setFunctionConicStr(conic->m_1892);
            QString name = conic->dmsName() + "'";
            while (nameCollionCheck(name))
                name += QString("'");
            copy->setDmsNameStr(name);
            copy->setDmsHide(true);
            copy->drawFunctionConic();
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(copy);
            m_424->Relate((DMSFunctionConic *)m_432, ItemToBase(m_436, center), copy, kind, a, b);
        } else {
            DMSTranslate::TranslateItem((DMSFunctionConic *)m_432, ItemToBase(m_436, center), (DMSFunctionConic *)m_432, kind, x, y);
        }
        break;
    case 68:
        if (link) {
            DMSFunction *function = (DMSFunction *)m_432;
            DMSFunction *copy = new DMSFunction(m_52);
            copy->setDmsColor(s_dmsColors[m_76 % 10]);
            m_76++;
            copy->setExpress(function->GetExpress());
            copy->setVisible(true);
            copy->drawfunction();
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(copy);
            copy->setDmsNameStr(copy->GetExpress() + "'");
            copy->setDmsHideName(false);
            m_424->Relate((DMSFunction *)m_432, ItemToBase(m_436, center), copy, kind, a, b);
        } else {
            DMSTranslate::TranslateItem((DMSFunction *)m_432, ItemToBase(m_436, center), (DMSFunction *)m_432, kind, x, y);
        }
        break;
    case 69:
        if (link) {
            DMSPoint *point1 = MakeUnMovePoint(QPoint(0, 0), ((DMSThreePointsBow *)m_432)->m_380);
            DMSPoint *point2 = MakeUnMovePoint(QPoint(0, 1), ((DMSThreePointsBow *)m_432)->m_384);
            DMSPoint *point3 = MakeUnMovePoint(QPoint(0, 2), ((DMSThreePointsBow *)m_432)->m_388);
            DMSThreePointsBow *copy = new DMSThreePointsBow(m_52);
            copy->setFirstPoint(point1);
            copy->setSecondPoint(point2);
            copy->setThirdPoint(point3);
            copy->setDmsHide(true);
            QString name = ItemToBase(m_432, 0)->dmsName();
            QString newName = name;
            if (!(name.find("(") + name.find(")") < 0)) {
                while (nameCollionCheck(newName))
                    newName += QString("'");
            } else {
                newName = "(" + name + ")'";
                while (nameCollionCheck(newName))
                    newName += QString("'");
            }
            copy->setDmsNameStr(newName);
            copy->drawBow();
            copy->setDmsHideName(false);
            copy->setDms80(0);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(copy);
            copy->show();
            m_424->Relate((DMSThreePointsBow *)m_432, ItemToBase(m_436, center), copy, kind, a, b);
        } else {
            DMSTranslate::TranslateItem((DMSThreePointsBow *)m_432, ItemToBase(m_436, center), (DMSThreePointsBow *)m_432, kind, x, y);
        }
        break;
    case 70:
        if (link) {
            DMSRegion *copy = ((DMSRegion *)m_432)->getCopy();
            copy->drawregion();
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(copy);
            copy->show();
            m_424->Relate((DMSRegion *)m_432, ItemToBase(m_436, center), copy, kind, a, b);
        } else {
            DMSTranslate::TranslateItem((DMSRegion *)m_432, ItemToBase(m_436, center), (DMSRegion *)m_432, kind, x, y);
        }
        break;
    }
    if (m_52)
        m_52->update();
    if (link && m_pDMSObjectList)
        m_pDMSObjectList->addToList(m_424);
    m_424 = 0;
}

void DMSHandle::ShowTranslateDlg(QPoint pt, int mode, QString text)
{
    m_48->move(pt.x(), pt.y());
    if ((int)m_372.count() == 0) {
        doSelectionByPick(pt, true);
        if (m_52)
            m_52->update();
        return;
    }
    QCanvasItem *item;
    if (m_80 == 2050)
        item = online(pt);
    else
        item = onpoint(pt);
    if (!item)
        return;
    if ((int)m_372.count() == 1 && item == m_372.at(0)) {
        QMessageBox::warning(0, QObject::tr("注意"), QObject::tr("不允许选取物体本身进行变换。"));
        return;
    }
    if ((int)m_372.count() == 1 && m_80 == 2050 && (m_372.at(0)->rtti() == 0xc50 || m_372.at(0)->rtti() == 0x650) && item != m_492 && item != m_496) {
        QMessageBox::warning(0, QObject::tr("注意"), QObject::tr("函数图象只能关于X轴或Y轴对称!"));
        return;
    }
    if ((int)m_372.count() == 1 && m_80 == 2049) {
        if ((m_372.at(0)->rtti() == 0xc50 || m_372.at(0)->rtti() == 0x650) && item != m_488) {
            QMessageBox::warning(0, QObject::tr("注意"), QObject::tr("函数图象只能关于原点对称!"));
            return;
        }
    }
    m_436 = item;
    TranslateDlg *dialog = new TranslateDlg(m_pMainWin, 0, true);
    QString sender;
    QString refer;
    if ((int)m_372.count() == 1) {
        m_432 = m_372.at(0);
        sender = ItemToBase(m_432, 0)->dmsName();
    }
    if (sender == "")
        sender = "未命名";
    refer = GetMyIndex(m_436) == 10 ? ((DMSPoint *)m_436)->dmsName() : ((DMSLine *)m_436)->dmsName();
    if (refer == "")
        refer = "未命名";
    double value = dialog->ShowMe(QObject::tr(sender.latin1()), QObject::tr(refer.latin1()), mode, text);
    bool link = dialog->m_248->isChecked();
    QString a = dialog->m_252;
    QString b = dialog->m_256;
    if (!link) {
        again:
        for (int i = 0; i < (int)m_372.count(); i++) {
            if (!CheckItemMoveable(m_372.at(i)) || ItemToBase(m_372.at(i), 0)->dms80() == 0) {
                m_372.remove(i);
                qDebug("one found.");
                goto again;
            } else if ((m_372.at(i)->rtti() & 0xff00) == 0x300) {
                DMSPoint *point = (DMSPoint *)m_372.at(i);
                if (point->m_412 == 0 || point->m_416) {
                    m_372.remove(i);
                    goto again;
                }
            }
        }
        if ((int)m_372.count() == 0)
            QMessageBox::information(0, QObject::tr("提示"), QObject::tr("所选物体无法移动。"));
        Tran_Check_ReCord = true;
        RootList.clear();
    }
    RootList.clear();
    CopyList.clear();
    bool done = false;
    for (int i = 0; i < (int)m_372.count(); i++) {
        m_432 = m_372.at(i);
        if (m_432 != m_436 && value > 0) {
            TranslateItem((GetMyIndex(m_432) * 100 + GetMyIndex(m_436)) * 10 + mode, link, a, b);
            done = true;
        }
    }
    if (done && iRecordFlag == 1) {
        DMSRecordItem *record = new DMSRecordItem(6, "TranslateDlg");
        record->m_8.push_back(QString("Translate"));
        record->m_8.push_back(QString(link ? "1" : "0"));
        record->m_8.push_back(QString(a));
        record->m_8.push_back(QString(b));
        m_pRecordObj->addCurrOperObj(record);
    }
    Tran_Check_ReCord = false;
    if (m_52)
        m_52->update();
    delete dialog;
    RecoverState();
}

// the pen goes down: each tool has its own steps, counted in m_40
void DMSHandle::DmsMousePressEvent(QPoint pt)
{
    m_pRecordObj->addCurrOperObj(5, "MousePressEvent", pt.x(), pt.y());
    QCanvasItemList list;
    SelectedRect = QRect(pt.x() - 4, pt.y() - 4, 8, 8);
    m_472 = 0;
    if (DMSTangramDlg::currentObj) {
        QCanvasItemList items = m_52->collisions(SelectedRect);
        for (QCanvasItemList::Iterator it = items.begin(); it != items.end(); ++it) {
            if ((*it)->rtti() == 0x740) {
                m_460 = (DMSRegion *)*it;
                if (m_80 != 1816)
                    m_460->AnimateFocus(2, 300);
                break;
            }
        }
    }
    switch (m_80) {
    case 2560: {
        QCanvasItemList items = m_52->collisions(SelectedRect);
        for (QCanvasItemList::Iterator it = items.begin(); it != items.end(); ++it) {
            if (((*it)->rtti() & 0xff00) == 0x300) {
                if (((DMSPoint *)*it)->m_412 == 1) {
                    m_472 = *it;
                    m_64 = pt.x() - dmsInt(m_472->x());
                    m_68 = pt.y() - dmsInt(m_472->y());
                    m_84 = (DMSPoint *)*it;
                    m_84->m_40 = m_84->dmsPen();
                    ((DMSPoint *)m_84)->SetFocus(true);
                    if (m_52)
                        m_52->update();
                    return;
                }
            }
        }
        m_472 = 0;
        break;
    }
    case 1793:
        addpolygon(pt);
        if (m_52)
            m_52->update();
        break;
    case 513:
        addsegmentpress(pt);
        if (m_52)
            m_52->update();
        break;
    case 514:
        addlinepress(pt);
        if (m_52)
            m_52->update();
        break;
    case 515:
        addraypress(pt, pt.x(), pt.y());
        if (m_52)
            m_52->update();
        break;
    case 516:
        addvectorpress(pt, pt.x(), pt.y());
        if (m_52)
            m_52->update();
        break;
    case 519:
        addparallelvector(pt, pt.x(), pt.y());
        if (m_52)
            m_52->update();
        break;
    case 517:
        addlengthline(pt, pt.x(), pt.y());
        break;
    case 518:
        addparallelline(pt, pt.x(), pt.y());
        if (m_52)
            m_52->update();
        break;
    case 520:
        addperpendicularLine(pt, pt.x(), pt.y());
        if (m_52)
            m_52->update();
        break;
    case 521:
        addperbisectorLine(pt);
        if (m_52)
            m_52->update();
        break;
    case 522:
        addtangentline(pt);
        if (m_52)
            m_52->update();
        break;
    case 523:
    case 524:
        addtangenttwocircleline(pt);
        if (m_52)
            m_52->update();
        break;
    case 525:
        addAngleBisector(pt);
        if (m_52)
            m_52->update();
        break;
    case 526:
        addAngleNBisector(pt);
        if (m_52)
            m_52->update();
        break;
    case 527:
        if (m_40 == 0) {
            clearSelList();
            if (selectdrawpoint(pt))
                m_40++;
        } else if (m_40 == 1) {
            if (selectdrawpoint(pt))
                m_40 = 0;
        }
        if (m_512.count() == 2) {
            m_264 = new DMSMeasurementLine(m_52);
            m_264->setStartPoint((DMSPoint *)m_512.at(0));
            m_264->setEndPoint((DMSPoint *)m_512.at(1));
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_264);
            m_264->setVisible(true);
            m_264->setDmsNameStr(allotName((NameType)1));
        }
        if (m_52)
            m_52->update();
        break;
    case 528:
    case 530:
        if (m_40 == 0) {
            m_272 = new DMSVectorOP(m_52);
            m_272->setFirstPoint(selectpoint(pt));
            m_40 = 1;
        } else if (m_40 != 1) {
            if (m_40 == 2) {
                m_272->setThirdPoint(selectpoint(pt));
                m_272->settype(m_80);
                m_272->setVisible(true);
                m_40 = 0;
                if (m_pDMSObjectList)
                    m_pDMSObjectList->addToList(m_272);
                m_272->setDmsNameStr(allotName(NameVector));
            }
        } else {
            m_272->setSecondPoint(selectpoint(pt));
            m_40 = 2;
        }
        if (m_52)
            m_52->update();
        break;
    case 529:
    case 531:
    case 532:
    case 533:
        if (m_40 == 0) {
            clearSelList();
            m_512.append(selectpoint(pt));
            m_40 = 1;
        } else if (m_40 == 1) {
            m_512.append(selectpoint(pt));
        }
        if (m_512.count() == 2) {
            m_272 = new DMSVectorOP(m_52);
            m_272->setSecondPoint((DMSPoint *)m_512.at(0));
            m_272->setThirdPoint((DMSPoint *)m_512.at(1));
            m_272->settype(m_80);
            m_272->setDmsHideAndEnable(true);
            m_40 = 0;
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_272);
        }
        if (m_52)
            m_52->update();
        break;
    case 534:
    case 545:
        m_272 = new DMSVectorOP(m_52);
        m_272->settype(m_80);
        m_272->setVisible(true);
        m_84 = selectpoint(pt);
        m_272->setSecondPoint((DMSPoint *)m_84);
        m_272->setThirdPoint((DMSPoint *)m_84);
        m_272->setDmsHide(true);
        if (m_pDMSObjectList)
            m_pDMSObjectList->addToList(m_272);
        if (m_52)
            m_52->update();
        break;
    case 769:
    case 770:
        addcirclepress(pt, pt.x(), pt.y());
        if (m_52)
            m_52->update();
        break;
    case 771:
        addthreecircle(pt, pt.x(), pt.y());
        if (m_52)
            m_52->update();
        break;
    case 772: {
        DMSDialog *dialog = new DMSDialog(0, m_pMainWin);
        dialog->setCaption(QObject::tr("设置半径"));
        dialog->setLabelText(QObject::tr("请输入圆的半径："));
        if (dialog->exec(0) == 1) {
            if (iRecordFlag == 1) {
                DMSRecordItem *record = new DMSRecordItem(6, "DMSDialog");
                record->m_8.push_back(QString("ContrailCircle"));
                record->m_8.push_back(dialog->getValueVal());
                m_pRecordObj->addCurrOperObj(record);
            }
            if (dialog->m_412 == 2) {
                if (dialog->getValueVal().toDouble() <= 0) {
                    QMessageBox::warning(0, QObject::tr("警告"), QObject::tr("圆的半径不能小于0!"));
                    return;
                }
            }
            DMSConstRadiusCircle *circle = new DMSConstRadiusCircle(m_52);
            circle->m_464 = dialog->m_412 == 2;
            circle->setDmsNameStr(allotName((NameType)2));
            circle->setCenter(selectpoint(pt));
            circle->setDmsHide(true);
            circle->setRadius(dialog->getValueVal());
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(circle);
            m_452 = new DMSCalculate(m_52);
            m_452->m_408 = dialog->m_412 == 2;
            m_452->setQitem(circle);
            m_452->setvariablename("圆" + circle->dmsName() + "半径");
            m_452->setvariableexp(dialog->m_388);
            m_452->setDmsHide(true);
            m_452->setDmsNameStr(allotName(NameCalculate));
            m_452->setDmsHideName(false);
            if (m_52)
                m_52->update();
            variablelist.append(m_452);
            m_pDMSObjectList->addToList(m_452);
            allotmeasureTextPos();
            m_452->m_432 = true;
            m_452->setXY(m_dmeasureTextx, m_dmeasureTexty);
        }
        delete dialog;
        break;
    }
    case 773:
        addtangentcircle(1, pt);
        if (m_52)
            m_52->update();
        break;
    case 774:
        addtangentcircle(2, pt);
        if (m_52)
            m_52->update();
        break;
    case 1026:
        addarcpress(pt, pt.x(), pt.y());
        if (m_52)
            m_52->update();
        break;
    case 1027:
        addthreearc(pt, pt.x(), pt.y());
        if (m_52)
            m_52->update();
        break;
    case 1025:
        addradiusarc(pt);
        if (m_52)
            m_52->update();
        break;
    case 1281:
        addradiusfan(pt);
        if (m_52)
            m_52->update();
        break;
    case 1282:
        addthreefan(pt, pt.x(), pt.y());
        if (m_52)
            m_52->update();
        break;
    case 1537:
        addFiveConic(pt, pt.x(), pt.y());
        if (m_52)
            m_52->update();
        break;
    case 1538:
        addFocusAndOnElliplse(pt);
        if (m_52)
            m_52->update();
        break;
    case 1539:
        addMidAndTopElliplse(pt);
        if (m_52)
            m_52->update();
        break;
    case 1540:
        addFocusAndOnLineParabola(pt);
        if (m_52)
            m_52->update();
        break;
    case 1541:
        addFocusAndLineParabola(pt);
        if (m_52)
            m_52->update();
        break;
    case 1542:
        addThreePointHyperbola(pt);
        if (m_52)
            m_52->update();
        break;
    case 1543:
        addFocusLenghtHyperbola(pt);
        if (m_52)
            m_52->update();
        break;
    case 1794:
        if (m_40 == 0) {
            clearSelList();
            int found = selectdrawpoint(pt);
            if (found)
                m_40 = 1;
        } else if (m_40 == 1) {
            if (issame(pt.x(), pt.y(), (DMSPoint *)m_512.at(0)) == 0 && selectdrawpoint(pt))
                m_40 = 2;
        }
        if (m_512.count() == 2) {
            DMSSetNPDlg *dialog = new DMSSetNPDlg(m_pDMathView);
            if (dialog->exec(0) == 1) {
                if (iRecordFlag == 1) {
                    DMSRecordItem *record = new DMSRecordItem(6, "DMSSetNPDlg");
                    record->m_8.push_back(QString("NPolygon"));
                    record->m_8.push_back(dialog->getNum());
                    m_pRecordObj->addCurrOperObj(record);
                }
                m_420 = new DMSNP(m_52);
                m_420->setCenterPoint((DMSPoint *)m_512.at(0));
                m_420->BindPoint((DMSPoint *)m_512.at(1));
                m_420->setNum(dialog->getNum());
                m_420->ShowMe();
                if (m_pDMSObjectList)
                    m_pDMSObjectList->addToList(m_420);
            }
            if (dialog)
                delete dialog;
            clearSelList();
            m_40 = 0;
        }
        if (m_52)
            m_52->update();
        break;
    case 1795:
    case 1796:
    case 1797:
    case 1798:
        if (m_40 == 0) {
            clearSelList();
            if (selectdrawpoint(pt))
                m_40 = 1;
        } else if (m_40 == 1) {
            if (selectdrawpoint(pt))
                m_40 = 0;
        }
        if (m_512.count() == 2) {
            m_140 = new DMSTriangle(m_52);
            m_140->settype(m_80);
            m_140->setStartPoint((DMSPoint *)m_512.at(0));
            m_140->setSecondPoint((DMSPoint *)m_512.at(1));
            m_140->setDmsHide(true);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_140);
            m_140->m_456 = allotName((NameType)0);
            clearSelList();
            m_40 = 0;
        }
        if (m_52)
            m_52->update();
        break;
    case 1799:
    case 1800:
    case 1801:
    case 1802:
    case 1803:
    case 1804:
        if (m_40 == 0) {
            clearSelList();
            if (selectdrawpoint(pt))
                m_40++;
        } else if (m_40 == 1) {
            if (selectdrawpoint(pt))
                m_40++;
        } else if (m_40 == 2) {
            if (selectdrawpoint(pt))
                m_40 = 0;
        }
        if (m_512.count() == 3) {
            m_40 = 0;
            m_144 = new DMSTriangleWithCenter(m_52);
            m_144->settype(m_80);
            m_144->setStartPoint((DMSPoint *)m_512.at(0));
            m_144->setSecondPoint((DMSPoint *)m_512.at(1));
            m_144->setCalPoint((DMSPoint *)m_512.at(2));
            m_144->setDmsNameStr(allotName((NameType)5));
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_144);
            clearSelList();
        }
        if (m_52)
            m_52->update();
        break;
    case 1816:
        addregion(pt);
        if (m_52)
            m_52->update();
        break;
    case 2049:
        ShowTranslateDlg(pt, 0, "0");
        break;
    case 2050:
        ShowTranslateDlg(pt, 4, "0");
        break;
    case 2051:
        ShowTranslateDlg(pt, 1, "90.0");
        break;
    case 2052:
        ShowTranslateDlg(pt, 2, "1/2");
        break;
    case 2053:
        m_48->move(pt.x(), pt.y());
        if (m_372.count() == 0) {
            doSelectionByPick(pt, true);
            if (m_52)
                m_52->update();
        }
        break;
    case 2057: {
        DMSGuganSetDlg *dialog = new DMSGuganSetDlg(1);
        dialog->SetRoom(0, 360, 45);
        dialog->SetStep(1);
        dialog->SetMoveMode(1);
        dialog->SetShowMode(0);
        if (dialog->exec(0) == 1) {
            if (iRecordFlag == 1) {
                DMSRecordItem *record = new DMSRecordItem(6, "DMSGuganSetDlg");
                record->m_8.push_back(QString("CircleGugan"));
                record->m_8.push_back(QString::number(dialog->getMinIndex()));
                record->m_8.push_back(QString::number(dialog->getMaxIndex()));
                record->m_8.push_back(QString::number(dialog->getStepIndex()));
                record->m_8.push_back(QString::number(dialog->getCurValIndex()));
                record->m_8.push_back(QString::number(dialog->getMoveIndex()));
                record->m_8.push_back(QString::number(dialog->getSizeIndex()));
                m_pRecordObj->addCurrOperObj(record);
            }
            double min = dialog->getIntervalMinX();
            double max = dialog->getIntervalMaxX();
            double step = dialog->getStep();
            double value = dialog->getCurValue();
            int show = dialog->getShowMode();
            DMSPoint *point = selectpoint(pt);
            DMSCircleGugan *gugan = new DMSCircleGugan(m_52);
            gugan->m_488 = AngleToArc(min);
            gugan->m_496 = AngleToArc(max);
            gugan->m_504 = AngleToArc(step);
            gugan->m_476 = show;
            gugan->setAngle(value);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(gugan);
            gugan->setDmsNameStr(allotName(NameAngle));
            gugan->setDmsHideName(false);
            gugan->setAnglePoints(m_52, point);
            gugan->setAangle();
            gugan->show();
        }
        if (dialog)
            delete dialog;
        if (m_52)
            m_52->update();
        break;
    }
    case 2058: {
        DMSGuganSetDlg *dialog = new DMSGuganSetDlg(0);
        dialog->SetRoom(-2, 2, 0);
        dialog->SetStep(0.1);
        dialog->SetMoveMode(0);
        if (dialog->exec(0) == 1) {
            if (iRecordFlag == 1) {
                DMSRecordItem *record = new DMSRecordItem(6, "DMSGuganSetDlg");
                record->m_8.push_back(QString("CircleGugan"));      // vendor quirk: the name of the other scale
                record->m_8.push_back(QString::number(dialog->getMinIndex()));
                record->m_8.push_back(QString::number(dialog->getMaxIndex()));
                record->m_8.push_back(QString::number(dialog->getStepIndex()));
                record->m_8.push_back(QString::number(dialog->getCurValIndex()));
                record->m_8.push_back(QString::number(dialog->getMoveIndex()));
                record->m_8.push_back(QString::number(dialog->getSizeIndex()));
                m_pRecordObj->addCurrOperObj(record);
            }
            double min = dialog->getIntervalMinX();
            double max = dialog->getIntervalMaxX();
            double step = dialog->getStep();
            double value = dialog->getCurValue();
            DMSIntervalStepGugan *gugan = new DMSIntervalStepGugan(m_52);
            gugan->m_536 = dialog->getMoveMode();
            gugan->setDmsNameStr(allotName((NameType)1));
            gugan->setDmsHideName(false);
            pt.setX(30);
            gugan->setGugan(pt, step, min, max);
            gugan->setLength(value);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(gugan);
            gugan->show();
        }
        if (dialog)
            delete dialog;
        if (m_52)
            m_52->update();
        break;
    }
    case 2059:
        m_48->move(pt.x(), pt.y());
        break;
    case 2607:
        m_48->move(pt.x(), pt.y());
        break;
    case 2305:
        addThreePointAngle(pt);
        if (m_52)
            m_52->update();
        break;
    case 2307:
        addTwoPointConstAngle(pt);
        break;
    case 2306:
        addTwoLineAngle(pt);
        if (m_52)
            m_52->update();
        break;
    case 2308:
        addLineConstAngle(pt);
        if (m_52)
            m_52->update();
        break;
    case 2309:
        addMeasureMentAngle(pt);
        if (m_52)
            m_52->update();
        break;
    case 1806:
        addDiamond(pt);
        break;
    case 1810:
        addTrapezoidRA(pt);
        break;
    case 1813:
        if (onregion(pt)) {
            m_268 = new DMSMeasureItem(m_52);
            m_268->setQitem(onregion(pt));
            m_268->settype(m_80);
            m_268->setXY(30, 0);
            m_268->setVisible(true);
            m_268->showMeasurement();
            variablelist.append(m_268);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_268);
            m_268->setDmsNameStr(allotName(NameMeasure));
            m_268->setDmsHideName(false);
            allotmeasureTextPos();
            m_268->m_432 = true;
            m_268->setXY(m_dmeasureTextx, m_dmeasureTexty);
            m_268->setDmsHideName(false);
            DMSMessageBox::s_iAreaType = 1;
        } else if (oncircle(pt)) {
            m_268 = new DMSMeasureItem(m_52);
            m_268->setQitem(oncircle(pt));
            m_268->settype(m_80);
            m_268->setXY(30, 0);
            m_268->setVisible(true);
            m_268->showMeasurement();
            variablelist.append(m_268);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_268);
            m_268->setDmsNameStr(allotName(NameMeasure));
            m_268->setDmsHideName(false);
            allotmeasureTextPos();
            m_268->m_432 = true;
            m_268->setXY(m_dmeasureTextx, m_dmeasureTexty);
            DMSMessageBox::s_iAreaType = 2;
        } else if (onfan(pt)) {
            m_268 = new DMSMeasureItem(m_52);
            m_268->setQitem(onfan(pt));
            m_268->settype(m_80);
            m_268->setXY(30, 0);
            m_268->setVisible(true);
            m_268->showMeasurement();
            variablelist.append(m_268);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_268);
            m_268->setDmsNameStr(allotName(NameMeasure));
            m_268->setDmsHideName(false);
            allotmeasureTextPos();
            m_268->m_432 = true;
            m_268->setXY(m_dmeasureTextx, m_dmeasureTexty);
            DMSMessageBox::s_iAreaType = 3;
        } else if (onBow(pt)) {
            m_268 = new DMSMeasureItem(m_52);
            m_268->setQitem(onBow(pt));
            m_268->settype(m_80);
            m_268->setXY(30, 0);
            m_268->setVisible(true);
            m_268->showMeasurement();
            variablelist.append(m_268);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_268);
            m_268->setDmsNameStr(allotName(NameMeasure));
            m_268->setDmsHideName(false);
            allotmeasureTextPos();
            m_268->m_432 = true;
            m_268->setXY(m_dmeasureTextx, m_dmeasureTexty);
            DMSMessageBox::s_iAreaType = 4;
        }
        if (m_52)
            m_52->update();
        break;
    case 1814:
        if (onregion(pt)) {
            m_268 = new DMSMeasureItem(m_52);
            m_268->setQitem(onregion(pt));
            m_268->settype(m_80);
            m_268->setXY(30, 0);
            m_268->setVisible(true);
            m_268->showMeasurement();
            variablelist.append(m_268);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_268);
            m_268->setDmsNameStr(allotName(NameMeasure));
            m_268->setDmsHideName(false);
            allotmeasureTextPos();
            m_268->m_432 = true;
            m_268->setXY(m_dmeasureTextx, m_dmeasureTexty);
            m_268->setDmsHideName(false);
            DMSMessageBox::s_iPerimeterType = 1;
        } else if (oncircle(pt)) {
            m_268 = new DMSMeasureItem(m_52);
            m_268->setQitem(oncircle(pt));
            m_268->settype(m_80);
            m_268->setXY(30, 0);
            m_268->setVisible(true);
            m_268->showMeasurement();
            variablelist.append(m_268);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_268);
            m_268->setDmsNameStr(allotName(NameMeasure));
            m_268->setDmsHideName(false);
            allotmeasureTextPos();
            m_268->m_432 = true;
            m_268->setXY(m_dmeasureTextx, m_dmeasureTexty);
            DMSMessageBox::s_iPerimeterType = 2;
        } else if (onarc(pt)) {
            m_268 = new DMSMeasureItem(m_52);
            m_268->setQitem(onarc(pt));
            m_268->settype(m_80);
            m_268->setXY(30, 0);
            m_268->setVisible(true);
            m_268->showMeasurement();
            variablelist.append(m_268);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_268);
            m_268->setDmsNameStr(allotName(NameMeasure));
            m_268->setDmsHideName(false);
            allotmeasureTextPos();
            m_268->m_432 = true;
            m_268->setXY(m_dmeasureTextx, m_dmeasureTexty);
            DMSMessageBox::s_iPerimeterType = 3;
        } else if (onfan(pt)) {
            m_268 = new DMSMeasureItem(m_52);
            m_268->setQitem(onfan(pt));
            m_268->settype(m_80);
            m_268->setXY(30, 0);
            m_268->setVisible(true);
            m_268->showMeasurement();
            variablelist.append(m_268);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_268);
            m_268->setDmsNameStr(allotName(NameMeasure));
            m_268->setDmsHideName(false);
            allotmeasureTextPos();
            m_268->m_432 = true;
            m_268->setXY(m_dmeasureTextx, m_dmeasureTexty);
            DMSMessageBox::s_iPerimeterType = 4;
        }
        if (m_52)
            m_52->update();
        break;
    case 1815:
        if (oncircle(pt)) {
            if (((DMSCircle *)oncircle(pt))->rtti() != 0x440) {
                m_268 = new DMSMeasureItem(m_52);
                m_268->setQitem(oncircle(pt));
                m_268->settype(m_80);
                m_268->setXY(30, 0);
                m_268->setVisible(true);
                m_268->showMeasurement();
                variablelist.append(m_268);
                if (m_pDMSObjectList)
                    m_pDMSObjectList->addToList(m_268);
                m_268->setDmsNameStr(allotName(NameMeasure));
                m_268->setDmsHideName(false);
                allotmeasureTextPos();
                m_268->m_432 = true;
                m_268->setXY(m_dmeasureTextx, m_dmeasureTexty);
            }
            DMSMessageBox::s_iRadiusType = 1;
        } else if (onarc(pt)) {
            m_268 = new DMSMeasureItem(m_52);
            m_268->setQitem(onarc(pt));
            m_268->settype(m_80);
            m_268->setXY(30, 0);
            m_268->setVisible(true);
            m_268->showMeasurement();
            variablelist.append(m_268);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_268);
            m_268->setDmsNameStr(allotName(NameMeasure));
            m_268->setDmsHideName(false);
            allotmeasureTextPos();
            m_268->m_432 = true;
            m_268->setXY(m_dmeasureTextx, m_dmeasureTexty);
            DMSMessageBox::s_iRadiusType = 2;
        } else if (onfan(pt)) {
            m_268 = new DMSMeasureItem(m_52);
            m_268->setQitem(onfan(pt));
            m_268->settype(m_80);
            m_268->setVisible(true);
            m_268->showMeasurement();
            variablelist.append(m_268);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_268);
            m_268->setDmsNameStr(allotName(NameMeasure));
            m_268->setDmsHideName(false);
            allotmeasureTextPos();
            m_268->m_432 = true;
            m_268->setXY(m_dmeasureTextx, m_dmeasureTexty);
            DMSMessageBox::s_iRadiusType = 3;
        }
        if (m_52)
            m_52->update();
        break;
    case 1812:
        addTrapezoid(pt);
        break;
    case 1808:
        addRectangle(pt);
        break;
    case 1807:
        addSquare(pt);
        break;
    case 1809:
        addTrapezoidIS(pt);
        break;
    case 1805:
        addParallelogram(pt);
        break;
    case 535:
        m_96 = online(pt);
        if (m_96 && (m_96->rtti() & 0xfff0) != 0x520 && (m_96->rtti() & 0xfff0) != 0x570) {
            m_268 = new DMSMeasureItem(m_52);
            m_268->setQitem(m_96);
            m_268->settype(m_80);
            m_268->setVisible(true);
            m_268->showMeasurement();
            variablelist.append(m_268);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_268);
            m_268->setDmsNameStr(allotName(NameMeasure));
            m_268->setDmsHideName(false);
            allotmeasureTextPos();
            m_268->m_432 = true;
            m_268->setXY(m_dmeasureTextx, m_dmeasureTexty);
            if (m_52)
                m_52->update();
        }
        break;
    case 1029:
        if (onarc(pt)) {
            m_268 = new DMSMeasureItem(m_52);
            m_268->setQitem(onarc(pt));
            m_268->settype(m_80);
            m_268->setVisible(true);
            m_268->showMeasurement();
            variablelist.append(m_268);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_268);
            m_268->setDmsNameStr(allotName(NameMeasure));
            m_268->setDmsHideName(false);
            allotmeasureTextPos();
            m_268->m_432 = true;
            m_268->setXY(m_dmeasureTextx, m_dmeasureTexty);
        } else if (onfan(pt)) {
            m_268 = new DMSMeasureItem(m_52);
            m_268->setQitem(onfan(pt));
            m_268->settype(m_80);
            m_268->setXY(30, 0);
            m_268->setVisible(true);
            m_268->showMeasurement();
            variablelist.append(m_268);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_268);
            m_268->setDmsNameStr(allotName(NameMeasure));
            m_268->setDmsHideName(false);
            allotmeasureTextPos();
            m_268->m_432 = true;
            m_268->setXY(m_dmeasureTextx, m_dmeasureTexty);
        }
        if (m_52)
            m_52->update();
        break;
    case 536:
        if (onsegment(pt) && onsegment(pt)->rtti() != 0x540) {
            m_268 = new DMSMeasureItem(m_52);
            m_268->setQitem(onsegment(pt));
            m_268->settype(m_80);
            m_268->setVisible(true);
            m_268->showMeasurement();
            variablelist.append(m_268);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_268);
            m_268->setDmsNameStr(allotName(NameMeasure));
            m_268->setDmsHideName(false);
            allotmeasureTextPos();
            m_268->m_432 = true;
            m_268->setXY(m_dmeasureTextx, m_dmeasureTexty);
        }
        if (m_52)
            m_52->update();
        break;
    case 537:
        if (m_40 == 0) {
            clearSelList();
            if (onpoint(pt)) {
                m_512.append((DMSPoint *)onpoint(pt));
                m_40 = 1;
            } else if (online(pt)) {
                m_512.append((DMSLine *)online(pt));
                m_40 = 1;
            }
        } else if (m_40 == 1) {
            if ((m_512.at(0)->getRTTI() & 0xff00) == 0x300) {
                if (onpoint(pt)) {
                    m_512.append((DMSPoint *)onpoint(pt));
                    m_40 = 0;
                } else if (online(pt)) {
                    m_512.append((DMSLine *)online(pt));
                    m_40 = 0;
                }
            } else if ((m_512.at(0)->getRTTI() & 0xff00) == 0x500) {
                if (onpoint(pt)) {
                    m_512.append((DMSPoint *)onpoint(pt));
                    m_40 = 0;
                }
            }
        }
        if (m_512.count() == 2) {
            m_444 = new DMSMeasureTwoItem(m_52);
            if ((m_512.at(0)->getRTTI() & 0xff00) == 0x300)
                m_444->setFirstitem((DMSPoint *)m_512.at(0));
            else
                m_444->setFirstitem((DMSLine *)m_512.at(0));
            if ((m_512.at(1)->getRTTI() & 0xff00) == 0x500)
                m_444->setSeconditem((DMSLine *)m_512.at(1));
            else
                m_444->setSeconditem((DMSPoint *)m_512.at(1));
            m_444->settype(m_80);
            m_444->showMeasurement();
            m_444->setVisible(true);
            variablelist.append(m_444);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_444);
            m_444->setDmsNameStr(allotName(NameMeasure));
            m_444->setDmsHideName(false);
            m_40 = 0;
            allotmeasureTextPos();
            m_444->m_432 = true;
            m_444->setXY(m_dmeasureTextx, m_dmeasureTexty);
            clearSelList();
        }
        if (m_52)
            m_52->update();
        break;
    case 538:
        if (m_40 == 0) {
            clearSelList();
            if (onsegment(pt)) {
                m_512.append((DMSLine *)onsegment(pt));
                m_40 = 1;
            }
        } else if (m_40 == 1) {
            if (onsegment(pt)) {
                m_512.append((DMSLine *)onsegment(pt));
                m_40 = 2;
            }
        }
        if (m_512.count() == 2) {
            m_444 = new DMSMeasureTwoItem(m_52);
            m_444->setFirstitem((DMSLine *)m_512.at(0));
            m_444->settype(m_80);
            m_444->setSeconditem((DMSLine *)m_512.at(1));
            m_444->setVisible(true);
            m_444->showMeasurement();
            variablelist.append(m_444);
            m_40 = 0;
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_444);
            m_444->setDmsNameStr(allotName(NameMeasure));
            m_444->setDmsHideName(false);
            allotmeasureTextPos();
            m_444->m_432 = true;
            m_444->setXY(m_dmeasureTextx, m_dmeasureTexty);
            clearSelList();
        }
        if (m_52)
            m_52->update();
        break;
    case 2313:
        if (m_40 == 0) {
            clearSelList();
            m_96 = 0;
            m_96 = online(pt);
            if (m_96 && (m_96->rtti() & 0xfff0) == 0x510) {
                m_512.append((DMSLine *)online(pt));
                m_40 = 1;
            }
        } else if (m_40 == 1) {
            m_96 = online(pt);
            if (m_96 && (m_96->rtti() & 0xfff0) == 0x510) {
                m_512.append((DMSLine *)online(pt));
                m_40 = 2;
            }
        }
        if (m_512.count() == 2) {
            m_444 = new DMSMeasureTwoItem(m_52);
            m_444->setFirstitem((DMSLine *)m_512.at(0));
            m_444->settype(m_80);
            m_444->setSeconditem((DMSLine *)m_512.at(1));
            m_444->setVisible(true);
            m_444->showMeasurement();
            variablelist.append(m_444);
            m_40 = 0;
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_444);
            m_444->setDmsNameStr(allotName(NameMeasure));
            m_444->setDmsHideName(false);
            allotmeasureTextPos();
            m_444->m_432 = true;
            m_444->setXY(m_dmeasureTextx, m_dmeasureTexty);
            clearSelList();
        }
        if (m_52)
            m_52->update();
        break;
    case 539:
        addperpendicularSegment(pt, pt.x(), pt.y());
        if (m_52)
            m_52->update();
        break;
    case 540:
        addparallelSegment(pt, pt.x(), pt.y());
        if (m_52)
            m_52->update();
        break;
    case 541:
        AddLineLabel(pt);
        break;
    case 542:
        AddLineLabel1L(pt);
        break;
    case 257:
        addfreePoint(pt);
        if (m_52)
            m_52->update();
        break;
    case 266:
        addObjectPoint(pt);
        break;
    case 260:
        addmiddlePoint(pt);
        if (m_52)
            m_52->update();
        break;
    case 259:
        addratioPoint(pt);
        if (m_52)
            m_52->update();
        break;
    case 263:
        ShowRelatePoint(pt);
        if (m_52)
            m_52->update();
        break;
    case 262:
        ShowIntersectPoint(pt);
        break;
    case 264:
    case 265:
        m_84 = (DMSPoint *)onpoint(pt);
        if (m_84 && ((DMSPoint *)m_84)->rtti() != 0x303) {
            m_268 = new DMSMeasureItem(m_52);
            m_268->setQitem((DMSPoint *)m_84);
            m_268->settype(m_80);
            m_268->setVisible(true);
            m_268->showMeasurement();
            variablelist.append(m_268);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_268);
            m_268->setDmsNameStr(allotName(NameMeasure));
            m_268->setDmsHideName(false);
            allotmeasureTextPos();
            m_268->m_432 = true;
            m_268->setXY(m_dmeasureTextx, m_dmeasureTexty);
        }
        if (m_52)
            m_52->update();
        break;
    case 2564:
        if (onText(pt)) {
            m_440 = onText(pt);
            CDInputDialog *dialog = new CDInputDialog(((QCanvasText *)m_440)->text(), 0, m_pMainWin, "", true);
            dialog->SetCaption(QObject::tr("输入文字"));
            dialog->SetLabel(QTextCodec::codecForName("GBK")->toUnicode(""));
            dialog->setIm(31, 1);
            if (dialog->exec(0) == 1) {
                if (iRecordFlag == 1) {
                    DMSRecordItem *record = new DMSRecordItem(6, "CDInputDialog");
                    record->m_8.push_back(QString("InsertText"));
                    record->m_8.push_back(dialog->m_220->text());
                    m_pRecordObj->addCurrOperObj(record);
                }
                QString text = dialog->m_220->text();
                ((QCanvasText *)m_440)->setText(text);
            }
            if (dialog)
                delete dialog;
        } else {
            CDInputDialog *dialog = new CDInputDialog("", 0, m_pMainWin, "", true);
            dialog->SetCaption(QObject::tr("输入文字"));
            dialog->SetLabel(QTextCodec::codecForName("GBK")->toUnicode(""));
            dialog->setIm(31, 1);
            if (dialog->exec(0) == 1) {
                if (iRecordFlag == 1) {
                    DMSRecordItem *record = new DMSRecordItem(6, "CDInputDialog");
                    record->m_8.push_back(QString("InsertText"));
                    record->m_8.push_back(dialog->m_220->text());
                    m_pRecordObj->addCurrOperObj(record);
                }
                QString text = dialog->m_220->text();
                m_440 = new DMSText(m_52);
                ((DMSText *)m_440)->setXY(pt.x(), pt.y());
                ((DMSText *)m_440)->setDmsHide(true);
                ((DMSText *)m_440)->setText(text);
                if (m_pDMSObjectList)
                    m_pDMSObjectList->addToList((DMSText *)m_440);
                ((DMSText *)m_440)->setDmsNameStr(allotName(NameMeasure));
                ((DMSText *)m_440)->setDmsHideName(false);
            }
            if (dialog)
                delete dialog;
        }
        if (m_52)
            m_52->update();
        break;
    case 2565: {
        QString file = openImageDialog();
        if (file.length() != 0 && "" != file) {
            DMSImageDialog *dialog = new DMSImageDialog(file, m_pDMathView);
            dialog->show();
            if (dialog->exec(0) == 1) {
                DMSImage *image = new DMSImage(m_52);
                image->loadImage(dialog->m_240);
                image->setX(pt.x());
                image->setY(pt.y());
                image->setDmsNameStr(allotName(NameImage));
                image->setDmsHideName(false);
                image->setDmsHide(true);
                if (m_pDMSObjectList)
                    m_pDMSObjectList->addToList(image);
            }
            delete dialog;
        }
        if (m_52)
            m_52->update();
        break;
    }
    case 2602:
        m_476 = pt;
        break;
    case 2569:
        m_476 = pt;
        break;
    case 2570:
        m_504->Zoomin();
        zoom();
        if (m_52)
            m_52->update();
        break;
    case 2571:
        m_504->Zoomout();
        zoom();
        if (m_52)
            m_52->update();
        break;
    case 2578:
        m_84 = 0;
        m_96 = 0;
        m_456 = 0;
        m_472 = onpoint(pt);
        if (!m_472)
            m_472 = online(pt);
        if (!m_472)
            m_472 = onregion(pt);
        if (m_472) {
            m_64 = pt.x() - dmsInt(m_472->x());
            m_68 = pt.y() - dmsInt(m_472->y());
        }
        break;
    case 2060:
    case 2579:
    case 2587:
        RecoverState();
        if (doSelectionByPick(pt, false)) {
            QCanvasItem *item = m_372.at(0);
            m_64 = pt.x() - dmsInt(item->x());
            m_68 = pt.y() - dmsInt(item->y());
            m_472 = item;
            if (item->rtti() == 0x740) {
                m_460 = m_456 = (DMSRegion *)m_472;
                m_472 = 0;
                QList<DMSBaseAttribute> relations = m_456->dmsRelations();
                for (int i = 0; i < (int)m_456->dmsRelations().count(); i++) {
                    if (relations.at(i)->getRTTI() == 0xc20 && (DMSRegion *)((DMSLink *)relations.at(i))->m_400 == m_456)
                        ((DMSLink *)relations.at(i))->m_364 = false;
                }
            }
            return;
        } else {
            QCanvasItemList items = m_52->collisions(SelectedRect);
            for (QCanvasItemList::Iterator it = items.begin(); it != items.end(); ++it) {
                if (((*it)->rtti() & 0xff00) == 0xa00 || ((*it)->rtti() & 0xff00) == 0xb00 || (*it)->rtti() == 0xc97 || (*it)->rtti() == 0xb03 || (*it)->rtti() == 0xb04) {
                    m_472 = *it;
                    m_64 = pt.x() - dmsInt(m_472->x());
                    m_68 = pt.y() - dmsInt(m_472->y());
                    if (m_52)
                        m_52->update();
                    return;
                }
            }
        }
        m_472 = 0;
        break;
    case 2566:
        addMoveObject(pt, pt.x(), pt.y());
        if (m_52)
            m_52->update();
        break;
    case 2573:
        delSelectedObject(pt);
        if (m_52)
            m_52->update();
        break;
    case 2577: {
        QCanvasItemList items = m_52->collisions(SelectedRect);
        for (QCanvasItemList::Iterator it = items.begin(); it != items.end(); ++it) {
            if (((*it)->rtti() & 0xff00) == 0x300) {
                DMSSetNPDlg *dialog = new DMSSetNPDlg(m_pDMathView);
                dialog->setCaption(QObject::tr("复数开N次方根"));
                dialog->setRootFlag(true);
                if (dialog->exec(1) == 1) {
                    if (iRecordFlag == 1) {
                        DMSRecordItem *record = new DMSRecordItem(6, "DMSSetNPDlg");
                        record->m_8.push_back(QString("PluralNRoot"));
                        record->m_8.push_back(dialog->getNum());
                        m_pRecordObj->addCurrOperObj(record);
                    }
                    ((DMSPoint *)*it)->setDmsColor(Qt::red);
                    int n = dialog->getNum().toInt();
                    DMSPluralNRoot *root = new DMSPluralNRoot(m_52);
                    root->produceNRoot((DMSPoint *)*it, n);
                    if (m_pDMSObjectList)
                        m_pDMSObjectList->addToList(root);
                    root->drawPluralNRoot();
                    root->show();
                }
                delete dialog;
                break;
            }
        }
        if (m_52)
            m_52->update();
        break;
    }
    case 2310:
        addAngleMark(pt);
        if (m_52)
            m_52->update();
        break;
    case 2311:
        addDoubleArcAngleMark(pt);
        if (m_52)
            m_52->update();
        break;
    case 2312:
        addRightArcAngleMark(pt);
        if (m_52)
            m_52->update();
        break;
    case 2314:
        addMeasureMentAcuteAngle(pt);
        if (m_52)
            m_52->update();
        break;
    case 543:
    case 544:
        if (m_40 == 0) {
            clearSelList();
            m_112 = (DMSVector *)onvector(pt);
            if (m_112) {
                m_512.append(m_112);
                m_112->SetFocus(true);
                m_40 = 1;
            }
        } else if (m_40 == 1) {
            m_112 = (DMSVector *)onvector(pt);
            if (m_112) {
                m_512.append(m_112);
                m_40 = 0;
            }
        }
        if (m_512.count() == 2) {
            m_464 = new DMSVectorAddMinus(m_52);
            m_464->setFirstVector((DMSVector *)(DMSLine *)m_512.at(0));
            m_464->setSecondVector((DMSVector *)(DMSLine *)m_512.at(1));
            m_464->settype(m_80);
            m_464->setVisible(true);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(m_464);
            m_464->setDmsNameStr(allotName(NameVector));
            m_464->AnimateFocus(animatetime, 100);
            clearSelList();
        }
        if (m_52)
            m_52->update();
        break;
    case 2594: {
        DMSPntItrDlg *dialog = new DMSPntItrDlg(0, 0, false);
        DMSPoint *first = 0;
        QCanvasItem *item = onpoint(pt);
        if (item) {
            first = (DMSPoint *)item;
            if (first)
                dialog->setPoint(first);
        }
        dialog->showMaximized();
        if (dialog->exec(1) != 1) {
            delete dialog;
            return;
        }
        bool haveX = false;
        bool haveY = false;
        bool haveN = false;
        for (int i = 0; i < (int)variablelist.count(); i++) {
            if (((DMSVariables *)variablelist.at(i))->variableName() == "Xn")
                haveX = true;
            if (((DMSVariables *)variablelist.at(i))->variableName() == "Yn")
                haveY = true;
            if (((DMSVariables *)variablelist.at(i))->variableName() == "n")
                haveN = true;
        }
        if (!haveX) {
            DMSVariables *variable = new DMSVariables(m_52);
            variable->m_408 = false;
            variable->setvariablename("Xn");
            variable->setvariableexp("0");
            variable->setVisible(false);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(variable);
            variable->setDmsNameStr(allotName(NameCalculate));
            variable->setDmsHideAndEnable(false);
            variable->setDmsHideName(false);
            allotmeasureTextPos();
            variable->m_432 = true;
            variable->setXY(0, 0);
            variablelist.append(variable);
            qDebug("X added.");
        }
        if (!haveY) {
            DMSVariables *variable = new DMSVariables(m_52);
            variable->m_408 = false;
            variable->setvariablename("Yn");
            variable->setvariableexp("0");
            variable->setVisible(false);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(variable);
            variable->setDmsNameStr(allotName(NameCalculate));
            variable->setDmsHideAndEnable(false);
            variable->setDmsHideName(false);
            variable->setXY(0, 10);
            variablelist.append(variable);
            qDebug("Y added.");
        }
        if (!haveN) {
            DMSVariables *variable = new DMSVariables(m_52);
            variable->m_408 = false;
            variable->setvariablename("n");
            variable->setvariableexp("0");
            variable->setVisible(false);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(variable);
            variable->setDmsNameStr(allotName(NameCalculate));
            variable->setDmsHideAndEnable(false);
            variable->setDmsHideName(false);
            variable->setXY(0, 20);
            variablelist.append(variable);
            qDebug("n added.");
        }
        double x = dialog->m_228->text().toDouble();
        double y = dialog->m_232->text().toDouble();
        int count = dialog->m_224->value();
        bool shown = dialog->m_240->isChecked();
        delete dialog;
        if (count == -1)
            return;
        if (m_52)
            m_52->update();
        DMSDialog *expression = new DMSDialog(3, m_pMainWin);
        expression->setCaption(QObject::tr("点列迭代表达式:"));
        expression->setLabelName(QTextCodec::codecForName("GBK")->toUnicode("   Xn+1:"));
        expression->setLabelText(QTextCodec::codecForName("GBK")->toUnicode("   Yn+1："));
        expression->setFixedSize(gScreenWidth, gScreenHeight);
        expression->showMaximized();
        expression->RedirectXBtn("n");
        if (expression->exec(1) == 1) {
            if (!first) {
                first = new DMSPoint(m_52);
                first->setXY(XtoScreenX(x), YtoScreenY(y), true);
                first->setDmsHide(true);
                first->setDmsNameStr(allotName((NameType)0));
                if (m_pDMSObjectList)
                    m_pDMSObjectList->addToList(first);
            }
            DMSPntIterate *iterate = new DMSPntIterate(m_52);
            iterate->m_408 = first;
            first->AddToList(iterate);
            iterate->setExpressionX(expression->getValueName());
            iterate->setExpressionY(expression->getValueVal());
            iterate->m_364 = shown;
            iterate->m_412 = count;
            iterate->setDmsNameStr(allotName((NameType)0));
            iterate->setDmsHideName(false);
            if (iterate->m_364) {
                for (int i = 0; i < iterate->m_412; i++) {
                    DMSUnMovePoint *point = new DMSUnMovePoint(m_52);
                    if (point) {
                        point->setXY(0, 0, true);
                        point->setDmsHide(true);
                        point->m_412 = 0;
                        point->setDmsNameStr(iterate->dmsName() + "-" + QString::number(i + 1));
                        point->setDmsHideName(false);
                        iterate->m_368.append(point);
                    } else {
                        QMessageBox::warning(0, QObject::tr("警告"), QObject::tr("对象构建失败，\n可能是内存不足所致。"));
                        iterate->m_368.setAutoDelete(true);
                        iterate->m_368.clear();
                        iterate->m_368.setAutoDelete(false);
                        iterate->m_364 = false;
                        qDebug("action rollback.");
                        break;
                    }
                }
            }
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(iterate);
            iterate->setModified(true);
        }
        delete expression;
        if (m_52)
            m_52->update();
        break;
    }
    case 2580: {
        static DMSExpressionText *text;
        static DMSFormulaImage *image;
        static QPoint last(0, 0);
        if (m_40 == 0) {
            onExpressionText(pt, text, image);
            if (text) {
                QColor color = Qt::blue;
                if (text->getItem()->dmsColor() == Qt::blue)
                    color = Qt::black;
                text->setColor(color);
                last = pt;
                m_40 = 1;
                if (m_52)
                    m_52->update();
            }
            if (image) {
                last = pt;
                m_40 = 1;
            }
        } else if (m_40 == 1) {
            if (text) {
                text->ModPos(pt.x() - last.x(), pt.y() - last.y());
                text->movePos();
                text->setColor(text->getItem()->dmsColor());
                text = 0;
                m_40 = 0;
                if (m_52)
                    m_52->update();
            }
            if (image) {
                image->ModPos(pt.x() - last.x(), pt.y() - last.y());
                image->movePos();
                image = 0;
                m_40 = 0;
                if (m_52)
                    m_52->update();
            }
        }
        break;
    }
    case 2583: {
        qDebug("222");
        DMSBaseAttribute *object = getSelectedObject(pt);
        qDebug("55");
        if (object) {
            qDebug("ebter");
            object->setDmsHideAndEnable(false);
            object->setDmsHideName(false);
            qDebug(object->dmsName().latin1());
            if ((m_492 && (DMSBaseAttribute *)m_492 == object) || (m_496 && (DMSBaseAttribute *)m_496 == object)) {
                setAxes(false);
                repaintAxesAndGrid();
                qDebug("hide Axe");
            }
            m_52->update();
            return;
        }
        DMSText *text = (DMSText *)onText(pt);
        if (text) {
            text->setDmsHideAndEnable(false);
            text->setDmsHideName(false);
            m_52->update();
        } else {
            DMSImage *image = (DMSImage *)onImage(pt);
            if (image) {
                image->setDmsHideAndEnable(false);
                image->setDmsHideName(false);
                m_52->update();
            }
        }
        break;
    }
    case 2582: {
        DMSBaseAttribute *object = getSelectedObject(pt);
        if (object) {
            if (object->getRTTI() == 0xc50)
                ((DMSFunction *)object)->setFunctionShowNaneEnable(false);
            else
                object->setDmsHideName(false);
            m_52->update();
        }
        break;
    }
    case 2576:
        if (m_40 == 0) {
            QCanvasItemList items = m_52->collisions(SelectedRect);
            QList<QCanvasItem> found;
            m_484 = 0;
            int count = onlineandpoint(pt, found);
            if (found.remove(m_488))
                count--;
            if (found.remove(m_492))
                count--;
            if (found.remove(m_496))
                count--;
            if (count == 1) {
                QCanvasItem *item = found.at(0);
                int kind = item->rtti() & 0xff00;
                if (kind == 0x300)
                    m_484 = (DMSPoint *)item;
                else if (kind == 0x500)
                    m_484 = (DMSLine *)item;
                if (m_484 && m_484->dmsNameItem()) {
                    ((QCanvasText *)m_484->dmsNameItem())->setColor(Qt::magenta);
                    m_40 = 1;
                }
            } else if (count > 0) {
                DMSNamePosDlg *dialog = new DMSNamePosDlg();
                dialog->setItems(found);
                dialog->displayDLG();
                if (dialog->exec(0) == 1) {
                    m_484 = dialog->m_248;
                    if (m_484 && m_484->dmsNameItem()) {
                        ((QCanvasText *)m_484->dmsNameItem())->setColor(Qt::magenta);
                        m_40 = 1;
                    }
                }
            }
        } else {
            m_484->setDetXY(pt.x(), pt.y());
            ((QCanvasText *)m_484->dmsNameItem())->setColor(Qt::black);
            m_40 = 0;
        }
        if (m_52)
            m_52->update();
        break;
    case 2604:
        addTrace(pt);
        break;
    case 2606:
        addRatioLine(pt);
        break;
    case 2609:
        addMoveButton(pt);
        break;
    case 2600:
        addthreeBow(pt, pt.x(), pt.y());
        if (m_52)
            m_52->update();
        break;
    case 2598:
        addPointLink(pt);
        break;
    }
}

void DMSHandle::DmsMouseReleaseEvent(QPoint pt)
{
    m_pRecordObj->addCurrOperObj(5, "MouseReleaseEvent", pt.x(), pt.y());
    isaliasedLine = 1;
    switch (m_80) {
    case 0xa00:
        if (m_84 || m_88) {
            if ((m_472 && m_472->rtti() == 0x302) || (m_472 && m_472->rtti() == 0x301))
                ((DMSPoint *)m_472)->SetFocus(false);
            if (m_52)
                m_52->update();
        }
        m_88 = 0;
        m_84 = 0;
        m_96 = 0;
        m_456 = 0;
        m_472 = 0;
        return;
    case 2579:
        if (m_456) {
            QList<DMSBaseAttribute> list = m_456->m_180;
            for (int i = 0; i < (int)m_456->dmsRelations().count(); i++) {
                if (list.at(i)->getRTTI() == 0xc20) {
                    DMSLink *link = (DMSLink *)list.at(i);
                    if (m_456 == link->m_400) {
                        double dx = m_456->points().at(0)->m_368 - ((DMSRegion *)link->m_392)->points().at(0)->m_368;
                        double dy = m_456->points().at(0)->m_376 - ((DMSRegion *)link->m_392)->points().at(0)->m_376;
                        link->m_368 = 70703;
                        link->setExpx(QString::number(dx / DmsZoom, 'g', 8));
                        link->setExpy(QString::number(-(dy / DmsZoom), 'g', 8));
                        link->m_364 = true;
                    }
                }
            }
        }
        m_456 = 0;
        m_472 = 0;
        return;
    case 2578:
        if (m_456 && m_472) {
            DMSLink *link = new DMSLink(m_52);
            double dx = m_456->points().at(0)->m_368 - ((DMSRegion *)m_472)->points().at(0)->m_368;
            double dy = m_456->points().at(0)->m_376 - ((DMSRegion *)m_472)->points().at(0)->m_376;
            link->Relate((DMSRegion *)m_472, 0, m_456, 70703, QString::number(dx / DmsZoom, 'g', 8), QString::number(-(dy / DmsZoom), 'g', 8));
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(link);
        } else if (m_96 && m_472) {
            double dx = ((DMSLine *)m_96)->m_416 - ((DMSLine *)m_472)->m_416;
            DMSLink *link = new DMSLink(m_52);
            double dy = ((DMSLine *)m_96)->m_424 - ((DMSLine *)m_472)->m_424;
            link->Relate((DMSLine *)m_472, 0, (DMSLine *)m_96, 20203, QString::number(dx / DmsZoom, 'g', 8), QString::number(-(dy / DmsZoom), 'g', 8));
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(link);
        } else if (m_84 && m_472) {
            double dx = ((DMSPoint *)m_84)->m_368 - ((DMSPoint *)m_472)->m_368;
            DMSLink *link = new DMSLink(m_52);
            double dy = ((DMSPoint *)m_84)->m_376 - ((DMSPoint *)m_472)->m_376;
            link->Relate((DMSPoint *)m_472, 0, m_84, 10103, QString::number(dx / DmsZoom, 'g', 8), QString::number(-(dy / DmsZoom), 'g', 8));
            m_84->setDmsHide(true);
            if (m_pDMSObjectList)
                m_pDMSObjectList->addToList(link);
        }
        m_96 = 0;
        m_84 = 0;
        m_456 = 0;
        m_472 = 0;
        return;
    case 2053:
        qDebug("aa");
        if ((int)m_372.count() != 0) {
            m_511 = false;
            DMSMoveDlg *dialog = new DMSMoveDlg();
            if (dialog->exec(0) == 1) {
                if (iRecordFlag == 1) {
                    DMSRecordItem *record = new DMSRecordItem(6, "DMSMoveDlg");
                    record->m_8.push_back(QString("MoveOffset"));
                    record->m_8.push_back(QString(dialog->m_228->isChecked() ? "1" : "0"));
                    record->m_8.push_back(dialog->m_216->text());
                    record->m_8.push_back(dialog->m_224->text());
                    m_pRecordObj->addCurrOperObj(record);
                }
                int i = 0;
                if (!dialog->m_228->isChecked()) {
                    while (i < (int)m_372.count()) {
                        if (!CheckItemMoveable(m_372.at(i)) || ItemToBase(m_372.at(i), 0)->dms80() == 0) {
                            m_372.remove(i);
                            qDebug("one found.");
                            i = 0;
                            continue;
                        }
                        if ((m_372.at(i)->rtti() & 0xff00) == 0x300) {
                            DMSPoint *point = (DMSPoint *)m_372.at(i);
                            if (point->m_412 == 0 || point->m_416) {
                                m_372.remove(i);
                                i = 0;
                                continue;
                            }
                        }
                        i++;
                    }
                    if ((int)m_372.count() == 0)
                        QMessageBox::information(0, QObject::tr("提示"), QObject::tr("所选物体无法移动。"));
                    Tran_Check_ReCord = true;
                    RootList.clear();
                }
                m_436 = 0;
                RootList.clear();
                CopyList.clear();
                for (i = 0; i < (int)m_372.count(); i++) {
                    m_432 = m_372.at(i);
                    qDebug((ItemToBase(m_432, 0)->dmsName() + ",now:%d").latin1(), i);
                    TranslateItem(GetMyIndex(m_432) * 1000 + 103, dialog->m_228->isChecked(), dialog->m_216->text(), dialog->m_224->text());
                }
                Tran_Check_ReCord = false;
            }
            if (dialog)
                delete dialog;
            RecoverState();
        }
        break;
    case 2049:
    case 2050:
    case 2051:
    case 2052:
        if ((int)m_372.count() != 0)
            m_511 = false;
        break;
    case 2607:
        if ((int)m_372.count() != 0) {
            DMSCtrlButton *button = new DMSCtrlButton(m_52);
            allotmeasureTextPos();
            if (m_dmeasureTexty + 10 >= gDrawHeight - 5)
                allotmeasureTextPos();
            button->m_364->move(m_dmeasureTextx + 3, m_dmeasureTexty);
            m_dmeasureTexty += 10;
            button->m_364->show();
            button->setCtrlType(1);
            button->setDmsNameStr(allotName((NameType)1));
            button->setDmsHideName(false);
            for (uint i = 0; i < m_372.count(); i++) {
                DMSBaseAttribute *object = ItemToBase(m_372.at(i), 0);
                if (object)
                    button->Relate(object);
            }
            m_pDMSObjectList->addToList(button);
            RecoverState();
        }
        break;
    case 2059:
        if (m_372.count() > 1) {
            m_511 = false;
            DMSGroup *group = new DMSGroup(m_52);
            for (int i = 0; i < (int)m_372.count(); i++) {
                if ((m_372.at(i)->rtti() & 0xff00) == 0x300)
                    group->AddToGroup((DMSPoint *)m_372.at(i));
            }
            if (group->points().count() < 2) {
                if (group)
                    delete group;
            } else {
                group->SetMap();
                DMSSetMapDlg *dialog = new DMSSetMapDlg(0, 0, true);
                dialog->move(0, 0);
                dialog->FillData(group);
                bitBlt(m_pDMathView->viewport(), QPoint(dialog->width(), 0), m_pDMathView->viewport(), m_48->rect());
                dialog->exec(0);
                delete dialog;
                group->Iterate(DMSGroup::IterateTimes);
                group->Update();
                if (m_52)
                    m_52->update();
                group->ClearMap();
                if (m_pDMSObjectList)
                    m_pDMSObjectList->addToList(group);
                ShowIterateHandle(group);
            }
        }
        RecoverState();
        break;
    case 2610: {
        QCanvasItemList list = m_52->collisions(SelectedRect);
        DMSBaseAttribute *object = 0;
        for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
            int kind = (*it)->rtti() & 0xff00;
            if (kind == 0x300 || kind == 0x400) {
#ifndef __mips__
                // the vendor takes a circle for a point: 确定 in the dialog then writes through a wrong address
                if (kind == 0x400)
                    object = ItemToBase(*it, 0);
                else
#endif
                object = (DMSPoint *)*it;
                break;
            } else if (kind == 0x500) {
                object = (DMSLine *)*it;
                break;
            }
        }
        if (object) {
            DMSVariableColorDlg *dialog = new DMSVariableColorDlg(object);
            dialog->exec(1);
            if (dialog)
                delete dialog;
        }
        m_472 = 0;
        return;
    }
    default:
        return;
    }
    if (m_48->visible()) {
        m_48->setVisible(false);
        if (m_52)
            m_52->update();
    }
}
