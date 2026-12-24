// The main window: menus, tool buttons, files, and the 技术知识 document.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"

#include <qdatastream.h>
#include <qevent.h>
#include <qfileinfo.h>
#include <qstringlist.h>
#include <stdio.h>
#include <stdlib.h>

#include <qapplication.h>
#include <qbrush.h>
#include <qcombobox.h>
#include <qcstring.h>
#include <qfile.h>
#include <qframe.h>
#include <qiconset.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlistbox.h>
#include <qmainwindow.h>
#include <qmessagebox.h>
#include <qmime.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qregion.h>
#include <qtabbar.h>
#include <qtextcodec.h>
#include <qtextview.h>
#include <qtimer.h>
#include <qvbox.h>
#include <qwsmanager_qws.h>
#include <unistd.h>

#include "dmathview.h"
#include "dms.h"
#include "dms4p.h"
#include "dmsaction.h"
#include "dmsanglemark.h"
#include "dmsarc.h"
#include "dmsaxesandgriditem.h"
#include "dmsbaseattribute.h"
#include "dmscalculate.h"
#include "dmscanvas.h"
#include "dmscartoondlg.h"
#include "dmscircle.h"
#include "dmseditttstextdlg.h"
#include "dmsellipse.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmshandle.h"
#include "dmshyperbola.h"
#include "dmslink.h"
#include "dmsmeasuretwoitem.h"
#include "dmsmessagebox.h"
#include "dmsmuldocdialog.h"
#include "dmsnp.h"
#include "dmsobjectlist.h"
#include "dmsparabola.h"
#include "dmsparameterpoint.h"
#include "dmspopupmenu.h"
#include "dmsrecord.h"
#include "dmsregion.h"
#include "dmsshowwidget.h"
#include "dmsskinbutton.h"
#include "dmsstatemess.h"
#include "dmsstattable.h"
#include "dmsthreepointangle.h"
#include "dmsvectoraddminus.h"
#include "dmswaitingdlg.h"
#include "dmszline.h"
#include "global.h"
#include "mainwindow.h"
#include "nk2waitdialog.h"
#include "nmqdialog.h"
#include "nmqmainwindow.h"
#include "../libnmui/nmfilebrowser.h"
#include "../libnmui/nmsavefiledialog.h"
#include "qpeapplication.h"
#include "windowdecorationinterface.h"
#include <qbuttongroup.h>  // not needed; with it the compiler makes the same code as the vendor's
#include <qpe/noahrootfs.h>

bool isApp;
DMSRecord *m_pRecordObj;
int iRecordFlag;
int iEventRecordFlag;
QString MainWindow::s_strGlobalStr = QString::null;
QString MainWindow::s_workExplain = QString::null;
QString names[12] = {
    "rootMove", "rootpoint", "rootLine", "rootAngle", "rootCircle", "rootConic", "rootTrianble", "rootVector", "rootProtractor", "rootAnimation",
    "rootCursorzoomIn", "CtrlKey"
};
QString rootMenuText[12] = {
    "移动", "点", "线", "角", "圆", "二次曲线", "多边形", "向量", "测量", "动画/变换", "辅助", "快捷操作"
};

static bool s_helpShown;
static NMFileBrowser *s_fileBrowser;
static bool s_openShown;
static int s_buttonCount;

MainWindow::MainWindow(int kind, QWidget *parent, const char *name, WFlags f)
    : NMQMainWindow(parent, name, f)
{
    m_236 = "";
    initUI();
    m_216 = kind;
    if (kind == 1)
        SetCustomButtons(8);
    else if (kind == 2)
        SetCustomButtons(9);
}

MainWindow::MainWindow(QString xml, QString file, QWidget *parent, const char *name, WFlags f)
    : NMQMainWindow(parent, name, f)
{
    m_420 = xml;
    m_236 = QTextCodec::codecForName("GBK")->toUnicode(file.latin1());
    initUI();
    m_444 = true;
}

MainWindow::MainWindow(int index, QString text, QWidget *parent, const char *name, WFlags f)
    : NMQMainWindow(parent, name, f)
{
    m_236 = "";
    m_496 = text;
    m_512 = index;
    initUI();
    initTechUI();
    m_520 = false;
}

MainWindow::MainWindow(bool readOnly, QString file, QWidget *parent, const char *name, WFlags f)
    : NMQMainWindow(parent, name, f)
{
    m_236 = QTextCodec::codecForName("GBK")->toUnicode(file.latin1());
    initUI();
    m_240 = readOnly;
}

void MainWindow::createActions()
{
}

void MainWindow::ShowMoveControl()
{
}

int MainWindow::GetButtonWidth(WindowDecorationInterface::Button button)
{
    if (button == 4 || button == 5 || button == 6)
        return 22;
    if (m_216 == 0) {
        switch (button) {
        case 7:
        case 8:
        case 9:
        case 10:
            return 33;
        }
    } else if (m_216 == 1) {
        switch (button) {
        case 7:
            return 22;
        case 8:
        case 9:
        case 10:
        case 11:
            return 33;
        }
    } else if (m_216 == 2) {
        switch (button) {
        case 7:
        case 8:
            return 22;
        case 9:
        case 10:
        case 11:
        case 12:
            return 33;
        }
    }
    return 0;
}

int MainWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button button)
{
    if (m_216 == 0) {
        if (button == WindowDecorationInterface::ExtraD) {
            if (gScreenFlag == 0)
                return 86;
            if (gScreenFlag == 1)
                return 246;
        }
    } else if (m_216 == 1) {
        if (button == WindowDecorationInterface::ExtraE) {
            if (gScreenFlag == 0)
                return 64;
            if (gScreenFlag == 1)
                return 224;
        }
    } else if (m_216 == 2 && button == WindowDecorationInterface::ExtraF) {
        if (gScreenFlag == 0)
            return 42;
        if (gScreenFlag == 1)
            return 202;
    }
    return 0;
}

void MainWindow::actShowToolBar()
{
    if (m_208->isVisible())
        m_208->hide();
    else
        m_208->show();
}

void MainWindow::showTechButton(bool visible)
{
    if (visible) {
        m_464->show();
        m_468->show();
        m_472->show();
        m_476->show();
        m_480->show();
    } else {
        m_464->hide();
        m_468->hide();
        m_472->hide();
        m_476->hide();
        m_480->hide();
    }
}

void MainWindow::ObjectInterPointClicked()
{
    m_224->drawDMSshape(266);
}

void MainWindow::InequalAreaClicked()
{
    m_224->drawDMSshape(1817);
}

void MainWindow::LineRatioActClicked()
{
    m_224->drawDMSshape(2606);
}

void MainWindow::FunctionTableActClicked()
{
    m_224->drawDMSshape(2605);
}

void MainWindow::actTrace()
{
    m_224->drawDMSshape(2604);
}

void MainWindow::actDeleteObject()
{
    m_224->drawDMSshape(2573);
}

void MainWindow::MoveAxes()
{
    m_224->drawDMSshape(2569);
}

void MainWindow::Zoomout()
{
    m_224->drawDMSshape(2571);
}

void MainWindow::Zoomin()
{
    m_224->drawDMSshape(2570);
}

void MainWindow::AngleNBisectorActClicked()
{
    m_224->drawDMSshape(526);
}

void MainWindow::AngleBisectorActClicked()
{
    m_224->drawDMSshape(525);
}

void MainWindow::PointLinkActClicked()
{
    m_224->drawDMSshape(2598);
}

void MainWindow::PencilClicked()
{
    m_224->drawDMSshape(2602);
}

void MainWindow::CopyActClicked()
{
    m_224->drawDMSshape(2578);
}

void MainWindow::MoveObjActClicked()
{
    m_224->drawDMSshape(2579);
}

void MainWindow::MoveActClicked()
{
    m_224->drawDMSshape(2560);
}

void MainWindow::VectorConjectureClicked()
{
    m_224->drawDMSshape(545);
}

void MainWindow::VectorMinusClicked()
{
    m_224->drawDMSshape(544);
}

void MainWindow::VectorAddActClicked()
{
    m_224->drawDMSshape(543);
}

void MainWindow::PowActClicked()
{
    m_224->drawDMSshape(534);
}

void MainWindow::DivideActClicked()
{
    m_224->drawDMSshape(533);
}

void MainWindow::MultipleActClicked()
{
    m_224->drawDMSshape(532);
}

void MainWindow::MinusVectorAActClicked()
{
    m_224->drawDMSshape(530);
}

void MainWindow::MinusVectorActClicked()
{
    m_224->drawDMSshape(531);
}

void MainWindow::AddVectorAActClicked()
{
    m_224->drawDMSshape(528);
}

void MainWindow::AddVectorActClicked()
{
    m_224->drawDMSshape(529);
}

void MainWindow::MeasureCoordYActClicked()
{
    m_224->drawDMSshape(265);
}

void MainWindow::MeasureCoordXActClicked()
{
    m_224->drawDMSshape(264);
}

void MainWindow::ParameterActClicked()
{
    m_224->drawDMSshape(2575);
}

void MainWindow::CalActClicked()
{
    m_224->drawDMSshape(2572);
}

void MainWindow::MeasureRatioActClicked()
{
    m_224->drawDMSshape(538);
}

void MainWindow::MeasureAcuteAngleActClicked()
{
    m_224->drawDMSshape(2314);
}

void MainWindow::MeasureAngleActClicked()
{
    m_224->drawDMSshape(2309);
}

void MainWindow::MeasureDistanceActClicked()
{
    m_224->drawDMSshape(537);
}

void MainWindow::ArcAngleActClicked()
{
    m_224->drawDMSshape(1029);
}

void MainWindow::LengthActClicked()
{
    m_224->drawDMSshape(536);
}

void MainWindow::SlopeActClicked()
{
    m_224->drawDMSshape(535);
}

void MainWindow::RadiusActClicked()
{
    m_224->drawDMSshape(1815);
}

void MainWindow::AreaActClicked()
{
    m_224->drawDMSshape(1813);
}

void MainWindow::CircleActClicked()
{
    m_224->drawDMSshape(1814);
}

void MainWindow::MeasureLineActClicked()
{
    m_224->drawDMSshape(527);
}

void MainWindow::CaltrapezoidsRAActClicked()
{
    m_224->drawDMSshape(1810);
}

void MainWindow::CaltrapezoidsISActClicked()
{
    m_224->drawDMSshape(1809);
}

void MainWindow::CaltrapezoidsActClicked()
{
    m_224->drawDMSshape(1812);
}

void MainWindow::CalrectangularActClicked()
{
    m_224->drawDMSshape(1808);
}

void MainWindow::CalsquareActClicked()
{
    m_224->drawDMSshape(1807);
}

void MainWindow::CallozengeActClicked()
{
    m_224->drawDMSshape(1806);
}

void MainWindow::CalparallelogramActClicked()
{
    m_224->drawDMSshape(1805);
}

void MainWindow::OCentertriangleActClicked()
{
    m_224->drawDMSshape(1801);
}

void MainWindow::ICentertriangleActClicked()
{
    m_224->drawDMSshape(1802);
}

void MainWindow::PCentertriangleActClicked()
{
    m_224->drawDMSshape(1800);
}

void MainWindow::FocustriangleActClicked()
{
    m_224->drawDMSshape(1799);
}

void MainWindow::OCircletriangleActClicked()
{
    m_224->drawDMSshape(1804);
}

void MainWindow::ICircletriangleActClicked()
{
    m_224->drawDMSshape(1803);
}

void MainWindow::EquilateraltriangleActClicked()
{
    m_224->drawDMSshape(1795);
}

void MainWindow::CallrtriangleActClicked()
{
    m_224->drawDMSshape(1798);
}

void MainWindow::CalrtriangleActClicked()
{
    m_224->drawDMSshape(1797);
}

void MainWindow::CallptriangleActClicked()
{
    m_224->drawDMSshape(1796);
}

void MainWindow::RegionActClicked()
{
    m_224->drawDMSshape(1816);
}

void MainWindow::NPolygonActClicked()
{
    m_224->drawDMSshape(1794);
}

void MainWindow::PolygonActClicked()
{
    m_224->drawDMSshape(1793);
}

void MainWindow::FunctionConicActClicked()
{
    m_224->drawDMSshape(1544);
}

void MainWindow::Hyperbola2ActClicked()
{
    m_224->drawDMSshape(1543);
}

void MainWindow::Hyperbola1ActClicked()
{
    m_224->drawDMSshape(1542);
}

void MainWindow::Parabola2ActClicked()
{
    m_224->drawDMSshape(1541);
}

void MainWindow::Parabola1ActClicked()
{
    m_224->drawDMSshape(1540);
}

void MainWindow::MidAndTopElliplseActClicked()
{
    m_224->drawDMSshape(1539);
}

void MainWindow::FocusAndOnElliplseActClicked()
{
    m_224->drawDMSshape(1538);
}

void MainWindow::FiveConicActClicked()
{
    m_224->drawDMSshape(1537);
}

void MainWindow::PluralNRootActClicked()
{
    m_224->drawDMSshape(2577);
}

void MainWindow::moveButtonActClicked()
{
    m_224->drawDMSshape(2609);
}

void MainWindow::cartooonButtonActClicked()
{
    m_224->drawDMSshape(2608);
}

void MainWindow::showButtonActClicked()
{
    m_224->drawDMSshape(2607);
}

void MainWindow::ImageActClicked()
{
    m_224->drawDMSshape(2565);
}

void MainWindow::TextActClicked()
{
    m_224->drawDMSshape(2564);
}

void MainWindow::ConfigActClicked()
{
    m_224->drawDMSshape(2574);
}

void MainWindow::CommitActClicked()
{
    m_224->drawDMSshape(2584);
}

void MainWindow::VariableColor()
{
    m_224->drawDMSshape(2610);
}

void MainWindow::ShowRegionHandle()
{
    m_224->drawDMSshape(2587);
}

void MainWindow::ShowIterateHandle()
{
    m_224->drawDMSshape(2586);
}

void MainWindow::ShowAllObjectActClicked()
{
    m_224->drawDMSshape(2583);
}

void MainWindow::HideObjectActClicked()
{
    m_224->drawDMSshape(2582);
}

void MainWindow::AttributeActClicked()
{
    m_224->drawDMSshape(2568);
}

void MainWindow::FunctionItrActClicked()
{
    m_224->drawDMSshape(2597);
}

void MainWindow::PlanningActClicked()
{
    m_224->drawDMSshape(2585);
}

void MainWindow::StatisticsTableActClicked()
{
    m_224->drawDMSshape(2596);
}

void MainWindow::StatisticsSetActClicked()
{
    m_224->drawDMSshape(2595);
}

void MainWindow::GeoActClicked()
{
    m_224->drawDMSshape(2563);
}

void MainWindow::IntegralActClicked()
{
    m_224->drawDMSshape(2592);
}

void MainWindow::NewtonSolveFunctionActClicked()
{
    m_224->drawDMSshape(2591);
}

void MainWindow::BinarySolveFunctionActClicked()
{
    m_224->drawDMSshape(2590);
}

void MainWindow::FunctionRealActClicked()
{
    m_224->drawDMSshape(2581);
}

void MainWindow::FunctionActClicked()
{
    m_224->drawDMSshape(2562);
}

void MainWindow::MeasureTwoLineAngleActClicked()
{
    m_224->drawDMSshape(2313);
}

void MainWindow::RightArcAngleMarkActClicked()
{
    m_224->drawDMSshape(2312);
}

void MainWindow::DoubleArcAngleMarkActClicked()
{
    m_224->drawDMSshape(2311);
}

void MainWindow::AngleMarkActClicked()
{
    m_224->drawDMSshape(2310);
}

void MainWindow::LineAngleActClicked()
{
    m_224->drawDMSshape(2308);
}

void MainWindow::TwoAngleActClicked()
{
    m_224->drawDMSshape(2307);
}

void MainWindow::TwoLineAngleActClicked()
{
    m_224->drawDMSshape(2306);
}

void MainWindow::ThreeAngleActClicked()
{
    m_224->drawDMSshape(2305);
}

void MainWindow::ThreeFanActClicked()
{
    m_224->drawDMSshape(1282);
}

void MainWindow::RadiusFanActClicked()
{
    m_224->drawDMSshape(1281);
}

void MainWindow::ThreeBowActClicked()
{
    m_224->drawDMSshape(2600);
}

void MainWindow::ThreeArcActClicked()
{
    m_224->drawDMSshape(1027);
}

void MainWindow::RadiusArcActClicked()
{
    m_224->drawDMSshape(1025);
}

void MainWindow::DiameterArcActClicked()
{
    m_224->drawDMSshape(1026);
}

void MainWindow::CircumscribedCircleActClicked()
{
    m_224->drawDMSshape(774);
}

void MainWindow::IncircleActClicked()
{
    m_224->drawDMSshape(773);
}

void MainWindow::ThreeCircleActClicked()
{
    m_224->drawDMSshape(771);
}

void MainWindow::LengthCircleActClicked()
{
    m_224->drawDMSshape(772);
}

void MainWindow::DiameterCircleActClicked()
{
    m_224->drawDMSshape(770);
}

void MainWindow::RadiusCircleActClicked()
{
    m_224->drawDMSshape(769);
}

void MainWindow::ParallelSegmentActClicked()
{
    m_224->drawDMSshape(540);
}

void MainWindow::PerSegmentActClicked()
{
    m_224->drawDMSshape(539);
}

void MainWindow::TangentOutLineActClicked()
{
    m_224->drawDMSshape(524);
}

void MainWindow::TangentInLineActClicked()
{
    m_224->drawDMSshape(523);
}

void MainWindow::TangentLineActClicked()
{
    m_224->drawDMSshape(522);
}

void MainWindow::LengthLineActClicked()
{
    m_224->drawDMSshape(517);
}

void MainWindow::ParallelVectorActClicked()
{
    m_224->drawDMSshape(519);
}

void MainWindow::PerBisectorActClicked()
{
    m_224->drawDMSshape(521);
}

void MainWindow::PerpendicularActClicked()
{
    m_224->drawDMSshape(520);
}

void MainWindow::ParallelActClicked()
{
    m_224->drawDMSshape(518);
}

void MainWindow::VectorActClicked()
{
    m_224->drawDMSshape(516);
}

void MainWindow::RayActClicked()
{
    m_224->drawDMSshape(515);
}

void MainWindow::ZLineActClicked()
{
    m_224->drawDMSshape(514);
}

void MainWindow::LineLabel1LActClicked()
{
    m_224->drawDMSshape(542);
}

void MainWindow::LineLabelActClicked()
{
    m_224->drawDMSshape(541);
}

void MainWindow::LineActClicked()
{
    m_224->drawDMSshape(513);
}

void MainWindow::IntervalStepGuganActClicked()
{
    m_224->drawDMSshape(2058);
}

void MainWindow::CircleGuganActClicked()
{
    m_224->drawDMSshape(2057);
}

void MainWindow::GuganActClicked()
{
    m_224->drawDMSshape(2056);
}

void MainWindow::DecimalGuganActClicked()
{
    m_224->drawDMSshape(2055);
}

void MainWindow::IterateFunActClicked()
{
    m_224->drawDMSshape(2589);
}

void MainWindow::WheelActClicked()
{
    m_224->drawDMSshape(2599);
}

void MainWindow::BuffonActClicked()
{
    m_224->drawDMSshape(2588);
}

void MainWindow::DMSThermometerActClicked()
{
    m_224->drawDMSshape(2603);
}

void MainWindow::TangramActClicked()
{
    m_224->drawDMSshape(2060);
}

void MainWindow::FractalActClicked()
{
    m_224->drawDMSshape(2054);
}

void MainWindow::PntIterateActClicked()
{
    m_224->drawDMSshape(2594);
}

void MainWindow::IterateActClicked()
{
    m_224->drawDMSshape(2059);
}

void MainWindow::OffsetActClicked()
{
    m_224->drawDMSshape(2053);
}

void MainWindow::ScaleActClicked()
{
    m_224->drawDMSshape(2052);
}

void MainWindow::RotateActClicked()
{
    m_224->drawDMSshape(2051);
}

void MainWindow::MirrorLineActClicked()
{
    m_224->drawDMSshape(2050);
}

void MainWindow::MirrorPointActClicked()
{
    m_224->drawDMSshape(2049);
}

void MainWindow::ExpressionPosActClicked()
{
    m_224->drawDMSshape(2580);
}

void MainWindow::NamePosActClicked()
{
    m_224->drawDMSshape(2576);
}

void MainWindow::RelatePointActClicked()
{
    m_224->drawDMSshape(263);
}

void MainWindow::IntersectPointActClicked()
{
    m_224->drawDMSshape(262);
}

void MainWindow::MPointActClicked()
{
    m_224->drawDMSshape(260);
}

void MainWindow::RatioPointActClicked()
{
    m_224->drawDMSshape(259);
}

void MainWindow::CoordPointActClicked()
{
    m_224->drawDMSshape(258);
}

void MainWindow::PointActClicked()
{
    m_224->drawDMSshape(257);
}

void MainWindow::loadFile(QString str)
{
    if (!m_224)
        return;
    m_224->loadAllObject(str);
}

void MainWindow::customEvent(QCustomEvent *customEvent2)
{
    if (customEvent2->type() == 1001)
        m_phandle->ShowStatTabel();
}

void MainWindow::stopTTS()
{
    m_pRecordObj->stopTTS();
}

void MainWindow::actEditTTStext()
{
    DMSEditTTStextDlg *editTTStextDlg = new DMSEditTTStextDlg(this);
    editTTStextDlg->showMaximized();
    editTTStextDlg->exec(false);
    delete editTTStextDlg;
}

void MainWindow::actEraseTrace()
{
    m_224->ErasureTrace();
}

void MainWindow::moveControlActClicked()
{
    m_224->displayMoveDlg();
}

void MainWindow::UpdateTitlebar()
{
    QTLWExtra *extra = topData();
    QRect rect(0, -26, width(), 26);
    QApplication::postEvent(extra->qwsManager, new QPaintEvent(rect, false));
}

void MainWindow::setEnableSend(bool ok)
{
    m_220 = ok;
    UpdateTitlebar();
}

void MainWindow::repaintTabBar()
{
    QWidget *widget = (QWidget *)m_544;
    if (!widget)
        return;
    widget->move(m_228->x(), m_228->y() + (m_228->height() - 1) - 23);
}

void MainWindow::moveMainWidgetPos()
{
    if (m_524) {
        int y;
        if (gScreenFlag == 1)
            y = 217;
        else
            y = 185;
        if (m_544 && m_544->isVisible())
            y -= 24;
        m_524->move(30, y);
    }
}

void MainWindow::actShowStateLabel()
{
    if (m_212->isVisible())
        m_212->hide();
    else
        m_212->show();
    m_224->drawDMSshape(2);
    QTimer::singleShot(50, this, SLOT(repaintTabBar()));
}

void MainWindow::resumeFileFromTech()
{
    if (!m_pRecordObj->m_53)
        return;
    m_pRecordObj->stopRecord();
    m_456->stop();
    if (m_456)
        delete m_456;
    m_456 = 0;
    m_224->initialize();
    m_224->loadAllObject(m_500);
}

void MainWindow::actUndo()
{
    if (m_pDMSObjectList->m_4.count() != 0) {
        m_pDMSObjectList->undo();
        if (m_pCanvas)
            m_pCanvas->update();
    }
    m_224->drawDMSshape(0);
}

void MainWindow::ExitActClicked()
{
    close(false);
}

void MainWindow::actQuit()
{
    close(false);
}

void MainWindow::clickedDemoBtn()
{
    stopTTS();
    if (m_516 == 0) {
    } else if (m_516 == 1) {
        m_224->initialize();
        m_224->loadAllObject(m_488->m_44.at(m_504));
        m_pRecordObj->playRecord();
        m_516 = 1;
        return;
    }
    m_224->initialize();
    m_224->loadAllObject(m_488->m_44.at(m_504));
    m_pRecordObj->playRecord();
    m_516 = 1;
}

void DMSTechKnowledge::load()
{
    QFile file(m_0);
    if (file.open(IO_ReadOnly)) {
        QDataStream s(&file);
        int version = 0;
        s >> version;
        if (version < 0) {
            qDebug("--------DMSTechKnowledge::read file faile!!!!-------");
        } else {
            s >> m_4;
            {
                int count = 0;
                QString str;
                s >> count;
                for (int i = 0; i < count; i++) {
                    s >> str;
                    m_8.push_back(str);
                }
                s >> count;
                for (int i = 0; i < count; i++) {
                    s >> str;
                    m_20.push_back(str);
                    s >> str;
                    m_32.push_back(str);
                    s >> str;
                    m_44.push_back(str);
                    s >> str;
                    m_56.push_back(str);
                }
                qDebug("--------DMSTechKnowledge::read file success!!!!-------");
            }
        }
        file.close();
    } else {
        qDebug("--------DMSTechKnowledge::open file faile %s!!!!-------", m_0.latin1());
    }
}

void MainWindow::loadDoc()
{
    if (m_544) {
        delete m_544;
        m_544 = 0;
    }
    if (m_528.count() > 1) {
        m_544 = new QTabBar(this);
        connect(m_544, SIGNAL(selected(int)), this, SLOT(changeDocument(int)));
        m_544->setShape(QTabBar::RoundedBelow);
        m_544->show();
        m_544->setFixedSize(m_228->width(), 22);
        m_544->move(m_228->x(), m_228->y() + m_228->height() - 24);
        QString str("");
        for (uint i = 0; i < m_532.size(); i++) {
            str = m_532[i];
            if (m_528.contains(str))
                m_544->addTab(new QTab(str));
        }
    }
}

void MainWindow::vioceCurrentStep()
{
    m_pRecordObj->initTTS();
    m_pRecordObj->vioceTTS(QTextCodec::codecForName("GBK")->toUnicode(m_488->m_56.at(m_504).latin1()));
}

void MainWindow::playTTS()
{
    m_pRecordObj->initTTS();
    m_pRecordObj->vioceTTS(QTextCodec::codecForName("GBK")->toUnicode(m_488->m_56.at(m_504).latin1()));
    m_456->stop();
    if (m_456)
        delete m_456;
    m_456 = 0;
}

void MainWindow::showButtonStstus()
{
    if (m_508 < 2) {
        m_464->setEnabled(false);
        m_468->setEnabled(false);
    } else {
        m_464->setEnabled(true);
        m_468->setEnabled(true);
        if (m_504 == 0)
            m_464->setEnabled(false);
        else if (m_504 == m_508 - 1)
            m_468->setEnabled(false);
    }
    m_472->setEnabled(false);
    if ("" != QString(m_488->m_44.at(m_504)))
        m_472->setEnabled(true);
    m_476->setEnabled(false);
    if ("" != QString(m_488->m_32.at(m_504)))
        m_476->setEnabled(true);
    m_480->setEnabled(false);
    QString str = m_488->m_56.at(m_504);
    if ("" != str && " " != str)
        m_480->setEnabled(true);
    QString text = QString::number(m_504 + 1) + QString("/") + QString::number(m_508);
    m_484->setText(text);
}

void MainWindow::loadTechDms(int index)
{
    QString str = m_488->m_20.at(index);
    m_224->initialize();
    m_224->loadAllObject(str);
    m_236 = str;
    showButtonStstus();
    QTimer::singleShot(80, this, SLOT(moveMainWidgetPos()));
}

void MainWindow::clickedVioceBtn()
{
    if (m_516 == 0) {
        stopTTS();
    } else if (m_516 == 1) {
        loadTechDms(m_504);
        m_516 = 2;
    }
    m_pRecordObj->initTTS();
    m_pRecordObj->vioceTTS(QTextCodec::codecForName("GBK")->toUnicode(m_488->m_56.at(m_504).latin1()));
    m_516 = 0;
}

void MainWindow::clickedConcBtn()
{
    class DMSDialog : public NMQDialog
    {
    public:
        DMSDialog(QWidget *parent = 0, const char *name = 0) : NMQDialog(parent, name, true)
        {
            clearWFlags(WStyle_ContextHelp);
        }
    };

    stopTTS();
    if (m_516 == 0) {
    } else if (m_516 == 1) {
        loadTechDms(m_504);
        m_516 = 2;
    }
    QString str = m_488->m_32.at(m_504);
    DMSDialog *dialog = new DMSDialog();
    dialog->setCaption(tr("结论"));
    QTextView *view = new QTextView(dialog);
    view->setTextFormat(RichText);
    view->mimeSourceFactory()->setFilePath(QStringList("/tmp/"));
    view->setFixedSize(280, 140);
    view->setText(tr(str.latin1()));
    view->setPaper(QBrush(Qt::white));
    dialog->exec(false);
    delete dialog;
}

void MainWindow::clickedNextBtn()
{
    stopTTS();
    ++m_504;
    loadTechDms(m_504);
    m_516 = 3;
    vioceCurrentStep();
}

void MainWindow::clickedPrefBtn()
{
    stopTTS();
    --m_504;
    loadTechDms(m_504);
    m_516 = 2;
    vioceCurrentStep();
}

void MainWindow::setCurrDmsIndex(int index)
{
    if (index < 0 && index >= m_508)
        m_504 = 0;
    else
        m_504 = index;
    loadTechDms(index);
}

void MainWindow::addCurrOptObj(QString str)
{
    m_pRecordObj->addCurrOperObj(4, QString(str));
}

void MainWindow::addCurrOptItemMenu(QString str)
{
    m_pRecordObj->addCurrOperObj(3, QString(str));
}

void MainWindow::dealItemMenuAddOptObj(int id)
{
    if (id == 1000)
        addCurrOptItemMenu("SolveFunction");
    else if (id == 1001)
        addCurrOptItemMenu("tangent");
    else if (id == 1002)
        addCurrOptItemMenu("triangle8");
    else if (id == 1003)
        addCurrOptItemMenu("CenterGravity");
    else if (id == 1004)
        addCurrOptItemMenu("SpecQuadrangle");
    else if (id == 1005)
        addCurrOptItemMenu("VectorAdd");
    else if (id == 1006)
        addCurrOptItemMenu("SegmentThan");
    else if (id == 1007)
        addCurrOptItemMenu("optbutton");
}

void MainWindow::addNewOptObj(int n)
{
    m_pRecordObj->addNewOperObj(2, QString(names[n]));
}

void MainWindow::setExplain(int id)
{
    QPopupMenu *menu = (QPopupMenu *)sender();
    DMSStateMess *stateMess = new DMSStateMess(this);
    DMSStateMess::setExplain(menu->text(id));
    m_212->setText(tr(s_workExplain.latin1()));
    if (stateMess)
        delete stateMess;
}

void MainWindow::showMathArithmetic()
{
    DMSMessageBox *messageBox = new DMSMessageBox(this);
    if (DMSMessageBox::s_bInitialed)
        messageBox->setArithmetic(m_phandle->getDrawType());
    messageBox->m_212->setText(s_strGlobalStr);
    if (s_strGlobalStr != "") {
        if (s_strGlobalStr != QString::null) {
            messageBox->exec(true);
            goto LAB_000ca63c;
        }
    }
    QMessageBox::information(this, tr("提示"), tr("当前没有可以显示的算法！"), tr("确定"), QString::null, QString::null);
LAB_000ca63c:
    delete messageBox;
}

void MainWindow::showDmvQuestion()
{
    if (!m_424)
        m_424 = new DMSShowWidget();
    m_424->setXMLFile(QString(m_420));
    m_424->showMaximized();
}

void MainWindow::timerEvent(QTimerEvent *e)
{
    DMSWaitingDlg *waitingDlg;
    killTimers();
    if (m_236 != "") {
        waitingDlg = new DMSWaitingDlg(tr("装载文件..."), this);
        if (gScreenFlag != 0)
            waitingDlg->move((gScreenWidth - waitingDlg->width()) / 2, (gScreenHeight - waitingDlg->height()) / 2);
        waitingDlg->start();
        qApp->processEvents();
        if (m_224) {
            if (!(m_236.right(4) == QString("*.dms").right(4))) {
                if (m_224) {
                    if (m_236.right(4) == QString("*.dst").right(4))
                        m_224->LoadStatTable(QString(m_236));
                }
            } else {
                m_224->loadAllObject(m_236);
            }
        }
        waitingDlg->stop();
        if (waitingDlg)
            delete waitingDlg;
    }
}

QString MainWindow::saveFileDialog(QString str)
{
    createUsrDiskDir(DMSPATH);
    if (!m_412) {
        m_412 = new NMSaveFileDialog(this, "", true);
        connect(m_412, SIGNAL(lostFocus()), this, SLOT(EndSaveDlg()));
    }
    m_412->setDir(tr(DMSPATH.latin1()));
    m_412->setNameFilter("*.dms");
    m_412->showMaximized();
    m_412->setFileName(m_232);
    m_412->exec(true);
    return str;
}

QString MainWindow::openFileDialog()
{
    QString str("");
    if (s_openShown)
        return str;
    s_openShown = true;
    QString filter("*.dms");
    if (!s_fileBrowser) {
        s_fileBrowser = new NMFileBrowser(this);
        s_fileBrowser->setDir(tr(DMSPATH.latin1()));
        s_fileBrowser->setMultiSelection(false);
    }
    s_fileBrowser->setNameFilter(filter);
    s_fileBrowser->exec(true);
    if (s_fileBrowser->result() == 1) {
        if (!s_fileBrowser->isMultiSelection() && s_fileBrowser->selectedItem()) {
            str = ((NMFileItem *)s_fileBrowser->selectedItem())->getFilePath();
            QString text(tr("正在加载文件,请稍侯..."));
            m_460 = new NK2WaitDialog(text, m_pMainWin);
            if (gScreenFlag != 0)
                m_460->move((gScreenWidth - m_460->width()) / 2, (gScreenHeight - m_460->height()) / 2);
            m_460->start();
            m_452 = str;
            m_456 = new QTimer();
            m_456->start(500, true);
            connect(m_456, SIGNAL(timeout()), this, SLOT(loadFileFromDlg()));
        }
    }
    if (s_fileBrowser)
        delete s_fileBrowser;
    s_fileBrowser = 0;
    s_openShown = false;
    return str;
}

void MainWindow::actOpenFile()
{
    if (m_240)
        return;
    DMSMessageBox::s_bInitialed = 0;
    s_strGlobalStr = "";
    QString str = openFileDialog();
}

QString MainWindow::GetButtonTip(WindowDecorationInterface::Button button)
{
    QString str;
    QString disabled(tr("已经禁止"));
    switch (button) {
    case 4:
        str = tr("帮助");
        break;
    case 5:
        str = tr("撤销前个操作");
        break;
    case 6:
        if (iRecordFlag == 0)
            str = tr("开始录制作图过程");
        else if (iRecordFlag == 1)
            str = tr("停止录制作图过程");
        else if (iRecordFlag == 2)
            str = tr("演示作图过程");
        else if (iRecordFlag == 3)
            str = tr("暂停演示");
        break;
    default:
        str = NMTitleButtonsInterface::GetButtonTip(button);
        break;
    }
    return str;
}

DMSPopupMenu *MainWindow::MakeMenu(QString name, QString text, QPoint &pt)
{
    DMSPopupMenu *popupMenu = new DMSPopupMenu(name, text, this);
    popupMenu->m_244 = pt;
    m_pRecordObj->addMenuBar(name, popupMenu);
    return popupMenu;
}

DMSPopupMenu *MainWindow::MakeMenu(int n)
{
    DmsSkinButton *button = m_364[n];
    DMSPopupMenu *popupMenu = new DMSPopupMenu(this, QPoint(button->x() + button->width(), button->y() + button->height() + 10), n);
    popupMenu->setFont(button->font());
    disconnect(button, 0, 0, 0);
    m_pRecordObj->addMenuBar(names[n], popupMenu);
    connect(button, SIGNAL(clicked()), popupMenu, SLOT(PopupMe()));
    connect(popupMenu, SIGNAL(signalPopup(int)), this, SLOT(addNewOptObj(int)));
    return popupMenu;
}

void MainWindow::loadMenuStringMap()
{
    for (int i = 0; i < 12; i++)
        m_448->insert(names[i], tr(rootMenuText[i].latin1()));
    m_448->insert("Movepoint", tr("移动点"));
    m_448->insert("Moveobject", tr("移动对象"));
    m_448->insert("Copyobject", tr("复制"));
    m_448->insert("newpoint", tr("新点"));
    m_448->insert("MarkPoint", tr("坐标点"));
    m_448->insert("intersect", tr("交点"));
    m_448->insert("midpoint", tr("中点"));
    m_448->insert("RatioPoint", tr("定比分点"));
    m_448->insert("ObjectPoint", tr("对象点"));
    m_448->insert("SetParameters", tr("新建参数"));
    m_448->insert("FunctionPortrait", tr("函数图象"));
    m_448->insert("FunctionReal", tr("函数拟合"));
    m_448->insert("SolveFunction", tr("解方程"));
    m_448->insert("SolveFun", tr("二分法"));
    m_448->insert("NewtonFun", tr("牛顿迭代法"));
    m_448->insert("FunctionIntegral", tr("定积分"));
    m_448->insert("join", tr("两点直线"));
    m_448->insert("segment", tr("两点线段"));
    m_448->insert("segmentfixed", tr("约束线段"));
    m_448->insert("ray", tr("两点射线"));
    m_448->insert("orthogona", tr("垂线"));
    m_448->insert("PerBisector", tr("中垂线"));
    m_448->insert("parallel", tr("平行线"));
    m_448->insert("PerSegment", tr("垂线段"));
    m_448->insert("NumAxes", tr("数轴"));
    m_448->insert("tangent", tr("切线/标注"));
    m_448->insert("tangent", tr("切线"));
    m_448->insert("InsideSlicesCircle", tr("内公切线"));
    m_448->insert("OutsideSlicesCircle", tr("外公切线"));
    m_448->insert("LineSingleLabel", tr("单标注线"));
    m_448->insert("LineDoubleLabel", tr("双标注线"));
    m_448->insert("TwoPointAngle", tr("约束角"));
    m_448->insert("angularbisector", tr("角平分线"));
    m_448->insert("NEquallyAngle", tr("角N等分线"));
    m_448->insert("SingleArcLabel", tr("角标记（单弧）"));
    m_448->insert("DoubleArcLabel", tr("角标记(双弧)"));
    m_448->insert("RightAngle", tr("角标记(直角)"));
    m_448->insert("circle2", tr("半径圆"));
    m_448->insert("CircleDiameter", tr("直径圆"));
    m_448->insert("circlepointradius", tr("约束半径圆"));
    m_448->insert("circle3", tr("通过三点的圆"));
    m_448->insert("circlearc", tr("圆心和两点作圆弧"));
    m_448->insert("ThreePointsArc", tr("三点作圆弧"));
    m_448->insert("ThreePointsBow", tr("三点作弓形"));
    m_448->insert("circlesector3", tr("圆心和两点作扇形"));
    m_448->insert("Incircle", tr("内切圆"));
    m_448->insert("CircumscribedCircle", tr("外切圆"));
    m_448->insert("conic5", tr("五点二次曲线"));
    m_448->insert("FocusEllipse", tr("两焦点+椭圆上的点作椭圆"));
    m_448->insert("RealAxisEquale", tr("两焦点+椭圆的长轴长度作椭圆"));
    m_448->insert("TwoOpintParabola", tr("焦点+准线上的两点作抛物线"));
    m_448->insert("RealAxisParabola", tr("焦点+准线作抛物线"));
    m_448->insert("FocusHyperbolic", tr("两焦点+双曲线上的点作双曲线"));
    m_448->insert("RealAxisHyperbolic", tr("两焦点+双曲线的实轴长度作双曲线"));
    m_448->insert("FunConic", tr("由方程作二次曲线"));
    m_448->insert("triangle8", tr("特殊三角形"));
    m_448->insert("triangle", tr("等边三角形"));
    m_448->insert("EqualTriangles", tr("等腰三角形"));
    m_448->insert("EqualRightTriangles", tr("等腰直角三角形"));
    m_448->insert("RightTriangles", tr("直角三角形"));
    m_448->insert("CenterGravity", tr("带心和辅助圆的三角形"));
    m_448->insert("CenterGravity", tr("三角形（重心）"));
    m_448->insert("Orthocenter", tr("三角形（垂心）"));
    m_448->insert("Heart", tr("三角形（内心）"));
    m_448->insert("CircumCenter", tr("三角形（外心）"));
    m_448->insert("TangentialTriangle", tr("三角形（内切圆）"));
    m_448->insert("TriangleOutsideTangentially", tr("三角形（外接圆）"));
    m_448->insert("SpecQuadrangle", tr("特殊四边形"));
    m_448->insert("Parallelogram", tr("平行四边形"));
    m_448->insert("Diamond", tr("菱形"));
    m_448->insert("Square", tr("正方形"));
    m_448->insert("Rectangle", tr("矩形"));
    m_448->insert("Trapezoidal", tr("梯形"));
    m_448->insert("IsoscelesTrapezoidal", tr("等腰梯形"));
    m_448->insert("RightAngletRapezoidal", tr("直角梯形"));
    m_448->insert("polygon", tr("多边形"));
    m_448->insert("NShape", tr("正n边形"));
    m_448->insert("RegionalFilled", tr("区域填充"));
    m_448->insert("LinearPlanning", tr("不等式区域"));
    m_448->insert("vector", tr("两点向量"));
    m_448->insert("vectorfrompoint", tr("平行向量"));
    m_448->insert("VectorAddCommonPoint", tr("任意两个向量的加法"));
    m_448->insert("VectorReduceCommonPoint", tr("任意两个向量的减法"));
    m_448->insert("VectorAdd", tr("复数运算"));
    m_448->insert("VectorAdd", tr("复数的加法"));
    m_448->insert("VectorReduce", tr("复数的减法"));
    m_448->insert("VectorMultiply", tr("复数的乘法"));
    m_448->insert("VectorDivided", tr("复数的除法"));
    m_448->insert("VectorSquare", tr("复数的平方"));
    m_448->insert("conjecture", tr("共轭复数"));
    m_448->insert("Plural", tr("复数开N次方"));
    m_448->insert("distance", tr("距离"));
    m_448->insert("Protractor", tr("角度"));
    m_448->insert("circleangle", tr("量角器"));
    m_448->insert("TwoLineangle", tr("两直线夹角"));
    m_448->insert("Length", tr("线段长度"));
    m_448->insert("Radius", tr("半径"));
    m_448->insert("Perimeter", tr("周长"));
    m_448->insert("Area", tr("面积"));
    m_448->insert("Slope", tr("斜率"));
    m_448->insert("SegmentThan", tr("测量坐标"));
    m_448->insert("XSegmentThan", tr("X坐标"));
    m_448->insert("YSegmentThan", tr("Y坐标"));
    m_448->insert("RatioLine", tr("线段比例"));
    m_448->insert("Animation", tr("动画"));
    m_448->insert("mirroratpoint", tr("关于一点对称"));
    m_448->insert("mirroratline", tr("关于一线对称"));
    m_448->insert("RotatingPoint", tr("绕一点旋转"));
    m_448->insert("ZoomPoint", tr("绕一点缩放"));
    m_448->insert("Translational", tr("平移"));
    m_448->insert("Transform", tr("变换迭代"));
    m_448->insert("CircleLocus", tr("圆形滑杆"));
    m_448->insert("locus", tr("区间滑杆"));
    m_448->insert("Calculation", tr("计算"));
    m_448->insert("CommintHelp", tr("添加帮助"));
    m_448->insert("text", tr("插入文字"));
    m_448->insert("images", tr("插入图片"));
    m_448->insert("CursorZoomIn", tr("放大"));
    m_448->insert("CursorZoomOut", tr("缩小"));
    m_448->insert("CoordinateMobile", tr("坐标移动"));
    m_448->insert("optbutton", tr("操作按钮"));
    m_448->insert("showbutton", tr("显示隐藏"));
    m_448->insert("cartoonbutton", tr("动画"));
    m_448->insert("movebutton", tr("移动"));
    m_448->insert("PosName", tr("调整名称位置"));
    m_448->insert("PosExp", tr("调整方程位置"));
    m_448->insert("HideObjectName", tr("隐藏对象名称"));
    m_448->insert("HideObject", tr("隐藏对象"));
    m_448->insert("PointLink", tr("点关联"));
    m_448->insert("ModulateControl", tr("迭代控制"));
    m_448->insert("RegionControl", tr("区域控制"));
    m_448->insert("VarColor", tr("参数颜色"));
    m_448->insert("Attribute", tr("属性"));
    m_448->insert("delete", tr("删除"));
}

void DMSTechKnowledge::init()
{
    m_0 = "";
    m_4 = "";
    m_8.clear();
    m_20.clear();
    m_32.clear();
    m_44.clear();
    m_56.clear();
}

DMSTechKnowledge::DMSTechKnowledge(QString &file)
{
    init();
    m_0 = file;
}

void MainWindow::initMulDocValue()
{
    if (m_544) {
        delete m_544;
        m_544 = 0;
    }
    m_548 = 0;
    m_528.clear();
}

static QImage qembed_findImage_utility(const QString &name)
{
    if (!QFile::exists(QPEApplication::qpeDir().append("pics/np1000/dms/") + name + ".png"))
        printf("no file'image name =%s\n", name.latin1());
    return QImage(QPEApplication::qpeDir().append("pics/np1000/dms/") + name + ".png");
}

void MainWindow::initTechUI()
{
    m_492 = 0;
    m_456 = 0;
    m_500 = "/tmp/tmptech.dms";
    m_516 = 0;
    m_524 = new QWidget(this);
    QPixmap pixmap;
    pixmap.convertFromImage(qembed_findImage_utility("ttsBackGround"));
    m_524->setBackgroundPixmap(pixmap);
    m_524->setFixedSize(gScreenWidth - 30, 28);
    if (gScreenFlag == 1)
        m_524->move(30, 217);
    else
        m_524->move(30, 185);
    m_524->show();
    m_484 = new QLabel(m_524);
    m_484->setFixedSize(32, 25);
    m_484->setAlignment(36);
    m_484->show();
    m_464 = new QPushButton(tr("上一步"), m_524);
    m_464->setFocusPolicy(NoFocus);
    m_464->setFixedSize(50, 25);
    m_464->show();
    connect(m_464, SIGNAL(clicked()), this, SLOT(clickedPrefBtn()));
    m_480 = new QPushButton(tr("任务"), m_524);
    m_480->setFocusPolicy(NoFocus);
    m_480->setFixedSize(40, 25);
    m_480->show();
    connect(m_480, SIGNAL(clicked()), this, SLOT(clickedVioceBtn()));
    m_472 = new QPushButton(tr("演示"), m_524);
    m_472->setFocusPolicy(NoFocus);
    m_472->setFixedSize(40, 25);
    m_472->show();
    connect(m_472, SIGNAL(clicked()), this, SLOT(clickedDemoBtn()));
    m_476 = new QPushButton(tr("结论"), m_524);
    m_476->setFocusPolicy(NoFocus);
    m_476->setFixedSize(40, 25);
    m_476->show();
    connect(m_476, SIGNAL(clicked()), this, SLOT(clickedConcBtn()));
    m_468 = new QPushButton(tr("下一步"), m_524);
    m_468->setFocusPolicy(NoFocus);
    m_468->setFixedSize(50, 25);
    m_468->show();
    connect(m_468, SIGNAL(clicked()), this, SLOT(clickedNextBtn()));
    QBoxLayout *layout = new QHBoxLayout(m_524);
    layout->addStretch();
    layout->addWidget(m_484);
    layout->addStretch();
    layout->addWidget(m_464);
    layout->addStretch();
    layout->addWidget(m_480);
    layout->addStretch();
    layout->addWidget(m_472);
    layout->addStretch();
    layout->addWidget(m_476);
    layout->addStretch();
    layout->addWidget(m_468);
    layout->addStretch();
    m_488 = new DMSTechKnowledge(m_496);
    m_488->load();
    m_508 = m_488->m_20.size();
    setCurrDmsIndex(m_512);
    QTimer::singleShot(800, this, "1vioceCurrentStep()");
}

QImage MainWindow::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    int clicked = 0;
    if (state & QWSButton::MouseOver)
        clicked = (state & QWSButton::Clicked) != 0;
    switch (button) {
    case 4:
        if (clicked)
            return qembed_findImage_utility("help_clk");
        return qembed_findImage_utility("help");
    case 5:
        if (m_pDMSObjectList->m_4.count() != 0) {
            if (clicked)
                return qembed_findImage_utility("undo_gry");
            return qembed_findImage_utility("undo");
        }
        initNameIndex();
        return qembed_findImage_utility("undo_gry");
    case 6:
        if (iRecordFlag == 0) {
            if (clicked)
                return qembed_findImage_utility("menu_RECORD_CLK");
            return qembed_findImage_utility("menu_RECORD");
        } else if (iRecordFlag == 1) {
            if (clicked)
                return qembed_findImage_utility("menu_STOP_CLK");
            return qembed_findImage_utility("menu_STOP");
        } else if (iRecordFlag == 2) {
            if (clicked)
                return qembed_findImage_utility("menu_PLAY_CLK");
            return qembed_findImage_utility("menu_PLAY");
        } else if (iRecordFlag == 3) {
            if (clicked)
                return qembed_findImage_utility("menu_PAUSE_CLK");
            return qembed_findImage_utility("menu_PAUSE");
        }
        break;
    default:
        if (m_216 == 0) {
            switch (button) {
            case 7:
                if (clicked)
                    return qembed_findImage_utility("menu_stat_clk");
                return qembed_findImage_utility("menu_stat");
            case 8:
                if (clicked)
                    return qembed_findImage_utility("menu_tool_clk");
                return qembed_findImage_utility("menu_tool");
            case 9:
                if (clicked)
                    return qembed_findImage_utility("menu_edit_clk");
                return qembed_findImage_utility("menu_edit");
            case 10:
                if (clicked)
                    return qembed_findImage_utility("menu_file_clk");
                return qembed_findImage_utility("menu_file");
            }
        } else if (m_216 == 1) {
            switch (button) {
            case 7:
                if (m_220) {
                    if (clicked)
                        return qembed_findImage_utility("senddms_clk");
                    return qembed_findImage_utility("senddms_clk");
                }
                return qembed_findImage_utility("senddms_gry");
            case 8:
                if (clicked)
                    return qembed_findImage_utility("menu_stat_clk");
                return qembed_findImage_utility("menu_stat");
            case 9:
                if (clicked)
                    return qembed_findImage_utility("menu_tool_clk");
                return qembed_findImage_utility("menu_tool");
            case 10:
                if (clicked)
                    return qembed_findImage_utility("menu_edit_clk");
                return qembed_findImage_utility("menu_edit");
            case 11:
                if (clicked)
                    return qembed_findImage_utility("menu_file_clk");
                return qembed_findImage_utility("menu_file");
            }
        } else if (m_216 == 2) {
            switch (button) {
            case 7:
                if (m_220) {
                    if (clicked)
                        return qembed_findImage_utility("senddms_clk");
                    return qembed_findImage_utility("senddms_clk");
                }
                return qembed_findImage_utility("senddms_gry");
            case 8:
                if (clicked)
                    return qembed_findImage_utility("gatherdms_clk");
                return qembed_findImage_utility("gatherdms");
            case 9:
                if (clicked)
                    return qembed_findImage_utility("menu_stat_clk");
                return qembed_findImage_utility("menu_stat");
            case 10:
                if (clicked)
                    return qembed_findImage_utility("menu_tool_clk");
                return qembed_findImage_utility("menu_tool");
            case 11:
                if (clicked)
                    return qembed_findImage_utility("menu_edit_clk");
                return qembed_findImage_utility("menu_edit");
            case 12:
                if (clicked)
                    return qembed_findImage_utility("menu_file_clk");
                return qembed_findImage_utility("menu_file");
            }
        }
    }
    return QImage();
}

DMSAction *MainWindow::AddActToMenu(QString name, QString text, DMSPopupMenu *popupMenu)
{
    QPixmap pixmap;
    DMSAction *action = new DMSAction(name, this, 0, false);
    if (name != "") {
        pixmap.convertFromImage(qembed_findImage_utility(name));
        action->setIconSet(QIconSet(pixmap));
    }
    action->setMenuText(text);
    action->addTo(popupMenu);
    m_pRecordObj->addMenuItem(name, action);
    connect(action, SIGNAL(activated()), action, SLOT(emitActivate()));
    if ("Attribute" == name)
        connect(action, SIGNAL(signalActivated(QString)), this, SLOT(addCurrOptObj( QString )));
    return action;
}

void MainWindow::initMenuBar()
{
    DMSAction *action;
    m_428 = new DMSPopupMenu(this, QPoint(2, 27), 0);
    connect(m_428, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
    m_pRecordObj->addMenuBar("FileOpt", m_428);
    m_428->hide();
    action = AddActToMenu("menu_1_1new", tr("新建"), m_428);
    connect(action, SIGNAL(activated ()), this, SLOT(actNewBoard()));
    action = AddActToMenu("menu_1_2open", tr("打开"), m_428);
    connect(action, SIGNAL(activated ()), this, SLOT(actOpenFile()));
    action = AddActToMenu("menu_1_3save", tr("保存"), m_428);
    connect(action, SIGNAL(activated ()), this, SLOT(actSaveFile()));
    m_428->insertSeparator();
    action = AddActToMenu("menu_doc", tr("文档"), m_428);
    connect(action, SIGNAL(activated ()), this, SLOT(actDocument()));
    m_428->insertSeparator();
    action = new DMSAction(this, 0, false);
    action->setMenuText(tr("退出"));
    action->addTo(m_428);
    connect(action, SIGNAL(activated ()), this, SLOT(actQuit()));
    m_432 = new DMSPopupMenu(this, QPoint(33, 27), 0);
    connect(m_432, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
    m_pRecordObj->addMenuBar("EditOpt", m_432);
    m_432->hide();
    action = AddActToMenu("delete", tr("删除"), m_432);
    connect(action, SIGNAL(activated ()), this, SLOT(actDeleteObject()));
    m_432->insertSeparator();
    action = AddActToMenu("Attribute", tr("属性"), m_432);
    connect(action, SIGNAL(activated ()), this, SLOT(AttributeActClicked()));
    action = AddActToMenu("SetUp", tr("设置"), m_432);
    connect(action, SIGNAL(activated ()), this, SLOT(ConfigActClicked()));
    m_436 = new DMSPopupMenu(this, QPoint(66, 27), 0);
    connect(m_436, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
    m_pRecordObj->addMenuBar("ToolsOpt", m_436);
    m_436->hide();
    QPixmap pixmap;
    pixmap.convertFromImage(qembed_findImage_utility("pen"));
    action = new DMSAction(this, 0, false);
    action->setIconSet(QIconSet(pixmap));
    action->setMenuText(tr("画笔"));
    action->addTo(m_436);
    connect(action, SIGNAL(activated ()), this, SLOT(PencilClicked()));
    pixmap.convertFromImage(qembed_findImage_utility("Btndel"));
    action = new DMSAction(this, 0, false);
    action->setIconSet(QIconSet(pixmap));
    action->setMenuText(tr("擦除轨迹"));
    action->addTo(m_436);
    connect(action, SIGNAL(activated ()), this, SLOT(actEraseTrace()));
    if (m_444) {
        pixmap.convertFromImage(qembed_findImage_utility("question_clk"));
        action = new DMSAction(this, 0, false);
        action->setIconSet(QIconSet(pixmap));
        action->setMenuText(tr("查看例题"));
        action->addTo(m_436);
        connect(action, SIGNAL(activated ()), this, SLOT(showDmvQuestion()));
    }
    m_436->insertSeparator();
    pixmap.convertFromImage(qembed_findImage_utility("showbar"));
    action = new DMSAction(this, 0, false);
    action->setToggleAction(true);
    action->setOn(true);
    action->setMenuText(tr("工具条"));
    action->addTo(m_436);
    connect(action, SIGNAL(activated ()), this, SLOT(actShowToolBar()));
    m_436->insertSeparator();
    pixmap.convertFromImage(qembed_findImage_utility("TtsText"));
    action = new DMSAction(this, 0, false);
    action->setMenuText(tr("演示文本"));
    action->setIconSet(QIconSet(pixmap));
    action->addTo(m_436);
    connect(action, SIGNAL(activated ()), this, SLOT(actEditTTStext()));
    m_436->insertSeparator();
    action = new DMSAction(this, 0, false);
    action->setToggleAction(true);
    if (m_phandle->getStateIsShow() == 0)
        action->setOn(true);
    else
        action->setOn(false);
    action->setMenuText(tr("操作说明"));
    action->addTo(m_436);
    connect(action, SIGNAL(activated ()), this, SLOT(actShowStateLabel()));
    m_440 = new DMSPopupMenu(this, QPoint(99, 27), 0);
    connect(m_440, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
    m_pRecordObj->addMenuBar("StatOpt", m_440);
    m_440->hide();
    pixmap.convertFromImage(qembed_findImage_utility("StatisticsSet"));
    action = new DMSAction(this, 0, false);
    action->setIconSet(QIconSet(pixmap));
    action->setMenuText(tr("导入变量"));
    action->addTo(m_440);
    connect(action, SIGNAL(activated ()), this, SLOT(StatisticsSetActClicked()));
    pixmap.convertFromImage(qembed_findImage_utility("StatisticsTab"));
    action = new DMSAction(this, 0, false);
    action->setIconSet(QIconSet(pixmap));
    action->setMenuText(tr("数据表格"));
    action->addTo(m_440);
    connect(action, SIGNAL(activated ()), this, SLOT(StatisticsTableActClicked()));
    pixmap.convertFromImage(qembed_findImage_utility("FunTable"));
    action = new DMSAction(this, 0, false);
    action->setIconSet(QIconSet(pixmap));
    action->setMenuText(tr("函数表格"));
    action->addTo(m_440);
    connect(action, SIGNAL(activated ()), this, SLOT(FunctionTableActClicked()));
}

MainWindow::~MainWindow()
{
    if (m_424) {
        delete m_424;
        m_424 = 0;
    }
    if (m_228) {
        delete m_228;
        m_228 = 0;
    }
    if (m_pRecordObj) {
        delete m_pRecordObj;
        m_pRecordObj = 0;
    }
    if (m_448) {
        delete m_448;
        m_448 = 0;
    }
    if (m_412) {
        delete m_412;
        m_412 = 0;
    }
    qApp->removeEventFilter(this);
}

DmsSkinButton *MainWindow::AddButton(QString str)
{
    QPixmap pixmap;
    QPixmap pixmap2;
    QPixmap pixmap3;
    QFont font2(font());
    font2.setPointSize(14);
    pixmap.convertFromImage(qembed_findImage_utility(str));
    pixmap2.convertFromImage(qembed_findImage_utility(str + "_clk"));
    DmsSkinButton *dmsSkinButton = new DmsSkinButton(m_208, pixmap, pixmap2, pixmap, "", true);
    dmsSkinButton->setFont(font2);
    m_208->setFixedWidth(28);
    dmsSkinButton->setFixedSize(28, 17);
    dmsSkinButton->move(0, dmsSkinButton->height() * s_buttonCount);
    dmsSkinButton->show();
    ++s_buttonCount;
    return dmsSkinButton;
}

void MainWindow::createFunBtn()
{
    m_204 = 1;
    if (m_phandle) {
        m_204 = m_phandle->getFunLevelFromFile();
        qDebug("FunctionLevel=%d", m_204);
    }
    if (!m_520 || m_phandle->getStateIsShow() != 0)
        m_212->hide();
    else
        m_212->show();
    for (int i = 0; i < 12; i++) {
        if (i != 5 && i != 7) {
            m_364[i] = AddButton(names[i]);
            m_pRecordObj->addToolBar(names[i], m_364[i]);
        }
        switch (i) {
        case 0:
            connect(m_364[0], SIGNAL(clicked()), this, SLOT(MakeMenuOnBtn_move()));
            break;
        case 1:
            connect(m_364[1], SIGNAL(clicked()), this, SLOT(MakeMenuOnBtn_point()));
            break;
        case 2:
            connect(m_364[2], SIGNAL(clicked()), this, SLOT(MakeMenuOnBtn_line()));
            break;
        case 3:
            connect(m_364[3], SIGNAL(clicked()), this, SLOT(MakeMenuOnBtn_arc()));
            break;
        case 4:
            connect(m_364[4], SIGNAL(clicked()), this, SLOT(MakeMenuOnBtn_circle()));
            break;
        case 5:
            if (m_204 > 1) {
                m_364[i] = AddButton(names[i]);
                m_pRecordObj->addToolBar(names[i], m_364[i]);
                connect(m_364[i], SIGNAL(clicked()), this, SLOT(MakeMenuOnBtn_conic()));
            }
            break;
        case 6:
            connect(m_364[6], SIGNAL(clicked()), this, SLOT(MakeMenuOnBtn_polygon()));
            break;
        case 7:
            if (m_204 > 1) {
                m_364[i] = AddButton(names[i]);
                m_pRecordObj->addToolBar(names[i], m_364[i]);
                connect(m_364[i], SIGNAL(clicked()), this, SLOT(MakeMenuOnBtn_vector()));
            }
            break;
        case 8:
            connect(m_364[8], SIGNAL(clicked()), this, SLOT(MakeMenuOnBtn_mess()));
            break;
        case 9:
            connect(m_364[9], SIGNAL(clicked()), this, SLOT(MakeMenuOnBtn_translate()));
            break;
        case 10:
            connect(m_364[10], SIGNAL(clicked()), this, SLOT(MakeMenuOnBtn_config()));
            break;
        case 11:
            connect(m_364[11], SIGNAL(clicked()), this, SLOT(MakeMenuOnBtn_courseware()));
            break;
        }
    }
    if (m_204 < 2) {
        DmsSkinButton *button = new DmsSkinButton(m_208, QPixmap(0), QPixmap(0), QPixmap(0), "", true);
        m_208->setFixedWidth(28);
        button->setFixedSize(28, 17);
        button->move(0, button->height() * 10);
        button->show();
        button = new DmsSkinButton(m_208, QPixmap(0), QPixmap(0), QPixmap(0), "", true);
        m_208->setFixedWidth(28);
        button->setFixedSize(28, 17);
        button->move(0, button->height() * 10);
        button->show();
    }
    initMenuBar();
}

void MainWindow::initMulDoc()
{
    m_544 = 0;
    m_548 = 0;
    m_528.clear();
}

void MainWindow::initUI()
{
    qApp->setDefaultCodec(QTextCodec::codecForName("GBK"));
    onInitMain();
    QFont font2(font());
    font2.setPointSize(16);
    setFont(font2);
    qApp->installEventFilter(this);
    setName(className());
    isApp = 1;
    clearWFlags(WStyle_ContextHelp);
    m_416 = true;
    m_pMainWin = this;
    m_232 = "";
    iRecordFlag = 0;
    m_216 = 0;
    m_520 = true;
    m_220 = true;
    m_492 = 0;
    m_524 = 0;
    m_240 = false;
    m_444 = false;
    m_412 = 0;
    SetCustomButtons(7);
    m_424 = 0;
    m_448 = new QMap<QString, QString>();
    loadMenuStringMap();
    m_pRecordObj = new DMSRecord();
    connect(m_pRecordObj, SIGNAL(playRecordEnded()), this, SLOT(UpdateTitlebar()));
    QFrame *frame = new QFrame(this);
    setCentralWidget(frame);
    QBoxLayout *layout = new QHBoxLayout(frame);
    m_208 = new QVBox(frame);
    m_228 = new DMS(frame);
    QColor color;
    color.setRgb(216, 216, 216);
    m_208->setBackgroundColor(color);
    m_228->setType(false);
    m_224 = m_228->m_160;
    m_212 = new QLabel(frame);
    m_212->setFont(QFont("times", 12, 50));
    QBoxLayout *layout2 = new QVBoxLayout();
    layout2->addWidget(m_228);
    layout2->addWidget(m_212);
    layout->addWidget(m_208);
    layout->addLayout(layout2);
    m_456 = 0;
    m_460 = 0;
    initMulDoc();
}

int MainWindow::loadMulDocObject(QString &name)
{
    QFile file(name);
    if (!(file.size() == 0 || !file.open(IO_ReadOnly))) {
        QDataStream s(&file);
        int magic = 0;
        int kind = 0;
        s >> magic;
        file.at(24);
        s >> kind;
        if (magic != 0x55aa55aa || kind != 1) {
            file.close();
            return m_224->loadAllObject(name);
        }
        file.at(64);
        int count = 0;
        int size = 0;
        s >> count;
        m_532.clear();
        m_528.clear();
        for (int i = 0; i < count; i++) {
            QString title;
            QString path;
            s >> title;
            s >> path;
            s >> size;
            if (size > 0) {
#ifdef __mips__
                // vendor quirk: >> allocates its own block, this one is lost; a size that is not the length of the block is not noticed
                char *data = new char[size];
                s >> data;
#else
                char *data = 0;
                uint length = 0;
                s.readBytes(data, length);
                if (size > (int)length)
                    size = length;
#endif
                QFile file2(path);
                file2.open(IO_WriteOnly);
                file2.writeBlock(data, size);
                file2.close();
                if (data)
                    delete[] data;
            }
            m_528.insert(title, path);
            m_532.push_back(title);
            if (i == 0)
                name = path;
        }
        file.close();
        loadDoc();
        if ("" != name && QFile::exists(name))
            return m_224->loadAllObject(name);
        return 1;
    } else {
        QMessageBox::warning(0, tr("警告"), tr("文件加载失败!!"));
        m_224->initialize();
        return 0;
    }
}

void MainWindow::loadFileFromDlg()
{
    if ("" != m_452) {
        if (loadMulDocObject(m_452) != 0) {
            m_236 = m_452;
            m_232 = m_452;
            m_232 = m_232.mid(m_232.findRev('/') + 1);
        }
        if (m_456)
            delete m_456;
        m_456 = 0;
        if (m_460)
            delete m_460;
        m_460 = 0;
    }
}

void MainWindow::actDocument()
{
    DMSMulDocDialog *dialog = new DMSMulDocDialog(this);
    dialog->loadDoc(m_528);
    if (dialog->exec(false) == 1) {
        m_528.clear();
        QMap<QString, QString> map = dialog->m_240;
        for (QMap<QString, QString>::Iterator it = map.begin(); it != map.end(); ++it)
            m_528.insert(it.key(), it.data());
        m_532.clear();
        QListBox *listBox = dialog->m_216;
        for (uint i = 0; i < listBox->count(); i++) {
            m_532.push_back(listBox->text(i));
        }
        loadDoc();
    }
    if (dialog)
        delete dialog;
}

DMSAction *MainWindow::AddActToMenu(QString name, DMSPopupMenu *popupMenu)
{
    QString text = (*m_448)[name];
    QPixmap pixmap;
    DMSAction *action = new DMSAction(name, this, 0, false);
    if (name != "") {
        pixmap.convertFromImage(qembed_findImage_utility(name));
        action->setIconSet(QIconSet(pixmap));
    }
    action->setMenuText(text);
    action->addTo(popupMenu);
    m_pRecordObj->addMenuItem(name, action);
    connect(action, SIGNAL(activated()), action, SLOT(emitActivate()));
    connect(action, SIGNAL(signalActivated(QString)), this, SLOT(addCurrOptObj( QString )));
    return action;
}

void MainWindow::MakeMenuOnBtn_courseware()
{
    DMSAction *action;
    DMSPopupMenu *popupMenu = MakeMenu(11);
    connect(popupMenu, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
    QPixmap pixmap;
    action = AddActToMenu("PosName", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(NamePosActClicked()));
    action = AddActToMenu("PosExp", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(ExpressionPosActClicked()));
    action = AddActToMenu("HideObjectName", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(HideObjectActClicked()));
    action = AddActToMenu("HideObject", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(ShowAllObjectActClicked()));
    action = AddActToMenu("PointLink", popupMenu);
    connect(action, SIGNAL(activated()), this, SLOT(PointLinkActClicked()));
    if (m_204 > 0) {
        action = AddActToMenu("ModulateControl", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(ShowIterateHandle()));
    }
    action = AddActToMenu("RegionControl", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(ShowRegionHandle()));
    action = AddActToMenu("VarColor", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(VariableColor()));
    popupMenu->PopupMe();
}

void MainWindow::MakeMenuOnBtn_config()
{
    DMSAction *action;
    DMSPopupMenu *popupMenu2;
    DMSPopupMenu *popupMenu = MakeMenu(10);
    connect(popupMenu, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
    QPixmap pixmap;
    action = AddActToMenu("Calculation", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(CalActClicked()));
    action = AddActToMenu("CommintHelp", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(CommitActClicked()));
    action = AddActToMenu("text", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(TextActClicked()));
    action = AddActToMenu("images", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(ImageActClicked()));
    action = AddActToMenu("CursorZoomIn", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(Zoomin()));
    action = AddActToMenu("CursorZoomOut", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(Zoomout()));
    if (m_204 > 0) {
        action = AddActToMenu("CoordinateMobile", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(MoveAxes()));
    }
    popupMenu->insertSeparator();
    QSize size(popupMenu->sizeHint());
    QPoint pt;
    pt.setX(popupMenu->m_244.x() + size.width() + 10);
    pt.setY(popupMenu->m_244.y() + size.height());
    pixmap.convertFromImage(qembed_findImage_utility("optbutton"));
    popupMenu2 = MakeMenu("optbutton", tr("操作按钮"), pt);
    connect(popupMenu2, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
    popupMenu2->setFont(QFont(popupMenu->font()));
    popupMenu->insertItem(QIconSet(pixmap), tr("操作按钮"), popupMenu2, 1007);
    connect(popupMenu, SIGNAL(highlighted(int)), this, SLOT(dealItemMenuAddOptObj(int)));
    action = AddActToMenu("showbutton", popupMenu2);
    connect(action, SIGNAL(activated ()), this, SLOT(showButtonActClicked()));
    action = AddActToMenu("cartoonbutton", popupMenu2);
    connect(action, SIGNAL(activated ()), this, SLOT(cartooonButtonActClicked()));
    action = AddActToMenu("movebutton", popupMenu2);
    connect(action, SIGNAL(activated ()), this, SLOT(moveButtonActClicked()));
    popupMenu->PopupMe();
}

void MainWindow::MakeMenuOnBtn_translate()
{
    DMSAction *action;
    DMSPopupMenu *popupMenu = MakeMenu(9);
    connect(popupMenu, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
    action = AddActToMenu("Animation", popupMenu);
    connect(action, SIGNAL(activated()), this, SLOT(moveControlActClicked()));
    action = AddActToMenu("mirroratpoint", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(MirrorPointActClicked()));
    action = AddActToMenu("mirroratline", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(MirrorLineActClicked()));
    action = AddActToMenu("RotatingPoint", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(RotateActClicked()));
    action = AddActToMenu("ZoomPoint", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(ScaleActClicked()));
    action = AddActToMenu("Translational", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(OffsetActClicked()));
    popupMenu->insertSeparator();
    if (m_204 > 0) {
        action = AddActToMenu("Transform", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(IterateActClicked()));
    }
    action = AddActToMenu("CircleLocus", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(CircleGuganActClicked()));
    action = AddActToMenu("locus", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(IntervalStepGuganActClicked()));
    popupMenu->PopupMe();
}

void MainWindow::MakeMenuOnBtn_mess()
{
    DMSAction *action;
    DMSPopupMenu *popupMenu2;
    DMSPopupMenu *popupMenu = MakeMenu(8);
    connect(popupMenu, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
    action = AddActToMenu("distance", popupMenu);
    connect(action, SIGNAL(activated()), this, SLOT(MeasureDistanceActClicked()));
    action = AddActToMenu("Protractor", popupMenu);
    connect(action, SIGNAL(activated()), this, SLOT(MeasureAngleActClicked()));
    action = AddActToMenu("circleangle", popupMenu);
    connect(action, SIGNAL(activated()), this, SLOT(MeasureAcuteAngleActClicked()));
    action = AddActToMenu("TwoLineangle", popupMenu);
    connect(action, SIGNAL(activated()), this, SLOT(MeasureTwoLineAngleActClicked()));
    action = AddActToMenu("Length", popupMenu);
    connect(action, SIGNAL(activated()), this, SLOT(LengthActClicked()));
    action = AddActToMenu("Radius", popupMenu);
    connect(action, SIGNAL(activated()), this, SLOT(RadiusActClicked()));
    action = AddActToMenu("Perimeter", popupMenu);
    connect(action, SIGNAL(activated()), this, SLOT(CircleActClicked()));
    action = AddActToMenu("Area", popupMenu);
    connect(action, SIGNAL(activated()), this, SLOT(AreaActClicked()));
    action = AddActToMenu("RatioLine", popupMenu);
    connect(action, SIGNAL(activated()), this, SLOT(LineRatioActClicked()));
    if (m_204 > 0) {
        action = AddActToMenu("Slope", popupMenu);
        connect(action, SIGNAL(activated()), this, SLOT(SlopeActClicked()));
        QSize size(popupMenu->sizeHint());
        QPoint pt;
    pt.setX(popupMenu->m_244.x() + size.width() + 10);
    pt.setY(popupMenu->m_244.y() + size.height());
        QPixmap pixmap;
        pixmap.convertFromImage(qembed_findImage_utility("SegmentThan"));
        popupMenu2 = MakeMenu("SegmentThan", tr("测量坐标"), pt);
        connect(popupMenu2, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
        popupMenu2->setFont(QFont(popupMenu->font()));
        popupMenu->insertItem(QIconSet(pixmap), tr("测量坐标"), popupMenu2, 1006);
        connect(popupMenu, SIGNAL(highlighted(int)), this, SLOT(dealItemMenuAddOptObj(int)));
        action = AddActToMenu("XSegmentThan", popupMenu2);
        connect(action, SIGNAL(activated()), this, SLOT(MeasureCoordXActClicked()));
        action = AddActToMenu("YSegmentThan", popupMenu2);
        connect(action, SIGNAL(activated()), this, SLOT(MeasureCoordYActClicked()));
    }
    popupMenu->PopupMe();
}

void MainWindow::MakeMenuOnBtn_vector()
{
    DMSAction *action;
    DMSPopupMenu *popupMenu2;
    DMSPopupMenu *popupMenu = MakeMenu(7);
    connect(popupMenu, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
    QPixmap pixmap;
    if (m_204 > 1) {
        action = AddActToMenu("vector", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(VectorActClicked()));
        action = AddActToMenu("vectorfrompoint", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(ParallelVectorActClicked()));
        action = AddActToMenu("VectorAddCommonPoint", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(VectorAddActClicked()));
        action = AddActToMenu("VectorReduceCommonPoint", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(VectorMinusClicked()));
        QSize size(popupMenu->sizeHint());
        QPoint pt;
    pt.setX(popupMenu->m_244.x() + size.width() + 10);
    pt.setY(popupMenu->m_244.y() + size.height());
        pixmap.convertFromImage(qembed_findImage_utility("VectorAdd"));
        popupMenu2 = MakeMenu("VectorAdd", tr("复数运算"), pt);
        connect(popupMenu2, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
        popupMenu2->setFont(QFont(popupMenu->font()));
        popupMenu->insertItem(QIconSet(pixmap), tr("复数运算"), popupMenu2, 1005);
        connect(popupMenu, SIGNAL(highlighted(int)), this, SLOT(dealItemMenuAddOptObj(int)));
        action = AddActToMenu("VectorAdd", popupMenu2);
        connect(action, SIGNAL(activated ()), this, SLOT(AddVectorActClicked()));
        action = AddActToMenu("VectorReduce", popupMenu2);
        connect(action, SIGNAL(activated ()), this, SLOT(MinusVectorActClicked()));
        action = AddActToMenu("VectorMultiply", popupMenu2);
        connect(action, SIGNAL(activated ()), this, SLOT(MultipleActClicked()));
        action = AddActToMenu("VectorDivided", popupMenu2);
        connect(action, SIGNAL(activated ()), this, SLOT(DivideActClicked()));
        action = AddActToMenu("VectorSquare", popupMenu2);
        connect(action, SIGNAL(activated ()), this, SLOT(PowActClicked()));
        action = AddActToMenu("conjecture", popupMenu2);
        connect(action, SIGNAL(activated ()), this, SLOT(VectorConjectureClicked()));
        action = AddActToMenu("Plural", popupMenu2);
        connect(action, SIGNAL(activated ()), this, SLOT(PluralNRootActClicked()));
    }
    popupMenu->PopupMe();
}

void MainWindow::MakeMenuOnBtn_polygon()
{
    DMSAction *action;
    DMSPopupMenu *popupMenu2;
    DMSPopupMenu *popupMenu3;
    DMSPopupMenu *popupMenu4;
    DMSPopupMenu *popupMenu = MakeMenu(6);
    connect(popupMenu, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
    QPixmap pixmap;
    QSize size(popupMenu->sizeHint());
    QPoint pt;
    pt.setX(popupMenu->m_244.x() + size.width() + 165);
    pt.setY(popupMenu->m_244.y() + size.height() - 40);
    pixmap.convertFromImage(qembed_findImage_utility("triangle8"));
    popupMenu2 = MakeMenu("triangle8", tr("特殊三角形"), pt);
    connect(popupMenu2, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
    popupMenu2->setFont(QFont(popupMenu->font()));
    popupMenu->insertItem(QIconSet(pixmap), tr("特殊三角形"), popupMenu2, 1002);
    connect(popupMenu, SIGNAL(highlighted(int)), this, SLOT(dealItemMenuAddOptObj(int)));
    action = AddActToMenu("triangle", popupMenu2);
    connect(action, SIGNAL(activated()), this, SLOT(EquilateraltriangleActClicked()));
    action = AddActToMenu("EqualTriangles", popupMenu2);
    connect(action, SIGNAL(activated()), this, SLOT(CallptriangleActClicked()));
    action = AddActToMenu("EqualRightTriangles", popupMenu2);
    connect(action, SIGNAL(activated()), this, SLOT(CallrtriangleActClicked()));
    action = AddActToMenu("RightTriangles", popupMenu2);
    connect(action, SIGNAL(activated()), this, SLOT(CalrtriangleActClicked()));
    if (m_204 > 0) {
        size = popupMenu->sizeHint();
        pt.setX(popupMenu->m_244.x() + size.width() + 70);
        pt.setY(popupMenu->m_244.y() + size.height());
        pixmap.convertFromImage(qembed_findImage_utility("CenterGravity"));
        popupMenu3 = MakeMenu("CenterGravity", tr("带心和辅助圆的三角形"), pt);
        connect(popupMenu3, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
        popupMenu3->setFont(QFont(popupMenu->font()));
        popupMenu->insertItem(QIconSet(pixmap), tr("带心和辅助圆的三角形"), popupMenu3, 1003);
        action = AddActToMenu("CenterGravity", popupMenu3);
        connect(action, SIGNAL(activated()), this, SLOT(FocustriangleActClicked()));
        action = AddActToMenu("Orthocenter", popupMenu3);
        connect(action, SIGNAL(activated()), this, SLOT(PCentertriangleActClicked()));
        action = AddActToMenu("Heart", popupMenu3);
        connect(action, SIGNAL(activated()), this, SLOT(ICentertriangleActClicked()));
        action = AddActToMenu("CircumCenter", popupMenu3);
        connect(action, SIGNAL(activated()), this, SLOT(OCentertriangleActClicked()));
        action = AddActToMenu("TangentialTriangle", popupMenu3);
        connect(action, SIGNAL(activated()), this, SLOT(ICircletriangleActClicked()));
        action = AddActToMenu("TriangleOutsideTangentially", popupMenu3);
        connect(action, SIGNAL(activated()), this, SLOT(OCircletriangleActClicked()));
    }
    size = popupMenu->sizeHint();
    pt.setX(popupMenu->m_244.x() + size.width() - 10);
    pt.setY(popupMenu->m_244.y() + size.height());
    pixmap.convertFromImage(qembed_findImage_utility("Parallelogram"));
    popupMenu4 = MakeMenu("SpecQuadrangle", tr("特殊四边形"), pt);
    connect(popupMenu4, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
    popupMenu4->setFont(QFont(popupMenu->font()));
    popupMenu->insertItem(QIconSet(pixmap), tr("特殊四边形"), popupMenu4, 1004);
    action = AddActToMenu("Parallelogram", popupMenu4);
    connect(action, SIGNAL(activated()), this, SLOT(CalparallelogramActClicked()));
    action = AddActToMenu("Diamond", popupMenu4);
    connect(action, SIGNAL(activated()), this, SLOT(CallozengeActClicked()));
    action = AddActToMenu("Square", popupMenu4);
    connect(action, SIGNAL(activated()), this, SLOT(CalsquareActClicked()));
    action = AddActToMenu("Rectangle", popupMenu4);
    connect(action, SIGNAL(activated()), this, SLOT(CalrectangularActClicked()));
    action = AddActToMenu("Trapezoidal", popupMenu4);
    connect(action, SIGNAL(activated()), this, SLOT(CaltrapezoidsActClicked()));
    action = AddActToMenu("IsoscelesTrapezoidal", popupMenu4);
    connect(action, SIGNAL(activated()), this, SLOT(CaltrapezoidsISActClicked()));
    action = AddActToMenu("RightAngletRapezoidal", popupMenu4);
    connect(action, SIGNAL(activated()), this, SLOT(CaltrapezoidsRAActClicked()));
    popupMenu->insertSeparator();
    action = AddActToMenu("polygon", popupMenu);
    connect(action, SIGNAL(activated()), this, SLOT(PolygonActClicked()));
    if (m_204 > 0) {
        action = AddActToMenu("NShape", popupMenu);
        connect(action, SIGNAL(activated()), this, SLOT(NPolygonActClicked()));
    }
    popupMenu->insertSeparator();
    action = AddActToMenu("RegionalFilled", popupMenu);
    connect(action, SIGNAL(activated()), this, SLOT(RegionActClicked()));
    action = AddActToMenu("LinearPlanning", popupMenu);
    connect(action, SIGNAL(activated()), this, SLOT(InequalAreaClicked()));
    popupMenu->PopupMe();
}

void MainWindow::MakeMenuOnBtn_conic()
{
    DMSAction *action;
    DMSPopupMenu *popupMenu = MakeMenu(5);
    connect(popupMenu, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
    if (m_204 > 1) {
        action = AddActToMenu("conic5", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(FiveConicActClicked()));
        action = AddActToMenu("FocusEllipse", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(FocusAndOnElliplseActClicked()));
        action = AddActToMenu("RealAxisEquale", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(MidAndTopElliplseActClicked()));
        action = AddActToMenu("TwoOpintParabola", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(Parabola1ActClicked()));
        action = AddActToMenu("RealAxisParabola", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(Parabola2ActClicked()));
        action = AddActToMenu("FocusHyperbolic", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(Hyperbola1ActClicked()));
        action = AddActToMenu("RealAxisHyperbolic", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(Hyperbola2ActClicked()));
        action = AddActToMenu("FunConic", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(FunctionConicActClicked()));
    }
    popupMenu->PopupMe();
}

void MainWindow::MakeMenuOnBtn_circle()
{
    DMSAction *action;
    DMSPopupMenu *popupMenu = MakeMenu(4);
    connect(popupMenu, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
    action = AddActToMenu("circle2", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(RadiusCircleActClicked()));
    action = AddActToMenu("CircleDiameter", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(DiameterCircleActClicked()));
    action = AddActToMenu("circlepointradius", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(LengthCircleActClicked()));
    action = AddActToMenu("circle3", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(ThreeCircleActClicked()));
    if (m_204 > 0) {
        action = AddActToMenu("circlearc", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(RadiusArcActClicked()));
        action = AddActToMenu("ThreePointsArc", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(ThreeArcActClicked()));
        action = AddActToMenu("ThreePointsBow", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(ThreeBowActClicked()));
        action = AddActToMenu("circlesector3", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(RadiusFanActClicked()));
        action = AddActToMenu("Incircle", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(IncircleActClicked()));
        action = AddActToMenu("CircumscribedCircle", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(CircumscribedCircleActClicked()));
    }
    popupMenu->PopupMe();
}

void MainWindow::MakeMenuOnBtn_arc()
{
    DMSAction *action;
    DMSPopupMenu *popupMenu = MakeMenu(3);
    connect(popupMenu, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
    action = AddActToMenu("TwoPointAngle", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(TwoAngleActClicked()));
    action = AddActToMenu("angularbisector", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(AngleBisectorActClicked()));
    action = AddActToMenu("NEquallyAngle", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(AngleNBisectorActClicked()));
    action = AddActToMenu("SingleArcLabel", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(AngleMarkActClicked()));
    action = AddActToMenu("DoubleArcLabel", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(DoubleArcAngleMarkActClicked()));
    action = AddActToMenu("RightAngle", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(RightArcAngleMarkActClicked()));
    popupMenu->PopupMe();
}

void MainWindow::MakeMenuOnBtn_line()
{
    DMSAction *action;
    DMSPopupMenu *popupMenu2;
    DMSPopupMenu *popupMenu = MakeMenu(2);
    connect(popupMenu, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
    QPixmap pixmap;
    action = AddActToMenu("join", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(ZLineActClicked()));
    action = AddActToMenu("segment", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(LineActClicked()));
    action = AddActToMenu("segmentfixed", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(LengthLineActClicked()));
    action = AddActToMenu("ray", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(RayActClicked()));
    action = AddActToMenu("orthogona", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(PerpendicularActClicked()));
    action = AddActToMenu("PerBisector", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(PerBisectorActClicked()));
    action = AddActToMenu("parallel", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(ParallelActClicked()));
    action = AddActToMenu("PerSegment", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(PerSegmentActClicked()));
    action = AddActToMenu("NumAxes", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(DMSThermometerActClicked()));
    if (m_204 > 0) {
        QSize size(popupMenu->sizeHint());
        QPoint pt;
    pt.setX(popupMenu->m_244.x() + size.width() + 10);
    pt.setY(popupMenu->m_244.y() + size.height());
        pixmap.convertFromImage(qembed_findImage_utility("tangent"));
        popupMenu2 = MakeMenu("tangent", tr("切线/标注"), pt);
        connect(popupMenu2, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
        popupMenu2->setFont(QFont(popupMenu->font()));
        popupMenu->insertItem(QIconSet(pixmap), tr("切线/标注"), popupMenu2, 1001);
        connect(popupMenu, SIGNAL(highlighted(int)), this, SLOT(dealItemMenuAddOptObj(int)));
        action = AddActToMenu("tangent", popupMenu2);
        connect(action, SIGNAL(activated ()), this, SLOT(TangentLineActClicked()));
        action = AddActToMenu("InsideSlicesCircle", popupMenu2);
        connect(action, SIGNAL(activated ()), this, SLOT(TangentInLineActClicked()));
        action = AddActToMenu("OutsideSlicesCircle", popupMenu2);
        connect(action, SIGNAL(activated ()), this, SLOT(TangentOutLineActClicked()));
        action = AddActToMenu("LineSingleLabel", popupMenu2);
        connect(action, SIGNAL(activated ()), this, SLOT(LineLabel1LActClicked()));
        action = AddActToMenu("LineDoubleLabel", popupMenu2);
        connect(action, SIGNAL(activated ()), this, SLOT(LineLabelActClicked()));
    }
    popupMenu->PopupMe();
}

void MainWindow::MakeMenuOnBtn_point()
{
    DMSAction *action;
    DMSPopupMenu *popupMenu = MakeMenu(1);
    connect(popupMenu, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
    QPixmap pixmap;
    action = AddActToMenu("newpoint", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(PointActClicked()));
    action = AddActToMenu("MarkPoint", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(CoordPointActClicked()));
    action = AddActToMenu("intersect", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(IntersectPointActClicked()));
    action = AddActToMenu("midpoint", popupMenu);
    connect(action, SIGNAL(activated ()), this, SLOT(MPointActClicked()));
    int n = m_204;
    if (n > 0) {
        action = AddActToMenu("RatioPoint", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(RatioPointActClicked()));
        action = AddActToMenu("ObjectPoint", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(ObjectInterPointClicked()));
        popupMenu->insertSeparator();
        action = AddActToMenu("SetParameters", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(ParameterActClicked()));
        action = AddActToMenu("FunctionPortrait", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(FunctionActClicked()));
        n = m_204;
    }
    if (n > 1) {
        action = AddActToMenu("FunctionReal", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(FunctionRealActClicked()));
        QSize size(popupMenu->sizeHint());
        QPoint pt;
    pt.setX(popupMenu->m_244.x() + size.width() + 10);
    pt.setY(popupMenu->m_244.y() + size.height());
        pixmap.convertFromImage(qembed_findImage_utility(QString("SolveFunction")));
        DMSPopupMenu *popupMenu2 = MakeMenu(QString("SolveFunction"), tr("解方程"), pt);
        connect(popupMenu2, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
        popupMenu->insertItem(QIconSet(pixmap), tr("解方程"), popupMenu2, 1000);
        connect(popupMenu, SIGNAL(highlighted(int)), this, SLOT(dealItemMenuAddOptObj(int)));
        action = AddActToMenu("SolveFun", popupMenu2);
        connect(action, SIGNAL(activated ()), this, SLOT(BinarySolveFunctionActClicked()));
        action = AddActToMenu("NewtonFun", popupMenu2);
        connect(action, SIGNAL(activated ()), this, SLOT(NewtonSolveFunctionActClicked()));
        action = AddActToMenu("FunctionIntegral", popupMenu);
        connect(action, SIGNAL(activated ()), this, SLOT(IntegralActClicked()));
    }
    popupMenu->PopupMe();
}

void MainWindow::MakeMenuOnBtn_move()
{
    DMSAction *action;
    DMSPopupMenu *popupMenu = MakeMenu(0);
    connect(popupMenu, SIGNAL(highlighted(int)), this, SLOT(setExplain(int)));
    action = AddActToMenu("Movepoint", popupMenu);
    connect(action, SIGNAL(activated()), this, SLOT(MoveActClicked()));
    action = AddActToMenu("Moveobject", popupMenu);
    connect(action, SIGNAL(activated()), this, SLOT(MoveObjActClicked()));
    action = AddActToMenu("Copyobject", popupMenu);
    connect(action, SIGNAL(activated()), this, SLOT(CopyActClicked()));
    popupMenu->PopupMe();
}

void MainWindow::saveCurrDoc()
{
    QString name = m_544->tab(m_544->currentTab())->text();
    QString path = m_528[name];
    if ("" == path) {
        if ((int)m_pDMSObjectList->m_4.count() > 0) {
            char buf[L_tmpnam];
            tmpnam(buf);
            path = buf;
            path.append(".dms");
            m_528[name] = path;
            m_224->saveAllObject(path);
        }
    } else {
        if (m_pDMSObjectList->m_68)
            m_224->saveAllObject(path);
    }
}

void MainWindow::changeDocument(int index)
{
    if (m_548 == index)
        return;
    QString name = m_544->tab(m_548)->text();
    QString path = m_528[name];
    if ("" == path) {
        if ((int)m_pDMSObjectList->m_4.count() > 0) {
            char buf[L_tmpnam];
            tmpnam(buf);
            path = buf;
            path.append(".dms");
            m_528[name] = path;
            m_224->saveAllObject(path);
        }
    } else {
        if (m_pDMSObjectList->m_68)
            m_224->saveAllObject(path);
    }
    name = m_544->tab(index)->text();
    path = m_528[name];
    if ("" == path)
        m_224->initialize();
    else
        m_224->loadAllObject(path);
    m_548 = index;
}

int MainWindow::saveMulDocObject(QString &name)
{
    int count = m_528.count();
    if (count < 2)
        return m_224->saveAllObject(name);
    saveCurrDoc();
    QByteArray data;
    QDataStream s(data, IO_WriteOnly);
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 1;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << count;
    QString title("");
    QString path("");
    for (uint i = 0; i < m_532.size(); i++) {
        title = m_532[i];
        if (m_528.contains(title)) {
            path = m_528[title];
            s << title;
            s << path;
            if ("" == path) {
                s << 0;
            } else {
                QFile file(path);
                uint size = file.size();
                file.open(IO_ReadOnly);
                char *buf = new char[size];
                file.readBlock(buf, size);
                s << (int)size;
                s.writeBytes(buf, size);
                file.close();
                if (buf)
                    delete[] buf;
            }
        }
    }
    FILE *file = fopen(NOAH_PATH_C(QTextCodec::codecForName("GBK")->fromUnicode(name).data()), "wb");
    if (file) {
        fwrite(data.data(), data.size(), 1, file);
        fclose(file);
    } else {
        QMessageBox::warning(0, tr("警告"), tr("文件保存失败!!!"));
        if (QFile::exists(name))
            QFile::remove(name);
    }
    return 1;
}

void MainWindow::saveDmsFile(QString file)
{
    QString str(file);
    if (str != "") {
        int error = 0;
        QString total;
        QString free;
        if (str.find("UsrDisk") > 0) {
            if ((uint)GetDiskFreeSize("/mnt/UsrDisk/") < 0x100000)
                error = 1;
        } else if (str.find("mmc") > 0 && Global::Np1000_getSdSize(total, free) && free.toDouble() >= 1.0) {
        } else {
            error = 1;
        }
        if (error == 0) {
            saveMulDocObject(str);
            bool small = QFile(str).size() < 55;
            if (small)
                error = 2;
        }
        if (error == 1) {
            QMessageBox::information(this, tr("警告"), tr("文件保存失败,可能是存储空间不足."));
        } else if (error == 2) {
            QMessageBox::information(this, tr("警告"), tr("文件保存失败,可能是存储空\n间不足或者是名称不合法."));
            if (QFile::exists(str))
                QFile::remove(str);
        }
#ifndef NOAH_HOST_PORT
        sync();
        system("cat /proc/jz/ssfdc ");
#endif
    }
}

void MainWindow::EndSaveDlg()
{
    if (m_412->result() != 1)
        return;
    QString str = m_412->GetSaveFileName();
    if (str != "") {
        if (str.right(4) != QString("*.dms").right(4)) {
            str = str + QString("*.dms").right(4);
            if (QFile::exists(str)) {
                m_412->show();
                if (QMessageBox::warning(m_412, tr("提示"), tr("文件已存在,确定替换？"), tr("是"), tr("否"), 0, 0, 1) != 0)
                    return;
                m_412->close(false);
            }
        }
        saveDmsFile(str);
    }
}

void MainWindow::saveDmsFile()
{
    QString str = saveFileDialog("");
    saveDmsFile(str);
}

void MainWindow::actSaveFile()
{
    if (!m_416)
        return;
    DMSMessageBox::s_bInitialed = 0;
    s_strGlobalStr = "";
    saveDmsFile();
}

void MainWindow::actNewBoard()
{
    if (m_240)
        return;
    if (m_416 && m_pDMSObjectList->m_68) {
        s_workExplain = "";
        int ret = QMessageBox::information(this, tr("提示"), tr("是否保存更改?"), tr("是"), tr("否"), tr("取消"), 0, 2);
        if (ret == 0) {
            DMSMessageBox::s_bInitialed = 0;
            s_strGlobalStr = "";
            saveDmsFile();
        } else if (ret == 1) {
            DMSMessageBox::s_bInitialed = 0;
            s_strGlobalStr = "";
        } else {
            return;
        }
        m_224->initialize();
        initMulDocValue();
        m_232 = "";
    } else {
        m_224->initialize();
        m_232 = "";
        initMulDocValue();
    }
}

bool MainWindow::eventFilter(QObject *obj, QEvent *e)
{
    if (e->type() == QEvent::KeyPress || e->type() == QEvent::KeyRelease) {
        ushort key = ((QKeyEvent *)e)->key();
        if (key == Qt::Key_Menu)
            return true;
        if (key == Qt::Key_Help) {
            if (!isActiveWindow())
                return true;
            if (s_helpShown)
                return true;
            s_helpShown = true;
            m_224->drawDMSshape(1);
            s_helpShown = false;
            return true;
        }
        if (key == Qt::Key_Escape && isActiveWindow()) {
            if (m_416 && m_pDMSObjectList->m_68) {
                int ret = QMessageBox::information(this, tr("提示"), tr("是否保存更改?"), tr("是"), tr("否"), tr("取消"), 0, 2);
                if (ret == 0) {
                    saveDmsFile();
                    close(false);
                } else if (ret == 1) {
                    m_pDMSObjectList->m_68 = false;
                    close(false);
                }
                return true;
            }
            close(false);
            return true;
        }
    }
    return QMainWindow::eventFilter(obj, e);
}

void MainWindow::closeEvent(QCloseEvent *closeEvent2)
{
    int n;
    if (!m_416) {
        m_224->initialize();
    } else if (m_pDMSObjectList->m_68) {
        n = QMessageBox::information(this, tr("提示"), tr("是否保存更改?"), tr("是"), tr("否"), tr("取消"), 0, 2);
        switch (n) {
        case 0:
            saveDmsFile();
            break;
        case 2:
            return;
            break;
        }
    }
    QWidget::closeEvent(closeEvent2);
    signalClose();
}

void MainWindow::ButtonClicked(WindowDecorationInterface::Button button)
{
    if (m_phandle)
        m_phandle->m_460 = 0;
    if (!m_520)
        return;
    if (button == 5) {
        actUndo();
        if (iRecordFlag == 1)
            m_pRecordObj->addCurrOperObj(0, "undo");
    } else if (button == 6) {
        if (iRecordFlag == 0) {
            iRecordFlag = 1;
            m_224->saveAllObjectRecord(false, "");
            if (m_pRecordObj)
                m_pRecordObj->initRecord(false);
        } else if (iRecordFlag == 1) {
            iRecordFlag = 0;
            if (m_pRecordObj)
                m_pRecordObj->m_54 = true;
        } else if (iRecordFlag == 2) {
            iRecordFlag = 3;
            if (!m_pRecordObj->m_52) {
                if (m_pRecordObj->m_53) {
                    m_224->initialize();
                    m_224->loadAllObject(m_236);
                    iRecordFlag = 3;
                }
                m_pRecordObj->playRecord();
            } else {
                m_pRecordObj->playRecordContinue();
            }
        } else if (iRecordFlag == 3) {
            iRecordFlag = 2;
            if (m_pRecordObj)
                m_pRecordObj->pauseRecord();
        }
        UpdateTitlebar();
    } else if (button == 4) {
        m_224->drawDMSshape(1);
    } else if (m_216 == 0) {
        switch (button) {
        case 7:
            m_440->PopupMe();
            break;
        case 8:
            m_436->PopupMe();
            break;
        case 9:
            m_432->PopupMe();
            if (iRecordFlag == 1)
                m_pRecordObj->addCurrOperObj(0, "editbar");
            break;
        case 10:
            m_428->PopupMe();
            break;
        }
    } else if (m_216 == 1) {
        switch (button) {
        case 7:
            if (m_220) {
                QString str("/tmp/tmpsendfile.dms");
                if (QFile::exists(str))
                    QFile::remove(str);
                saveMulDocObject(str);
                sendFile(str);
            }
            break;
        case 8:
            m_440->PopupMe();
            break;
        case 9:
            m_436->PopupMe();
            break;
        case 10:
            m_432->PopupMe();
            if (iRecordFlag == 1)
                m_pRecordObj->addCurrOperObj(0, "editbar");
            break;
        case 11:
            m_428->PopupMe();
            break;
        }
    } else if (m_216 == 2) {
        switch (button) {
        case 7:
            if (m_220) {
                QString str("/tmp/tmpsendfile.dms");
                if (QFile::exists(str))
                    QFile::remove(str);
                saveMulDocObject(str);
                sendFile(str);
            }
            break;
        case 8:
            selectedStutent();
            break;
        case 9:
            m_440->PopupMe();
            break;
        case 10:
            m_436->PopupMe();
            break;
        case 11:
            m_432->PopupMe();
            if (iRecordFlag == 1)
                m_pRecordObj->addCurrOperObj(0, "editbar");
            break;
        case 12:
            m_428->PopupMe();
            break;
        }
    }
}
