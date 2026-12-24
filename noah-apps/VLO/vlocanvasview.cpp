/* vlocanvasview.cpp -- VLOCanvasView, the optics bench work area (vendor
 * TU 0x537360..0x5502D0 with its QList<> instances, static initialiser
 * 0x539EBC). See vlocanvasview.h. Functions are in the vendor's address
 * order.
 *
 * Verification: checked against the disassembly only (first pass). */

#include <qpainter.h>
#include "vlocanvasview.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif
#include "vlomainwindow.h"
#include "vlocoorditem.h"
#include "vlokernel.h"
#include "vloutensil.h"
#include "vlosqumedium.h"
#include "vlotrimedium.h"
#include "vlorealconvex.h"
#include "vlorealconcave.h"
#include "vloidealconvex.h"
#include "vloidealconcave.h"
#include "vloconvexmirror.h"
#include "vloconcavemirror.h"
#include "vloplanemirror.h"
#include "vlodotlamphouse.h"
#include "vloray.h"
#include "vlolightbeam.h"
#include "vlolightobject.h"
#include "vlowhitescreen.h"
#include "vlonote.h"
#include "vloanimationbutton.h"
#include "vlolinesegment.h"
#include "vloprotractor.h"
#include "vlopropdialog.h"
#include "vlolabsetdialog.h"
#include "vlowhitescreenwidget.h"
#include "vlodonghuapro.h"
#include "vlodotlamphousewidget.h"
#include "vlnoteedit.h"
#include "nk2messagebox.h"
#include "vlstorage.h"
#include <qpopupmenu.h>
#include <qtimer.h>
#include <qdatetime.h>
#include <string.h>
#include <qlist.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <qwidgetstack.h>

extern QString PICS_PATH;

bool gbShowDotWidget;
double gDotlampHouseHeightRate = 1.0;    /* .data 0x5d4120 */

static QString s_strUsedUp = "\xd5\xe2\xd6\xd6\xc6\xf7\xbc\xfe\xd2\xd1\xd3\xc3\xcd\xea\xc1\xcb!" /* GBK "这种器件已用完了!" */;
static QString s_strAskDelete = "\xd2\xaa\xc9\xbe\xb3\xfd\xcb\xf9\xd1\xa1\xc6\xf7\xbc\xfe\xc2\xf0\xa3\xbf" /* GBK "要删除所选器件吗？" */;
static QString s_strNLNotDH = "\xc6\xd5\xcd\xa8\xcf\xdf\xb2\xbb\xc4\xdc\xd7\xf7\xce\xaa\xb6\xaf\xbb\xad\xc6\xf7\xbc\xfe" /* GBK "普通线不能作为动画器件" */;
static QString s_strSelectPart = "\xc7\xeb\xd1\xa1\xd4\xf1\xd2\xd1\xd1\xa1\xd6\xd0\xc6\xf7\xbc\xfe\xd2\xbb\xb8\xf6\xd2\xc6\xb6\xaf\xb2\xbf\xb7\xd6" /* GBK "请选择已选中器件一个移动部分" */;
static QString s_strAlongNL = "\xd2\xc6\xb6\xaf\xb6\xaf\xbb\xad\xb1\xd8\xd0\xeb\xd1\xd8\xd7\xc5\xd2\xbb\xcc\xf5\xc6\xd5\xcd\xa8\xcf\xdf" /* GBK "移动动画必须沿着一条普通线" */;
static QString s_strRotateType = "\xc6\xf7\xbc\xfe\xb1\xd8\xd0\xeb\xce\xaa\xd5\xe6\xca\xb5\xcd\xb9\xcd\xb8\xbe\xb5\xa1\xa2\xd5\xe6\xca\xb5\xb0\xbc\xcd\xb8\xbe\xb5\xa1\xa2\xcd\xb9\xc3\xe6\xbe\xb5\xa1\xa2\xb0\xbc\xc3\xe6\xbe\xb5" /* GBK "器件必须为真实凸透镜、真实凹透镜、凸面镜、凹面镜" */;
static QColor s_color(80, 80, 80);
/* The popup menu texts; the index is the item id. */
static const QString s_strMenu[6] = {
    "\xca\xb5\xd1\xe9\xc9\xe8\xd6\xc3" /* GBK "实验设置" */, "\xb8\xb4\xd6\xc6" /* GBK "复制" */, "\xbc\xf4\xc7\xd0" /* GBK "剪切" */, "\xd5\xb3\xcc\xf9" /* GBK "粘贴" */, "\xc9\xbe\xb3\xfd" /* GBK "删除" */, "\xca\xf4\xd0\xd4" /* GBK "属性" */
};
static const QString s_strPics[14] = {
    "0.png", "1.png", "2.png", "3.png", "4.png", "5.png", "6.png",
    "00.png", "11.png", "22.png", "33.png", "44.png", "55.png", "66.png"
};

QPoint gDotPos;
QList<utensil_struct> g_utensilStruct;
QList<VLOUtensil> g_utensilDHList;

void VLOCanvasView::initVar()
{
    m_bPressed = 0;
    m_iCurX = width() / 2;
    m_iCurY = height() / 2;
    m_iPressX = m_iCurX;
    m_iPressY = m_iCurY;
    m_bAutoRun = 0;
    m_bPlaying = 0;
    m_bPaused = 0;
    m_bLoading = 0;
    m_bModified = 0;
    m_bLongPressed = 0;
    m_dhPro = 0;
    m_dotWidget = 0;
    for (int i = 0; i < 10; i++)
        m_wsWidget[i] = 0;
    m_bWarned = 0;
    m_animTimer = 0;
    m_b464 = false;
}

void VLOCanvasView::closeWidget()
{
    if (m_dhPro) {
        delete m_dhPro;
        m_dhPro = 0;
    }
    g_tCreateType = UT_NULL;
}

void VLOCanvasView::hideDotLampHouseRealPic()
{
    if (m_dotWidget == 0)
        return;
    m_dotWidget->hide();
}

long VLOCanvasView::judgeShowHideDotWidget()
{
    if (m_dotWidget == 0)
        return 0;
    return m_dotWidget->isVisible();
}

void VLOCanvasView::hideDotLampHouseWidget()
{
    hideDotLampHouseRealPic();
}

void VLOCanvasView::showWhiteScreenWidget(int i)
{
    m_wsWidget[i]->show();
}

void VLOCanvasView::hideWhiteScreenWidget()
{
    for (int i = 0; i < 10; i++) {
        if (gnRelateNum[i] != 0)
            m_wsWidget[i]->hide();
    }
}

long VLOCanvasView::getShowHideWSWidget(int i)
{
    return m_wsWidget[i]->isVisible();
}

bool VLOCanvasView::getAutoRunFlag()
{
    return m_bAutoRun != 0;
}

long VLOCanvasView::findObject(int x, int y)
{
    g_pSelectedOne = 0;
    for (VLOUtensil* u = g_utensilList.first(); u; u = g_utensilList.next()) {
        if (u->containsPoint(x, y)) {
            g_pSelectedOne = u;
            return 1;
        }
    }
    return 0;
}

void VLOCanvasView::paintEvent(QPaintEvent*)
{
    bitBlt(this, 0, 0, &m_buffer);
}

/* A window for the selected white screen, in the first free slot (slot
 * 0 when all ten are taken). */
void VLOCanvasView::createWhiteWidget()
{
    int n = 0;
    for (int i = 0; i < 10; i++) {
        if (gnRelateNum[i] == 0) {
            n = i;
            break;
        }
    }
    m_wsWidget[n] = new VLOWhiteScreenWidget(((VLOWhiteScreen*)g_pSelectedOne)->getWhiteScreenHeight(),
                                             parentWidget(), "whitescreenwidget");
    m_wsWidget[n]->move(g_pSelectedOne->m_point1.x() + 10, g_pSelectedOne->m_point1.y());
    m_wsWidget[n]->show();
    gnRelateNum[n] = n + 1;
    ((VLOWhiteScreen*)g_pSelectedOne)->setID(n + 1);
}

void VLOCanvasView::stop()
{
    if (m_bPlaying || m_bPaused) {
        m_timer->stop();
        m_bPlaying = 0;
        m_bPaused = 0;
    }
    emit stopped();
}

void VLOCanvasView::pause()
{
    if (!m_bPaused) {
        m_timer->stop();
        m_bPaused = 1;
        m_bPlaying = 0;
    }
    emit played();
}

void VLOCanvasView::play()
{
    if (!m_bPlaying) {
        m_bPlaying = 1;
        m_bPaused = 0;
        m_timer->start(200, true);
    }
    emit played();
}

/* The candle window; its picture is scaled by how far the selected
 * object is from the axis relative to the lamp. */
void VLOCanvasView::showDotLampHouseRealPic()
{
    if (m_dotWidget) {
        if (g_pSelectedOne && g_pSelectedOne->getType() == UT_DOT_LAMP_HOUSE) {
            double d = (double)gDotPos.y() - (double)g_iCentreY;
            int y = g_pSelectedOne->getPoint1().y();
            if (d == 0.0) {
                gDotlampHouseHeightRate = 0.0;
            } else {
                gDotlampHouseHeightRate = ((double)y - (double)g_iCentreY) / d;
                if (gDotlampHouseHeightRate < 0.0)
                    gDotlampHouseHeightRate = 0.0 - gDotlampHouseHeightRate;
            }
        }
        m_dotWidget->setDotHeightRate(gDotlampHouseHeightRate);
        m_dotWidget->repaint(0, 0, m_dotWidget->width(), m_dotWidget->height(), true);
        m_dotWidget->show();
    } else {
        m_dotWidget = new VLODotLampHouseWidget(this, "dotlamphousewidget");
        m_dotWidget->move(30, 26);
        m_dotWidget->show();
    }
}

void VLOCanvasView::showDotLampHouseWidget()
{
    showDotLampHouseRealPic();
}

void VLOCanvasView::setKey(UTENSIL_TYPE t)
{
    printf("ick: %d\n", t);
    g_tCreateType = t;
}

/* uncalled */
int vloLineCoord(void*, QPoint p1, QPoint p2, int v, bool byX)
{
    int dx = p2.x() - p1.x();
    int dy = p2.y() - p1.y();
    if (!byX)
        return p1.x() + (v - p1.y()) * dx / dy;
    return p1.y() + (v - p1.x()) * dy / dx;
}

/* The outline of the utensil being created, over the bench. */
void VLOCanvasView::readyToCreateObject()
{
    int x1 = m_iPressX;
    int y1 = m_iPressY;
    int x2 = m_iCurX;
    int y2 = m_iCurY;
    QImage img;
    QPixmap pm;
    img = m_buffer;
    pm = img;
    QPainter p(&pm);
    p.setPen(red);
    switch (g_tCreateType) {
    case UT_SQU_MEDIUM:     VLOSquMedium::drawReadyGraph(p, QPoint(x1, y1), QPoint(x2, y2)); break;
    case UT_TRI_MEDIUM:     VLOTriMedium::drawReadyGraph(p, QPoint(x1, y1), QPoint(x2, y2)); break;
    case UT_REAL_CONVEX:    VLORealConvex::drawReadyGraph(p, QPoint(x1, y1), QPoint(x2, y2)); break;
    case UT_REAL_CONCAVE:   VLORealConcave::drawReadyGraph(p, QPoint(x1, y1), QPoint(x2, y2)); break;
    case UT_IDEAL_CONVEX:   VLOIdealConvex::drawReadyGraph(p, QPoint(x1, y1), QPoint(x2, y2)); break;
    case UT_IDEAL_CONCAVE:  VLOIdealConcave::drawReadyGraph(p, QPoint(x1, y1), QPoint(x2, y2)); break;
    case UT_CONVEX_MIRROR:  VLOConvexMirror::drawReadyGraph(p, QPoint(x1, y1), QPoint(x2, y2)); break;
    case UT_CONCAVE_MIRROR: VLOConcaveMirror::drawReadyGraph(p, QPoint(x1, y1), QPoint(x2, y2)); break;
    case UT_PLANE_MIRROR:   VLOPlaneMirror::drawReadyGraph(p, QPoint(x1, y1), QPoint(x2, y2)); break;
    case UT_DOT_LAMP_HOUSE: VLODotLampHouse::drawReadyGraph(p, QPoint(x1, y1), QPoint(x2, y2)); break;
    case UT_RAY:            VLORay::drawReadyGraph(p, QPoint(x1, y1), QPoint(x2, y2)); break;
    case UT_LIGHT_BEAM:     VLOLightBeam::drawReadyGraph(p, QPoint(x1, y1), QPoint(x2, y2)); break;
    case UT_LIGHT_OBJECT:   VLOLightObject::drawReadyGraph(p, QPoint(x1, y1), QPoint(x2, y2)); break;
    case UT_WHITE_SCREEN:   VLOWhiteScreen::drawReadyGraph(p, QPoint(x1, y1), QPoint(x2, y2)); break;
    case UT_LINE_SEGMENT:   VLOLineSegment::drawReadyGraph(p, QPoint(x1, y1), QPoint(x2, y2)); break;
    case UT_PROTRACTOR:     VLOProtractor::drawReadyGraph(p, QPoint(x1, y1), QPoint(x2, y2)); break;
    default: break;
    }
    p.end();
    bitBlt(this, 0, 0, &pm);
}

/* Creates the utensil of g_tCreateType. A new utensil with no valid
 * colour gets white and the experiment's line width. */
long VLOCanvasView::createObject()
{
    int t = g_tCreateType;
    g_tCreateType = UT_NULL;
    typedef VLOUtensil* (VLOCanvasView::*CreateFunc)();
    CreateFunc f = m_createFunc[t];
    VLOUtensil* u = 0;
    if (f)
        u = (this->*f)();
    if (u) {
        if (!m_bLoading) {
            QColor c(u->m_lineColor);
            if (!c.isValid()) {
                u->setLineColor(QColor(0xffffff));
                u->setLineWidth(g_iLineWidth);
            }
            u->attrChanged();
        }
        appendToUtensilList(u);
        g_pSelectedOne = u;
        return 1;
    }
    return 0;
}

/* Drag feedback: the selected utensil's picture (or the part being
 * moved) at the pen, or the crosshair after a long press. */
void VLOCanvasView::drawMovingObject()
{
    if (m_backup.isNull())
        return;
    QPainter p(&m_buffer);
    p.setBrush(NoBrush);
    if (!m_bLongPressed) {
        if (g_pSelectedOne && (!m_bAutoRun || g_pSelectedOne->getType() != UT_BUTTON)) {
            QRect r;
            int dx = m_iCurX - m_iPressX;
            int dy = m_iCurY - m_iPressY;
            if (g_pSelectedOne->hasSelectedPart()) {
                p.setPen(red);
                r = g_pSelectedOne->tryToMoveSelectedPart(dx, dy);
                p.drawRect(r);
            } else {
                r = g_pSelectedOne->baseRect();
                r.moveBy(dx, dy);
                if (g_pSelectedOne->getImage())
                    p.drawImage(r.left(), r.top(), *g_pSelectedOne->getImage());
            }
        }
    } else {
        p.setPen(red);
        p.drawLine(0, m_iCurY, width(), m_iCurY);
        p.drawLine(m_iCurX, 0, m_iCurX, height());
    }
    p.end();
    repaint(0, 0, width(), height(), false);
    m_buffer = m_backup;
}

/* A drag starts once the pen moves more than 2 pixels from where it went
 * down (or the long press timer has already fired). */
void VLOCanvasView::mouseMoveEvent(QMouseEvent* e)
{
    QWidget::mouseMoveEvent(e);
    if (!e || !m_bPressed)
        return;
    m_iCurX = e->x();
    m_iCurY = e->y();
    if (g_tCreateType != UT_NULL) {
        readyToCreateObject();
    } else if (g_pSelectedOne) {
        if (!m_longPressTimer->isActive() || fabs((double)(m_iPressX - m_iCurX)) > 2.0
            || fabs((double)(m_iPressY - m_iCurY)) > 2.0) {
            m_longPressTimer->stop();
            m_bModified = 1;
            drawMovingObject();
        }
    } else if (m_bLongPressed) {
        m_longPressTimer->stop();
        m_bModified = 1;
        drawMovingObject();
    }
}

void VLOCanvasView::showWarningRotate()
{
    NK2MessageBox::warning(this, "", tr(s_strRotateType.latin1()),
                           QString::null, QString::null, QString::null);
}

void VLOCanvasView::showWarningAlong()
{
    NK2MessageBox::warning(this, "", tr(s_strAlongNL.latin1()),
                           QString::null, QString::null, QString::null);
}

void VLOCanvasView::showWarningPart()
{
    NK2MessageBox::warning(this, "", tr(s_strSelectPart.latin1()),
                           QString::null, QString::null, QString::null);
}

void VLOCanvasView::showWarningNL()
{
    NK2MessageBox::warning(this, "", tr(s_strNLNotDH.latin1()),
                           QString::null, QString::null, QString::null);
}

/* The arrow from the axis up to a lamp's image point (dotted for a
 * virtual image) and the image height. */
void VLOCanvasView::drawRelatingX(QPainter& p, VLODotLampHouse* d, const VLOPoint& pt, long b)
{
    int x = (int)pt.x;
    int y = (int)pt.y;
    int cy = g_iCentreY;
    if (d->getRelatingX()) {
        if (b)
            p.setPen(QPen(QColor(d->m_lineColor), g_iLineWidth, SolidLine));
        else
            p.setPen(QPen(QColor(d->m_lineColor), g_iLineWidth, DotLine));
        int h = cy - y;
        int ay;
        if (h > 0)
            ay = cy - h + 8;
        else
            ay = cy - h - 8;
        p.moveTo(x - 3, cy);
        p.lineTo(x + 3, cy);
        p.lineTo(x + 3, ay);
        p.lineTo(x + 6, ay);
        p.lineTo(x, y);
        p.lineTo(x - 6, ay);
        p.lineTo(x - 3, ay);
        p.lineTo(x - 3, cy);
    }
    if (d->getShowRelatinHeight()) {
        double h = (double)cy - pt.y;
        p.setPen(QPen(QColor(d->m_lineColor), 1, SolidLine));
        p.drawText(x, (y + cy) / 2, QString::number(getNumPrec(h, 2)));
    }
}

/* The images the kernel found. Virtual images only when the matching
 * reverse prolongation is switched on. */
void VLOCanvasView::drawImaging(QPainter& p)
{
    for (int i = 0; i < g_KernelImagingList.count(); i++) {
        VLOKernelImagimg* img = g_KernelImagingList.at(i);
        VLOUtensil* u = img->owner;
        if (u == 0)
            continue;
        if (u->getType() == UT_DOT_LAMP_HOUSE) {
            if (img->bReal || (img->bFanYan && g_bDrawReflectRevProlong)
                || (!img->bFanYan && g_bDrawRefractRevProlong))
                drawRelatingX(p, (VLODotLampHouse*)u, img->pt, img->bReal);
        } else if (u->getType() == UT_LIGHT_OBJECT) {
            if (img->bReal || (img->bFanYan && g_bDrawReflectRevProlong)
                || (!img->bFanYan && g_bDrawRefractRevProlong))
                ((VLOLightObject*)u)->drawImaging(p, QPoint((int)img->pt.x, (int)img->pt.y),
                                                  QPoint((int)img->pt2.x, (int)img->pt2.y),
                                                  img->bReal);
        }
    }
}

/* Builds the popup for the selection (or the empty bench). */
void VLOCanvasView::initPopupMenu()
{
    if (m_popup == 0) {
        m_popup = new QPopupMenu(this);
        m_popup->setFont(font());
    }
    m_popup->clear();
    if (g_pSelectedOne == 0) {
        if (m_clipList.count()) {
            m_popup->insertItem(tr(s_strMenu[3].latin1()), 3);
            m_popup->insertSeparator();
        }
        m_popup->insertItem(tr(s_strMenu[0].latin1()), 0);
    } else {
        m_popup->insertItem(tr(s_strMenu[1].latin1()), 1);
        m_popup->insertItem(tr(s_strMenu[2].latin1()), 2);
        m_popup->insertItem(tr(s_strMenu[4].latin1()), 4);
        m_popup->insertSeparator();
        m_popup->insertItem(tr(s_strMenu[5].latin1()), 5);
    }
}

VLOUtensil* VLOCanvasView::createProtractor()
{
    if (VLOProtractor::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    VLOProtractor* u = new VLOProtractor();
    if (u) {
        u->setPoint1(QPoint(m_iPressX, m_iPressY));
        u->setPoint2(QPoint(m_iCurX, m_iCurY));
        u->setPoint3(QPoint(m_iPressX * 2 - m_iCurX, m_iCurY));
    }
    return u;
}

VLOUtensil* VLOCanvasView::createLineSegment()
{
    if (VLOLineSegment::s_iNum >= 20) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    VLOLineSegment* u = new VLOLineSegment();
    if (u) {
        u->setPoint1(QPoint(m_iPressX, m_iPressY));
        u->setPoint2(QPoint(m_iCurX, m_iCurY));
    }
    return u;
}

/* The animation button for the DongHua dialog's settings (both points
 * at the pen). */
VLOUtensil* VLOCanvasView::createButton()
{
    VLOAnimationButton* u = new VLOAnimationButton();
    if (u) {
        u->setPoint1(QPoint(m_iCurX, m_iCurY));
        u->setPoint2(QPoint(m_iCurX, m_iCurY));
    }
    if (m_dhPro) {
        QString text = m_dhPro->getWenZiText();
        u->setShowLineEditText(text);
        QString move = m_dhPro->getMoveQiJian();
        u->setMoveQiJian(move);
        QString part = m_dhPro->getMovePartQiJian();
        u->setPartMoveQiJian(part);
        QString along = m_dhPro->getAlongQiJian();
        u->setAlongQiJian(along);
        u->setMoveWaytoMove(m_dhPro->getWaytoMove());
        u->setSpeedtoMove(m_dhPro->getSpeedMove());
        QString rotate = m_dhPro->getRotateQiJian();
        u->setRotateQiJian(rotate);
        u->setRotateWaytoMove(m_dhPro->getWaytoRotate());
        u->setRotateStartAngle(m_dhPro->getStartAngle());
        u->setRotateEndAngle(m_dhPro->getEndAngle());
        u->setSpeedtoRotate(m_dhPro->getSpeedRotate());
        QString ts = m_dhPro->getTSText();
        u->setTSButton(ts);
    }
    return u;
}

VLOUtensil* VLOCanvasView::createWhiteScreen()
{
    if (VLOWhiteScreen::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    VLOWhiteScreen* u = new VLOWhiteScreen();
    if (u) {
        u->setPoint1(QPoint(m_iPressX, m_iPressY));
        u->setPoint2(QPoint(m_iCurX, m_iCurY));
    }
    return u;
}

VLOUtensil* VLOCanvasView::createLightObject()
{
    if (VLOLightObject::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    VLOLightObject* u = new VLOLightObject();
    if (u) {
        u->setPoint1(QPoint(m_iPressX, m_iPressY));
        u->setPoint2(QPoint(m_iCurX, m_iCurY));
    }
    return u;
}

VLOUtensil* VLOCanvasView::createLightBeam()
{
    if (VLOLightBeam::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    VLOLightBeam* u = new VLOLightBeam();
    if (u) {
        u->setPoint1(QPoint(m_iPressX, m_iPressY));
        u->setPoint2(QPoint(m_iCurX, m_iCurY));
    }
    return u;
}

VLOUtensil* VLOCanvasView::createRay()
{
    if (VLORay::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    VLORay* u = new VLORay();
    if (u) {
        QPoint p1 = QPoint(m_iPressX, m_iPressY);
        QPoint p2 = QPoint(m_iCurX, m_iCurY);
        u->setPoint1(p1);
        u->setPoint2(p2);
    }
    return u;
}

VLOUtensil* VLOCanvasView::createDotLampHouse()
{
    if (VLODotLampHouse::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    VLODotLampHouse* u = new VLODotLampHouse();
    if (u)
        u->setPoint1(QPoint(m_iPressX, m_iPressY));
    return u;
}

VLOUtensil* VLOCanvasView::createPlaneMirror()
{
    if (VLOPlaneMirror::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    VLOPlaneMirror* u = new VLOPlaneMirror();
    if (u) {
        u->setPoint1(QPoint(m_iPressX, m_iPressY));
        u->setPoint2(QPoint(m_iCurX, m_iCurY));
    }
    return u;
}

VLOUtensil* VLOCanvasView::createConcaveMirror()
{
    if (VLOConcaveMirror::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    VLOConcaveMirror* u = new VLOConcaveMirror();
    if (u) {
        u->setPoint1(QPoint(m_iPressX, m_iPressY));
        int dx = m_iCurX - m_iPressX;
        int dy = m_iCurY - m_iPressY;
        u->setRadius(sqrt((double)(dx * dx + dy * dy)));
        u->setAngle1(-60);
        u->setAngle2(60);
    }
    return u;
}

VLOUtensil* VLOCanvasView::createConvexMirror()
{
    if (VLOConvexMirror::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    VLOConvexMirror* u = new VLOConvexMirror();
    if (u) {
        u->setPoint1(QPoint(m_iPressX, m_iPressY));
        int dx = m_iCurX - m_iPressX;
        int dy = m_iCurY - m_iPressY;
        u->setRadius(sqrt((double)(dx * dx + dy * dy)));
        u->setAngle1(-60);
        u->setAngle2(60);
    }
    return u;
}

VLOUtensil* VLOCanvasView::createIdealConcave()
{
    if (VLOIdealConcave::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    VLOIdealConcave* u = new VLOIdealConcave();
    if (u) {
        u->setPoint1(QPoint(m_iPressX, m_iPressY));
        u->setPoint2(QPoint(m_iCurX, m_iCurY));
        u->setFoci(50);
    }
    return u;
}

VLOUtensil* VLOCanvasView::createIdealConvex()
{
    if (VLOIdealConvex::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    VLOIdealConvex* u = new VLOIdealConvex();
    if (u) {
        u->setPoint1(QPoint(m_iPressX, m_iPressY));
        u->setPoint2(QPoint(m_iCurX, m_iCurY));
        u->setFoci(50);
    }
    return u;
}

VLOUtensil* VLOCanvasView::createRealConcave()
{
    if (VLORealConcave::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    VLORealConcave* u = new VLORealConcave();
    if (u) {
        u->setPoint1(QPoint(m_iPressX, m_iPressY));
        int dx = m_iCurX - m_iPressX;
        int dy = m_iCurY - m_iPressY;
        u->setRadius(sqrt((double)(dx * dx + dy * dy)));
        u->setAngle1(-60);
        u->setAngle2(60);
        u->setRefRatio(1.3);
        u->m_iThick = 10;
    }
    return u;
}

VLOUtensil* VLOCanvasView::createRealConvex()
{
    if (VLORealConvex::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    VLORealConvex* u = new VLORealConvex();
    if (u) {
        u->setPoint1(QPoint(m_iPressX, m_iPressY));
        int dx = m_iCurX - m_iPressX;
        int dy = m_iCurY - m_iPressY;
        u->setRadius(sqrt((double)(dx * dx + dy * dy)));
        u->setAngle1(-60);
        u->setAngle2(60);
        u->setRefRatio(1.3);
    }
    return u;
}

VLOUtensil* VLOCanvasView::createTriMedium()
{
    if (VLOTriMedium::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLOTriMedium(QPoint(m_iPressX, m_iPressY), QPoint(m_iCurX, m_iCurY),
                            QPoint(m_iPressX * 2 - m_iCurX, m_iCurY));
}

VLOUtensil* VLOCanvasView::createSquMedium()
{
    if (VLOSquMedium::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLOSquMedium(QPoint(m_iPressX, m_iPressY), QPoint(m_iCurX, m_iCurY));
}

/* Copies the selection to m_clipList / m_clipImages (type name first). */
void VLOCanvasView::copy()
{
    qDebug("[%s:%d]%s", "vlocanvasview.cpp", 2508, "copy");
    VLOUtensil* u = g_pSelectedOne;
    if (u == 0)
        return;
    m_clipList.clear();
    m_clipImages.clear();
    m_clipList.append(QString(UTENSIL_TYPE_NAME[u->getType()]));
    u->saveDataToStringList(m_clipList);
    u->saveDataToImageList(m_clipImages);
    emit copied();
}

/* A note: asks for its text unless it is being read back. */
VLOUtensil* VLOCanvasView::createNote()
{
    if (VLONote::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    VLONote* n = 0;
    if (!m_bLoading) {
        VLNoteEdit dlg(QStringList(), QColor(0xffffff), this, "");
        if (dlg.exec() != 1)
            return 0;
        n = new VLONote(m_iCurX, m_iCurY);
        n->setTextList(dlg.getTextList());
        n->setLineColor(dlg.getColor());
        n->redraw();
    } else {
        n = new VLONote(m_iCurX, m_iCurY);
    }
    return n;
}

/* The selection's display name: the type part of its name in Chinese,
 * then its number. */
QString VLOCanvasView::getUtensilName()
{
    QString s = g_pSelectedOne->getName().stripWhiteSpace();
    QString num = QString::number(g_pSelectedOne->getOnlyId(), 10);
    s.replace(s.find(num, 0, true), num.length(), "");
    for (int i = 0; i < UT_COUNT; i++) {
        if (s == UTENSIL_TYPE_NAME[i]) {
            s = UTENSIL_TYPE_CNAME[i];
            break;
        }
    }
    s = s + num;
    return s;
}

/* Updates the white screen windows: each shows the candle picture for
 * how far the screen is from the real image of a lamp (sharpest within 5
 * px), shifted by the image's height, or nothing. With no images at all
 * every window is cleared. */
void VLOCanvasView::detectWhiteScreenImaging()
{
    if (g_KernelImagingList.count() == 0) {
        int n = g_utensilList.count();
        for (int i = 0; i < n; i++) {
            VLOUtensil* u = g_utensilList.at(i);
            if (u->getType() != UT_WHITE_SCREEN)
                continue;
            int id = ((VLOWhiteScreen*)u)->getId();
            int j = 0;
            for (int m = 0; m < 10; m++) {
                if (id == gnRelateNum[m]) {
                    j = m;
                    break;
                }
            }
            QString path("");
            m_wsWidget[j]->setImagePath(path);
            m_wsWidget[j]->setDotHeightRate(0);
            m_wsWidget[j]->setImagePosY(0);
            m_wsWidget[j]->repaint(0, 0, m_wsWidget[j]->width(), m_wsWidget[j]->height(), true);
            if (m_wsWidget[j]->isVisible())
                m_wsWidget[j]->show();
        }
    }
    for (int k = 0; k < g_KernelImagingList.count(); k++) {
        VLOKernelImagimg* img = g_KernelImagingList.at(k);
        VLOUtensil* lamp = img->owner;
        if (lamp == 0 || lamp->getType() != UT_DOT_LAMP_HOUSE || !img->bReal)
            continue;
        if (VLOWhiteScreen::s_iNum == 0)
            return;
        if (!m_bAutoRun)
            return;
        double d = img->pt.y - (double)g_iCentreY;
        double rate = d / (double)(lamp->m_point1.y() - g_iCentreY) * gDotlampHouseHeightRate;
        int s = vloSign(d);
        double mid;
        if (s < 0)
            mid = img->pt.y + ((double)g_iCentreY - img->pt.y) * 0.5;
        else if (s > 0)
            mid = (double)g_iCentreY + d * 0.5;
        else
            mid = 0;
        int n = g_utensilList.count();
        for (int i = 0; i < n; i++) {
            VLOUtensil* u = g_utensilList.at(i);
            if (u->getType() != UT_WHITE_SCREEN)
                continue;
            int id = ((VLOWhiteScreen*)u)->getId();
            int j = 0;
            for (int m = 0; m < 10; m++) {
                if (id == gnRelateNum[m]) {
                    j = m;
                    break;
                }
            }
            int y1 = u->m_point1.y();
            int y2 = u->m_point2.y();
            int t = vloSign((double)y1 - (double)y2);
            double mid2;
            if (t < 0)
                mid2 = y1 + (y2 - y1) / 2;
            else if (t > 0)
                mid2 = y2 + (y1 - y2) / 2;
            else
                mid2 = 0;
            int pos = 0;
            if (s && t)
                pos = (int)(mid - mid2);
            QPoint pw = u->m_point1;
            int dx = (int)((double)(pw.x() - g_iCentreX) - (img->pt.x - g_iCentreX));
            if (dx < 0)
                dx = -dx;
            if (dx >= 0 && dx < 5) {
                QString path = PICS_PATH + s_strPics[1];
                m_wsWidget[j]->setImagePath(path);
                m_wsWidget[j]->setDotHeightRate(rate);
                m_wsWidget[j]->setImagePosY(pos);
            } else if (dx >= 5 && dx < 10) {
                QString path = PICS_PATH + s_strPics[0];
                m_wsWidget[j]->setImagePath(path);
                m_wsWidget[j]->setDotHeightRate(rate);
                m_wsWidget[j]->setImagePosY(pos);
            } else if (dx >= 10 && dx < 15) {
                QString path = PICS_PATH + s_strPics[2];
                m_wsWidget[j]->setImagePath(path);
                m_wsWidget[j]->setDotHeightRate(rate);
                m_wsWidget[j]->setImagePosY(pos);
            } else if (dx >= 15 && dx < 20) {
                QString path = PICS_PATH + s_strPics[3];
                m_wsWidget[j]->setImagePath(path);
                m_wsWidget[j]->setDotHeightRate(rate);
                m_wsWidget[j]->setImagePosY(pos);
            } else if (dx >= 20 && dx < 25) {
                QString path = PICS_PATH + s_strPics[4];
                m_wsWidget[j]->setImagePath(path);
                m_wsWidget[j]->setDotHeightRate(rate);
                m_wsWidget[j]->setImagePosY(pos);
            } else if (dx >= 25 && dx < 30) {
                QString path = PICS_PATH + s_strPics[5];
                m_wsWidget[j]->setImagePath(path);
                m_wsWidget[j]->setDotHeightRate(rate);
                m_wsWidget[j]->setImagePosY(pos);
            } else if (dx >= 30 && dx < 35) {
                QString path = PICS_PATH + s_strPics[6];
                m_wsWidget[j]->setImagePath(path);
                m_wsWidget[j]->setDotHeightRate(rate);
                m_wsWidget[j]->setImagePosY(pos);
            } else {
                QString path("");
                m_wsWidget[j]->setImagePath(path);
                m_wsWidget[j]->setDotHeightRate(0);
                m_wsWidget[j]->setImagePosY(0);
            }
            m_wsWidget[j]->repaint(0, 0, m_wsWidget[j]->width(), m_wsWidget[j]->height(), true);
            if (m_wsWidget[j]->isVisible())
                m_wsWidget[j]->show();
        }
    }
}

/* Renders the bench: the background, the utensils from the bottom up
 * (lamps with their arrow, the selection with its control points), the
 * rays, and the images while running. */
void VLOCanvasView::redraw()
{
    m_buffer = m_coordItem->pixmap();
    QPainter p(&m_buffer);
    for (VLOUtensil* u = g_utensilList.last(); u; u = g_utensilList.prev()) {
        QImage* img = u->getImage();
        if (img == 0)
            continue;
        if (u->m_type == UT_DOT_LAMP_HOUSE)
            drawRelatingX(p, (VLODotLampHouse*)u, VLOPoint(u->m_point1.x(), u->m_point1.y()), 1);
        p.drawImage(u->m_rect.left(), u->m_rect.top(), *img);
        if (u == g_pSelectedOne) {
            if (m_bAutoRun && u->m_type == UT_BUTTON)
                continue;
            p.setPen(blue);
            p.setBrush(white);
            u->drawControlPoints(p);
        }
    }
    if (m_bAutoRun)
        VLOKernel::redraw(p, KDT_ANIM_START);
    else if (m_bPlaying)
        VLOKernel::redraw(p, KDT_ANIM_STEP);
    else if (m_bPaused)
        VLOKernel::redraw(p, KDT_ANIM_3);
    else
        VLOKernel::redraw(p, KDT_STATIC);
    if (m_bAutoRun || m_bPlaying || m_bPaused)
        drawImaging(p);
    p.end();
    repaint(0, 0, width(), height(), false);
    VLOUtensil* u = g_pSelectedOne;
    if (u && u->m_type == UT_DOT_LAMP_HOUSE
        && ((VLODotLampHouse*)u)->getRelatingRealObject()
        && judgeShowHideDotWidget())
        showDotLampHouseRealPic();
    detectWhiteScreenImaging();
}

void VLOCanvasView::setAutoRun(long b)
{
    m_bAutoRun = b;
    if (!b && m_animTimer && m_animTimer->isActive())
        m_animTimer->stop();
    redraw();
}

/* One animation step; the speed setting (1..10) gives the delay. */
void VLOCanvasView::procTiming()
{
    if (!m_bPlaying)
        return;
    redraw();
    m_timer->start((11 - g_iExpSpeed) * 200, true);
}

/* Removes the selection (after the confirmation). A white screen takes
 * its window with it; a lamp with a real image resets the candle window. */
void VLOCanvasView::toDeleteObject()
{
    VLOUtensil* sel = g_pSelectedOne;
    int type = sel->getType();
    int j = 0;
    if (type == UT_WHITE_SCREEN) {
        int id = ((VLOWhiteScreen*)sel)->getId();
        for (int k = 0; k < 10; k++) {
            if (id == gnRelateNum[k]) {
                j = k;
                break;
            }
        }
    } else if (type == UT_DOT_LAMP_HOUSE) {
        if (((VLODotLampHouse*)sel)->getRelatingRealObject()) {
            gnCheckNum = 0;
            if (m_dotWidget) {
                delete m_dotWidget;
                m_dotWidget = 0;
            }
            gDotlampHouseHeightRate = 1.0;
            gDotPos.setX(0);
            gDotPos.setY(0);
        }
    }
    int n = g_utensilList.count();
    for (int i = 0; i < n; i++) {
        VLOUtensil* u = g_utensilList.at(i);
        if (u != g_pSelectedOne)
            u->someUtensilWillBeRemoved(g_pSelectedOne);
    }
    m_bModified = 1;
    g_utensilList.remove(g_pSelectedOne);
    g_pSelectedOne = 0;
    if (type == UT_WHITE_SCREEN) {
        if (m_wsWidget[j]) {
            delete m_wsWidget[j];
            m_wsWidget[j] = 0;
        }
        gnRelateNum[j] = 0;
    }
    redraw();
    emit mousePressed();
}

void VLOCanvasView::deleteObject(long ask)
{
    qDebug("[%s:%d]%s", "vlocanvasview.cpp", 2590, "deleteObject");
    if (g_pSelectedOne == 0)
        return;
    if (!ask) {
        toDeleteObject();
        return;
    }
    if (NK2MessageBox::query("", tr(s_strAskDelete.latin1()), tr("\xca\xc7" /* GBK "是" */), tr("\xb7\xf1" /* GBK "否" */), this, 0))
        QTimer::singleShot(50, this, SLOT(toDeleteObject()));
}

void VLOCanvasView::cut()
{
    qDebug("[%s:%d]%s", "vlocanvasview.cpp", 2529, "cut");
    copy();
    deleteObject(0);
}

/* Creates a copy of the clipboard utensil centred at the pen, then moves
 * the paste point 5 px down and right (wrapping at the edges). */
void VLOCanvasView::paste()
{
    qDebug("[%s:%d]%s", "vlocanvasview.cpp", 2537, "paste");
    if (m_clipList.count() == 0)
        return;
    int n = 1;
    int ni = 0;
    g_tCreateType = utensilNameToType(m_clipList[0]);
    m_bLoading = 1;
    long ok = createObject();
    m_bLoading = 0;
    if (!ok)
        return;
    VLOUtensil* u = g_pSelectedOne;
    u->readDataFromStringList(m_clipList, n);
    u->readDataFromImageList(m_clipImages, ni);
    QColor c(u->m_lineColor);
    if (!c.isValid()) {
        u->setLineColor(QColor(g_iUtensilColor));
        u->setLineWidth(g_iLineWidth);
    }
    u->attrChanged();
    QRect r = u->getRect();
    u->moveBy(m_iCurX - (r.right() + r.left()) / 2, m_iCurY - (r.bottom() + r.top()) / 2);
    m_iCurX += 5;
    m_iCurY += 5;
    if (m_iCurX >= width())
        m_iCurX = 0;
    if (m_iCurY >= height())
        m_iCurY = 0;
    g_pSelectedOne->addKernelObjects();
    redraw();
    emit mousePressed();
}

/* 属性: the note editor for a note, the animation dialog for an
 * animation button, else the property dialog. */
void VLOCanvasView::procObjectAttribute()
{
    qDebug("[%s:%d]%s", "vlocanvasview.cpp", 2459, "procObjectAttribute");
    VLOUtensil* u = g_pSelectedOne;
    if (u == 0)
        return;
    if (u->getType() == UT_NOTE) {
        VLONote* note = (VLONote*)u;
        VLNoteEdit dlg(note->getTextList(), QColor(u->m_lineColor), this, "");
        if (dlg.exec() == 1) {
            note->setTextList(dlg.getTextList());
            note->setLineColor(dlg.getColor());
            note->redraw();
            redraw();
        }
    } else if (u->getType() == UT_BUTTON) {
        if (m_dhPro) {
            delete m_dhPro;
            m_dhPro = 0;
        }
        m_dhPro = new VLODongHuaPro(g_pSelectedOne, this, "vlodonghuapro");
        m_dhPro->move(g_pSelectedOne->m_point2.x() - 125, g_pSelectedOne->m_point2.y());
        connect(m_dhPro, SIGNAL(closeDHWidget()), this, SLOT(closeWidget()));
        connect(m_dhPro, SIGNAL(adjustPro()), this, SLOT(adjustPro()));
        m_dhPro->show();
    } else {
        vloPropDialog dlg(u, this, 0);
        connect(&dlg, SIGNAL(showRealPic()), this, SLOT(showDotLampHouseRealPic()));
        connect(&dlg, SIGNAL(hideRealPic()), this, SLOT(hideDotLampHouseRealPic()));
        if (dlg.exec() == 1) {
            m_bModified = 1;
            g_pSelectedOne->attrChanged();
            g_pSelectedOne->modifyKernelObjects();
            redraw();
        }
    }
}

/* Pen up after a drag: moves the selection (or the part), or after a
 * long press on empty space moves the axes' origin to the pen. */
void VLOCanvasView::haveAdjustedObject()
{
    if (!m_bLongPressed) {
        if (g_pSelectedOne && (!m_bAutoRun || g_pSelectedOne->m_type != UT_BUTTON)) {
            int dx = m_iCurX - m_iPressX;
            int dy = m_iCurY - m_iPressY;
            if (g_pSelectedOne->hasSelectedPart())
                g_pSelectedOne->endMoveSelectedPart(dx, dy);
            else
                g_pSelectedOne->moveBy(dx, dy);
            g_pSelectedOne->modifyKernelObjects();
            redraw();
        }
    } else {
        g_iCentreX = m_iCurX;
        g_iCentreY = m_iCurY;
        m_bLongPressed = 0;
        m_coordItem->setOrigin(g_iCentreX, g_iCentreY);
        m_coordItem->update();
        redraw();
    }
}

/* Pen up with a create key: makes the utensil (a white screen gets its
 * window) and keeps the new picture as the drag backup. */
#ifdef NOAH_HOST_PORT
/* A tap in place of a drag gives the utensil a usual size. (The vendor's
 * has size 0: not to be seen, and the 真实凸透镜 crashes.) */
void VLOCanvasView::sizeForTap()
{
    int dx = 0, dy = 0;
    if (abs(m_iCurX - m_iPressX) > 3 || abs(m_iCurY - m_iPressY) > 3)
        return;
    switch (g_tCreateType) {
    case UT_SQU_MEDIUM:
    case UT_TRI_MEDIUM:
    case UT_PROTRACTOR:
        dx = 30;
        dy = 50;
        break;
    case UT_REAL_CONVEX:
    case UT_REAL_CONCAVE:
    case UT_CONVEX_MIRROR:
    case UT_CONCAVE_MIRROR:     /* the radius */
    case UT_RAY:
    case UT_LIGHT_BEAM:
    case UT_LINE_SEGMENT:
        dx = 50;
        break;
    case UT_IDEAL_CONVEX:
    case UT_IDEAL_CONCAVE:
    case UT_PLANE_MIRROR:
    case UT_LIGHT_OBJECT:
    case UT_WHITE_SCREEN:
        dy = 50;
        break;
    default:                    /* these need no drag */
        return;
    }
    m_iCurX = m_iPressX + (m_iPressX + dx < width() ? dx : -dx);
    m_iCurY = m_iPressY + (m_iPressY + dy < height() ? dy : -dy);
}
#endif

void VLOCanvasView::toCreateObject()
{
    if (g_tCreateType == UT_NULL)
        return;
    if (g_pSelectedOne)
        g_pSelectedOne->selectPart(-100, -100);
    g_pSelectedOne = 0;
#ifdef NOAH_HOST_PORT
    sizeForTap();
#endif
    if (createObject()) {
        g_pSelectedOne->addKernelObjects();
        m_bModified = 1;
    }
    if (g_pSelectedOne && g_pSelectedOne->getType() == UT_WHITE_SCREEN)
        createWhiteWidget();
    redraw();
    {
        QImage img;
        img = m_buffer;
        m_backup = img;
    }
    emit mousePressed();
}

void VLOCanvasView::mouseReleaseEvent(QMouseEvent* e)
{
    QWidget::mouseReleaseEvent(e);
    if (!e)
        return;
    m_iCurX = e->x();
    m_iCurY = e->y();
    if (g_tCreateType != UT_NULL) {
        if (g_tCreateType != UT_BUTTON) {
            toCreateObject();
        } else {
            /* an animation button: set it up in the DongHua dialog first */
            g_tCreateType = UT_NULL;
            if (m_dhPro == 0) {
                m_dhPro = new VLODongHuaPro(0, this, "vlodonghuapro");
                connect(m_dhPro, SIGNAL(createButton()), this, SLOT(createDHButton()));
                connect(m_dhPro, SIGNAL(closeDHWidget()), this, SLOT(closeWidget()));
            }
            m_dhPro->move(m_iCurX - 125, m_iCurY);
            m_dhPro->setPoint(QPoint(m_iCurX, m_iCurY));
            m_dhPro->show();
        }
    } else if (m_bPressed) {
        haveAdjustedObject();
    }
    m_bPressed = 0;
    m_longPressTimer->stop();
}

void VLOCanvasView::createDHButton()
{
    if (VLOAnimationButton::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return;
    }
    g_tCreateType = UT_BUTTON;
    toCreateObject();
    if (m_dhPro) {
        delete m_dhPro;
        m_dhPro = 0;
    }
}

/* Pen down with no create key. Near the origin it starts moving the
 * axes; on the selection it picks a part; else it selects what is under
 * the pen. With the DongHua dialog open the pick fills its 器件 fields
 * (moved utensil, part, guide line, rotated utensil, buttons to start);
 * an animation button in 动态运行 starts its animation. Unless a warning
 * is pending, the long press timer starts. */
void VLOCanvasView::toAdjustObject()
{
    if ((unsigned)(m_iCurX - g_iCentreX + 8) < 17
        && (unsigned)(m_iCurY - g_iCentreY + 8) < 17) {
        m_bLongPressed = 1;
    } else {
        m_bLongPressed = 0;
        VLOUtensil* old = g_pSelectedOne;
        long hadPart = 0;
        if (old) {
            hadPart = old->hasSelectedPart();
            if (old->selectPart(m_iCurX, m_iCurY)) {
                if (m_dhPro) {
                    if (m_dhPro->getTabIndex() == 1
                        && !m_dhPro->getMoveQiJian().isEmpty()
                        && m_dhPro->getMovePartQiJian().isEmpty()) {
                        if (old->getType() == UT_REAL_CONVEX || old->getType() == UT_REAL_CONCAVE || old->getType() == UT_CONVEX_MIRROR
                            || old->getType() == UT_CONCAVE_MIRROR || old->getType() == UT_LIGHT_OBJECT || old->getType() == UT_WHITE_SCREEN
                            || old->getType() == UT_NOTE || old->getType() == UT_BUTTON) {
                            QString s("0");
                            m_dhPro->setMovePartQiJian(s);
                        } else {
                            QString s = QString::number(old->m_iSelectPart, 10);
                            m_dhPro->setMovePartQiJian(s);
                        }
                    }
                }
                redraw();
                goto done;
            }
        }
        findObject(m_iCurX, m_iCurY);
        if (m_animTimer && m_animTimer->isActive())
            m_animTimer->stop();
        if (g_pSelectedOne) {
            if (m_dhPro) {
                switch (m_dhPro->getTabIndex()) {
                case 1:
                    if (m_dhPro->getMoveQiJian().isEmpty()) {
                        if (g_pSelectedOne->getType() == UT_LINE_SEGMENT) {
                            m_bWarned = 1;
                            QTimer::singleShot(60, this, SLOT(showWarningNL()));
                        } else {
                            QString s = getUtensilName();
                            m_dhPro->setMoveQiJian(s);
                        }
                    } else if (m_dhPro->getMovePartQiJian().isEmpty()) {
                        QString name = getUtensilName();
                        if (tr(name.latin1()) != m_dhPro->getMoveQiJian()) {
                            m_bWarned = 1;
                            QTimer::singleShot(60, this, SLOT(showWarningPart()));
                        } else if (!g_pSelectedOne->selectPart(m_iCurX, m_iCurY)) {
                            QString s("0");
                            m_dhPro->setMovePartQiJian(s);
                        } else {
                            if (g_pSelectedOne->getType() == UT_REAL_CONVEX || g_pSelectedOne->getType() == UT_REAL_CONCAVE || g_pSelectedOne->getType() == UT_CONVEX_MIRROR
                                || g_pSelectedOne->getType() == UT_CONCAVE_MIRROR || g_pSelectedOne->getType() == UT_LIGHT_OBJECT || g_pSelectedOne->getType() == UT_WHITE_SCREEN
                                || g_pSelectedOne->getType() == UT_NOTE || g_pSelectedOne->getType() == UT_BUTTON) {
                                QString s("0");
                                m_dhPro->setMovePartQiJian(s);
                            } else {
                                QString s = QString::number(g_pSelectedOne->m_iSelectPart, 10);
                                m_dhPro->setMovePartQiJian(s);
                            }
                        }
                    } else if (m_dhPro->getAlongQiJian().isEmpty()) {
                        if (g_pSelectedOne->getType() == UT_LINE_SEGMENT) {
                            QString s = getUtensilName();
                            m_dhPro->setAlongQiJian(s);
                        } else {
                            m_bWarned = 1;
                            QTimer::singleShot(60, this, SLOT(showWarningAlong()));
                        }
                    }
                    break;
                case 2:
                    if (m_dhPro->getRotateQiJian().isEmpty()) {
                        if (g_pSelectedOne->getType() == UT_REAL_CONVEX || g_pSelectedOne->getType() == UT_REAL_CONCAVE
                            || g_pSelectedOne->getType() == UT_CONVEX_MIRROR || g_pSelectedOne->getType() == UT_CONCAVE_MIRROR) {
                            QString s = getUtensilName();
                            m_dhPro->setRotateQiJian(s);
                        } else {
                            m_bWarned = 1;
                            QTimer::singleShot(60, this, SLOT(showWarningRotate()));
                        }
                    }
                    break;
                case 3:
                    if (g_pSelectedOne->getType() == UT_BUTTON) {
                        QString ts = m_dhPro->getTSText().stripWhiteSpace();
                        QString name = getUtensilName();
                        if (!ts.contains(tr(name.latin1()), true))
                            m_dhPro->setTSText(name);
                    }
                    break;
                }
            } else if (g_pSelectedOne->getType() == UT_BUTTON && m_bAutoRun) {
                m_b464 = false;
                g_utensilStruct.clear();
                g_utensilDHList.clear();
                QTimer::singleShot(10, this, SLOT(animationPlay()));
            }
        }
        if (hadPart || old != g_pSelectedOne)
            redraw();
        if (!m_bWarned)
            m_longPressTimer->start(800, true);
    }
done:
    {
        QImage img;
        img = m_buffer;
        m_backup = img;
    }
    emit mousePressed();
}

void VLOCanvasView::mousePressEvent(QMouseEvent* e)
{
    QWidget::mousePressEvent(e);
    if (!e)
        return;
    m_bWarned = 0;
    m_bPressed = 1;
    m_iCurX = e->x();
    m_iCurY = e->y();
    m_iPressX = m_iCurX;
    m_iPressY = m_iCurY;
    if (g_tCreateType == UT_NULL)
        toAdjustObject();
#ifdef NOAH_RIGHT_CLICK
    /* Builds with a mouse (host-native ones): a right click opens the
     * long-press menu at once, also on the origin and on a control point
     * (where the vendor's press starts a drag, not its timer). */
    if (e->button() == RightButton && g_tCreateType == UT_NULL && !m_bWarned) {
        m_bLongPressed = 0;
        procLongPress();
    }
#endif
}

/* The animation step (m_animTimer, every 100 ms). Each animation entry's
 * utensil is re-created from its own data (copied through the clipboard
 * lists, the old object dropped from g_utensilList), then moved one step
 * along its guide line or rotated one step towards endAngle.
 *
 * The vendor fetches g_utensilStruct.at(i) afresh for every field it
 * touches; ST/AL keep that shape. Speeds 0..10 step 1..11 (px or
 * degrees), anything else 0.
 *
 * Vendor quirks kept: a failed re-create returns without redraw(); the
 * old utensil is only unlinked, never deleted (it leaks); the first move
 * step does not move a part of a square medium (type 1); the rotation
 * keeps going until it has turned one step past the angle span
 * (rotated - span <= step), and does not call attrChanged(). The
 * clamped branch of each move begins with a fetch of the entry whose
 * result is unused (kept as a dead read).
 *
 * Residue: -24 B, block placement and registers only (same calls, same
 * branches). */
#define ST g_utensilStruct.at(i)
#define AL g_utensilStruct.at(i)->pAlong
void VLOCanvasView::startToPlayAnimation()
{
    int count = g_utensilStruct.count();
    for (int i = 0; i < count; i++) {
        if (ST->pUtensil) {
            VLOUtensil* old = ST->pUtensil;
            m_clipList.clear();
            m_clipImages.clear();
            m_clipList.append(QString(UTENSIL_TYPE_NAME[old->getType()]));
            old->saveDataToStringList(m_clipList);
            old->saveDataToImageList(m_clipImages);
        }
        m_bModified = 1;
        g_utensilList.remove(ST->pUtensil);
        if (m_clipList.count() == 0)
            continue;
        int n = 1;
        int ni = 0;
        g_tCreateType = utensilNameToType(m_clipList[0]);
        m_bLoading = 1;
        /* createObject() without g_pSelectedOne */
        int t = g_tCreateType;
        g_tCreateType = UT_NULL;
        if (m_createFunc[t] == 0)
            return;
        VLOUtensil* u = (this->*m_createFunc[t])();
        if (u == 0)
            return;
        if (!m_bLoading) {
            if (!QColor(u->m_lineColor).isValid()) {
                u->setLineColor(QColor(g_iUtensilColor));
                u->setLineWidth(g_iLineWidth);
            }
            u->attrChanged();
        }
        appendToUtensilList(u);
        m_bLoading = 0;
        u->readDataFromStringList(m_clipList, n);
        u->readDataFromImageList(m_clipImages, ni);
        if (!QColor(u->m_lineColor).isValid()) {
            u->setLineColor(QColor(g_iUtensilColor));
            u->setLineWidth(g_iLineWidth);
        }
        u->attrChanged();
        ST->pUtensil = u;

        if (!ST->bRotate) {
            int step;
            switch (ST->moveSpeed) {
            case 0: step = 1; break;
            case 1: step = 2; break;
            case 2: step = 3; break;
            case 3: step = 4; break;
            case 4: step = 5; break;
            case 5: step = 6; break;
            case 6: step = 7; break;
            case 7: step = 8; break;
            case 8: step = 9; break;
            case 9: step = 10; break;
            case 10: step = 11; break;
            default: step = 0; break;
            }
            QPoint pt;
            if (ST->part == 0)
                pt = u->m_point1;
            else
                pt = u->getSomePoint(ST->part);
            if (!m_b464) {
                /* first step: onto the guide line's start */
                QPoint d = AL->m_point1 - pt;
                if (ST->part == 0)
                    u->moveBy(d.x(), d.y());
                else if (u->getType() != UT_SQU_MEDIUM) {
                    u->setSelectPart(ST->part);
                    u->endMoveSelectedPart(d.x(), d.y());
                }
                m_b464 = 1;
            }
            if (pt == QPoint(AL->m_point2)) {
                /* arrived (pt is from before the first step) */
                m_b464 = 0;
                ST->moved = 0;
                ST->dx = 0;
                ST->dy = 0;
                if (ST->moveWay == 1) {         /* back and forth */
                    QPoint p1 = AL->m_point1;
                    QPoint p2 = AL->m_point2;
                    AL->setPoint1(p2);
                    AL->setPoint2(p1);
                } else if (ST->moveWay == 2 && m_animTimer && m_animTimer->isActive())
                    m_animTimer->stop();        /* once */
            } else {
                int len = (int)vloDistance(AL->getPoint1(), QPoint(AL->m_point2));
                if (AL->m_point2.x() >= AL->m_point1.x()
                    && AL->m_point2.y() <= AL->m_point1.y()) {
                    ST->moved += step;
                    if (ST->moved >= len) {
                        (void)ST->moved;        /* a dead fetch in the vendor */
                        int ddx = (int)(len * ((double)(AL->m_point2.x() - AL->m_point1.x()) / len)) - ST->dx;
                        int ddy = (int)(len * ((double)(AL->m_point1.y() - AL->m_point2.y()) / len)) - ST->dy;
                        ST->dx = (int)(len * ((double)(AL->m_point2.x() - AL->m_point1.x()) / len));
                        ST->dy = (int)(len * ((double)(AL->m_point1.y() - AL->m_point2.y()) / len));
                        if (ST->part == 0)
                            u->moveBy(ddx, -ddy);
                        else {
                            u->setSelectPart(ST->part);
                            u->endMoveSelectedPart(ddx, -ddy);
                        }
                    } else {
                        int ddx = (int)(ST->moved * ((double)(AL->m_point2.x() - AL->m_point1.x()) / len) - ST->dx);
                        int ddy = (int)(ST->moved * ((double)(AL->m_point1.y() - AL->m_point2.y()) / len) - ST->dy);
                        ST->dx = (int)(ST->moved * ((double)(AL->m_point2.x() - AL->m_point1.x()) / len));
                        ST->dy = (int)(ST->moved * ((double)(AL->m_point1.y() - AL->m_point2.y()) / len));
                        if (ST->part == 0)
                            u->moveBy(ddx, -ddy);
                        else {
                            u->setSelectPart(ST->part);
                            u->endMoveSelectedPart(ddx, -ddy);
                        }
                    }
                } else if (AL->m_point2.x() < AL->m_point1.x()
                           && AL->m_point2.y() <= AL->m_point1.y()) {
                    ST->moved += step;
                    if (ST->moved >= len) {
                        (void)ST->moved;        /* a dead fetch in the vendor */
                        int ddx = (int)(len * ((double)(AL->m_point1.x() - AL->m_point2.x()) / len)) - ST->dx;
                        int ddy = (int)(len * ((double)(AL->m_point1.y() - AL->m_point2.y()) / len)) - ST->dy;
                        ST->dx = (int)(len * ((double)(AL->m_point1.x() - AL->m_point2.x()) / len));
                        ST->dy = (int)(len * ((double)(AL->m_point1.y() - AL->m_point2.y()) / len));
                        if (ST->part == 0)
                            u->moveBy(-ddx, -ddy);
                        else {
                            u->setSelectPart(ST->part);
                            u->endMoveSelectedPart(-ddx, -ddy);
                        }
                    } else {
                        int ddx = (int)(ST->moved * ((double)(AL->m_point1.x() - AL->m_point2.x()) / len) - ST->dx);
                        int ddy = (int)(ST->moved * ((double)(AL->m_point1.y() - AL->m_point2.y()) / len) - ST->dy);
                        ST->dx = (int)(ST->moved * ((double)(AL->m_point1.x() - AL->m_point2.x()) / len));
                        ST->dy = (int)(ST->moved * ((double)(AL->m_point1.y() - AL->m_point2.y()) / len));
                        if (ST->part == 0)
                            u->moveBy(-ddx, -ddy);
                        else {
                            u->setSelectPart(ST->part);
                            u->endMoveSelectedPart(-ddx, -ddy);
                        }
                    }
                } else if (AL->m_point2.x() >= AL->m_point1.x()
                           && AL->m_point2.y() > AL->m_point1.y()) {
                    ST->moved += step;
                    if (ST->moved >= len) {
                        (void)ST->moved;        /* a dead fetch in the vendor */
                        int ddx = (int)(len * ((double)(AL->m_point2.x() - AL->m_point1.x()) / len)) - ST->dx;
                        int ddy = (int)(len * ((double)(AL->m_point2.y() - AL->m_point1.y()) / len)) - ST->dy;
                        ST->dx = (int)(len * ((double)(AL->m_point2.x() - AL->m_point1.x()) / len));
                        ST->dy = (int)(len * ((double)(AL->m_point2.y() - AL->m_point1.y()) / len));
                        if (ST->part == 0)
                            u->moveBy(ddx, ddy);
                        else {
                            u->setSelectPart(ST->part);
                            u->endMoveSelectedPart(ddx, ddy);
                        }
                    } else {
                        int ddx = (int)(ST->moved * ((double)(AL->m_point2.x() - AL->m_point1.x()) / len) - ST->dx);
                        int ddy = (int)(ST->moved * ((double)(AL->m_point2.y() - AL->m_point1.y()) / len) - ST->dy);
                        ST->dx = (int)(ST->moved * ((double)(AL->m_point2.x() - AL->m_point1.x()) / len));
                        ST->dy = (int)(ST->moved * ((double)(AL->m_point2.y() - AL->m_point1.y()) / len));
                        if (ST->part == 0)
                            u->moveBy(ddx, ddy);
                        else {
                            u->setSelectPart(ST->part);
                            u->endMoveSelectedPart(ddx, ddy);
                        }
                    }
                } else if (AL->m_point2.x() < AL->m_point1.x()
                           && AL->m_point2.y() > AL->m_point1.y()) {
                    ST->moved += step;
                    if (ST->moved >= len) {
                        (void)ST->moved;        /* a dead fetch in the vendor */
                        int ddx = (int)(len * ((double)(AL->m_point1.x() - AL->m_point2.x()) / len)) - ST->dx;
                        int ddy = (int)(len * ((double)(AL->m_point2.y() - AL->m_point1.y()) / len)) - ST->dy;
                        ST->dx = (int)(len * ((double)(AL->m_point1.x() - AL->m_point2.x()) / len));
                        ST->dy = (int)(len * ((double)(AL->m_point2.y() - AL->m_point1.y()) / len));
                        if (ST->part == 0)
                            u->moveBy(-ddx, ddy);
                        else {
                            u->setSelectPart(ST->part);
                            u->endMoveSelectedPart(-ddx, ddy);
                        }
                    } else {
                        int ddx = (int)(ST->moved * ((double)(AL->m_point1.x() - AL->m_point2.x()) / len) - ST->dx);
                        int ddy = (int)(ST->moved * ((double)(AL->m_point2.y() - AL->m_point1.y()) / len) - ST->dy);
                        ST->dx = (int)(ST->moved * ((double)(AL->m_point1.x() - AL->m_point2.x()) / len));
                        ST->dy = (int)(ST->moved * ((double)(AL->m_point2.y() - AL->m_point1.y()) / len));
                        if (ST->part == 0)
                            u->moveBy(-ddx, ddy);
                        else {
                            u->setSelectPart(ST->part);
                            u->endMoveSelectedPart(-ddx, ddy);
                        }
                    }
                }
                m_b464 = 1;
            }
            u->attrChanged();
        } else {
            double step;
            switch (ST->rotateSpeed) {
            case 0: step = 1; break;
            case 1: step = 2; break;
            case 2: step = 3; break;
            case 3: step = 4; break;
            case 4: step = 5; break;
            case 5: step = 6; break;
            case 6: step = 7; break;
            case 7: step = 8; break;
            case 8: step = 9; break;
            case 9: step = 10; break;
            case 10: step = 11; break;
            default: step = 0; break;
            }
            if (!m_b464) {
                /* first step: to startAngle, keeping the span */
                double span = u->m_dAngle2 - u->m_dAngle1;
                u->setAngle1(ST->startAngle);
                u->setAngle2(span + u->m_dAngle1);
            }
            double total;
            if (ST->endAngle > ST->startAngle)
                total = ST->endAngle - ST->startAngle;
            else
                total = ST->startAngle - ST->endAngle;
            if (ST->rotated - total <= step) {
                if (ST->endAngle > ST->startAngle) {
                    if (u->m_dAngle1 + step > ST->endAngle) {
                        double span = u->m_dAngle2 - u->m_dAngle1;
                        u->setAngle1(ST->endAngle);
                        u->setAngle2(span + u->m_dAngle1);
                    } else {
                        u->setAngle1(step + u->m_dAngle1);
                        u->setAngle2(step + u->m_dAngle2);
                    }
                } else {
                    if (u->m_dAngle1 - step < ST->endAngle) {
                        double span = u->m_dAngle2 - u->m_dAngle1;
                        u->setAngle1(ST->endAngle);
                        u->setAngle2(span + u->m_dAngle1);
                    } else {
                        u->setAngle1(u->m_dAngle1 - step);
                        u->setAngle2(u->m_dAngle2 - step);
                    }
                }
                ST->rotated += step;
                m_b464 = 1;
            } else {
                m_b464 = 0;
                ST->rotated = 0;
                if (ST->rotateWay == 1) {       /* back and forth */
                    double span = u->m_dAngle2 - u->m_dAngle1;
                    u->setAngle1(ST->endAngle);
                    u->setAngle2(span + u->m_dAngle1);
                    double a = ST->endAngle;
                    ST->endAngle = ST->startAngle;
                    ST->startAngle = a;
                }
            }
        }
        u->addKernelObjects();
    }
    redraw();
}
#undef AL
#undef ST

/* The DongHua dialog was confirmed for an existing animation button. */
void VLOCanvasView::adjustPro()
{
    VLOUtensil* u = m_dhPro->getUtensil();
    if (m_dhPro) {
        delete m_dhPro;
        m_dhPro = 0;
    }
    g_tCreateType = UT_NULL;
    m_bModified = 1;
    u->attrChanged();
    u->modifyKernelObjects();
    redraw();
}

/* Applies the experiment settings (origin, colours, line width). */
void VLOCanvasView::expSetupChanged()
{
    m_coordItem->setOrigin(g_iCentreX, g_iCentreY);
    m_coordItem->setBackgroundColor(QColor(g_iBgColor));
    m_coordItem->setForegroundColor(QColor(g_iUtensilColor));
    m_coordItem->setLineWidth(g_iLineWidth);
    m_coordItem->update();
    int n = g_utensilList.count();
    for (int i = 0; i < n; i++) {
        VLOUtensil* u = g_utensilList.at(i);
        u->setLineWidth(g_iLineWidth);
        u->attrChanged();
    }
    redraw();
}

void VLOCanvasView::procExperimentSetup()
{
    vloLabSetDialog dlg(this, 0);
    if (dlg.exec() == 1) {
        m_bModified = 1;
        expSetupChanged();
    }
}

/* The long press popup menu. */
void VLOCanvasView::procLongPress()
{
    m_bPressed = 0;
    m_longPressTimer->stop();
    initPopupMenu();
#ifdef NOAH_HOST_RESIZE
    /* follow the window (the vendor's is for its device place) */
    switch (m_popup->exec(QPoint(m_iCurX + 10, m_iCurY + 20) + noahWindowShift(this), 0)) {
#else
    switch (m_popup->exec(QPoint(m_iCurX + 10, m_iCurY + 20), 0)) {
#endif
    case 0: procExperimentSetup(); break;
    case 1: copy(); break;
    case 2: cut(); break;
    case 3: paste(); break;
    case 4: deleteObject(1); return;
    case 5: procObjectAttribute(); break;
    }
    redraw();
}

void VLOCanvasView::newProject()
{
    if (m_dotWidget) {
        delete m_dotWidget;
        m_dotWidget = 0;
    }
    for (int i = 0; i < 10; i++) {
        if (m_wsWidget[i]) {
            delete m_wsWidget[i];
            m_wsWidget[i] = 0;
        }
    }
    if (m_dhPro) {
        delete m_dhPro;
        m_dhPro = 0;
    }
    initGlobalVar();
    initVar();
    expSetupChanged();
    stop();
    redraw();
    m_bModified = 0;
    emit mousePressed();
}

#ifdef NOAH_HOST_RESIZE
/* Host resize: the bench picture follows the widget (the experiment keeps
 * its coordinates; more or less of the bench shows). */
void VLOCanvasView::resizeEvent(QResizeEvent*)
{
    if (!m_coordItem || m_coordItem->pixmap().size() == size())
        return;
    m_coordItem->update();
    redraw();
}
#endif

void VLOCanvasView::initUI()
{
#ifdef NOAH_HOST_RESIZE
    m_coordItem = 0;            /* resizeEvent */
#endif
    m_createFunc[UT_NULL] = 0;
    m_createFunc[UT_SQU_MEDIUM] = &VLOCanvasView::createSquMedium;
    m_createFunc[UT_TRI_MEDIUM] = &VLOCanvasView::createTriMedium;
    m_createFunc[UT_REAL_CONVEX] = &VLOCanvasView::createRealConvex;
    m_createFunc[UT_REAL_CONCAVE] = &VLOCanvasView::createRealConcave;
    m_createFunc[UT_IDEAL_CONVEX] = &VLOCanvasView::createIdealConvex;
    m_createFunc[UT_IDEAL_CONCAVE] = &VLOCanvasView::createIdealConcave;
    m_createFunc[UT_CONVEX_MIRROR] = &VLOCanvasView::createConvexMirror;
    m_createFunc[UT_CONCAVE_MIRROR] = &VLOCanvasView::createConcaveMirror;
    m_createFunc[UT_PLANE_MIRROR] = &VLOCanvasView::createPlaneMirror;
    m_createFunc[UT_DOT_LAMP_HOUSE] = &VLOCanvasView::createDotLampHouse;
    m_createFunc[UT_RAY] = &VLOCanvasView::createRay;
    m_createFunc[UT_LIGHT_BEAM] = &VLOCanvasView::createLightBeam;
    m_createFunc[UT_LIGHT_OBJECT] = &VLOCanvasView::createLightObject;
    m_createFunc[UT_WHITE_SCREEN] = &VLOCanvasView::createWhiteScreen;
    m_createFunc[UT_NOTE] = &VLOCanvasView::createNote;
    m_createFunc[UT_BUTTON] = &VLOCanvasView::createButton;
    m_createFunc[UT_LINE_SEGMENT] = &VLOCanvasView::createLineSegment;
    m_createFunc[UT_PROTRACTOR] = &VLOCanvasView::createProtractor;
    setBackgroundMode(NoBackground);
    setFixedSize(320, 214);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    g_utensilStruct.setAutoDelete(true);
    g_utensilDHList.setAutoDelete(false);
    initVar();
    initGlobalVar();
    m_clipList.clear();
    m_clipImages.clear();
    m_buffer.resize(320, 240);
    m_coordItem = new VLOCoordItem(this);
    expSetupChanged();
    m_longPressTimer = new QTimer(this);
    connect(m_longPressTimer, SIGNAL(timeout()), this, SLOT(procLongPress()));
    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(procTiming()));
    newProject();
    QTimer::singleShot(50, this, SLOT(newProject()));
}

/* Collects into g_utensilDHList the animation buttons that button u
 * triggers: its 触发按钮 text is a comma separated list of display names;
 * a named button that triggers others is followed recursively (the cast
 * assumes every named utensil is a button). */
#ifdef NOAH_HOST_PORT
/* Buttons that start each other would never end: each is followed once. */
static QList<VLOUtensil> s_followed;
#endif

void VLOCanvasView::findDHUtensil(VLOUtensil* u)
{
#ifdef NOAH_HOST_PORT
    if (u->getType() != UT_BUTTON || s_followed.findRef(u) != -1)
        return;
    s_followed.append(u);
#endif
    QString ts = ((VLOAnimationButton*)u)->getTSButton();
    int cnt = ts.contains(",", true);
    if (cnt == 0) {
        for (VLOUtensil* w = g_utensilList.first(); w; w = g_utensilList.next()) {
            QString name = w->getName().stripWhiteSpace();
            QString num = QString::number(w->getOnlyId(), 10);
            name.replace(name.find(num, 0, true), num.length(), "");
            for (int i = 0; i < UT_COUNT; i++) {
                if (name == UTENSIL_TYPE_NAME[i]) {
                    name = UTENSIL_TYPE_CNAME[i];
                    break;
                }
            }
            name = name + num;
            if (tr(name.latin1()) == ts) {
                if (((VLOAnimationButton*)w)->getTSButton().isEmpty())
                    g_utensilDHList.append(w);
                else
                    findDHUtensil(w);
                break;
            }
        }
    } else {
    for (int k = 0; k < cnt; k++) {
        int pos = ts.find(",", 0);
        QString part = ts.left(pos);
        ts = ts.right(ts.length() - part.length() - 1);
        for (VLOUtensil* w = g_utensilList.first(); w; w = g_utensilList.next()) {
            QString name = w->getName().stripWhiteSpace();
            QString num = QString::number(w->getOnlyId(), 10);
            name.replace(name.find(num, 0, true), num.length(), "");
            for (int i = 0; i < UT_COUNT; i++) {
                if (name == UTENSIL_TYPE_NAME[i]) {
                    name = UTENSIL_TYPE_CNAME[i];
                    break;
                }
            }
            name = name + num;
            if (tr(name.latin1()) == part) {
                if (((VLOAnimationButton*)w)->getTSButton().isEmpty())
                    g_utensilDHList.append(w);
                else
                    findDHUtensil(w);
                break;
            }
        }
    }
    for (VLOUtensil* w = g_utensilList.first(); w; w = g_utensilList.next()) {
        QString name = w->getName().stripWhiteSpace();
        QString num = QString::number(w->getOnlyId(), 10);
        name.replace(name.find(num, 0, true), num.length(), "");
        for (int i = 0; i < UT_COUNT; i++) {
            if (name == UTENSIL_TYPE_NAME[i]) {
                name = UTENSIL_TYPE_CNAME[i];
                break;
            }
        }
        name = name + num;
        if (tr(name.latin1()) == ts) {
            if (((VLOAnimationButton*)w)->getTSButton().isEmpty())
                g_utensilDHList.append(w);
            else
                findDHUtensil(w);
            break;
        }
    }
    }
}

/* An animation button was pressed in 动态运行: builds g_utensilStruct,
 * one entry per triggered button with a move (utensil, part, guide
 * line) or a rotation (utensil, angles), and starts the step timer. */
void VLOCanvasView::animationPlay()
{
#ifdef NOAH_HOST_PORT
    s_followed.clear();
#endif
    QString ts = ((VLOAnimationButton*)g_pSelectedOne)->getTSButton();
    if (ts.isEmpty())
        g_utensilDHList.append(g_pSelectedOne);
    else
        findDHUtensil(g_pSelectedOne);
    int n = g_utensilDHList.count();
    for (int i = 0; i < n; i++) {
        QString rot = ((VLOAnimationButton*)g_utensilDHList.at(i))->getRotateQiJian();
        if (rot.isEmpty()) {
            QString mv = ((VLOAnimationButton*)g_utensilDHList.at(i))->getMoveQiJian();
            if (mv.isEmpty())
                continue;
            utensil_struct* st = new utensil_struct;
            memset(st, 0, sizeof(utensil_struct));
            st->pUtensil = 0;
            st->part = 0;
            st->pAlong = 0;
            st->moveWay = 0;
            st->moveSpeed = 0;
            st->rotateWay = 0;
            st->startAngle = 0;
            st->endAngle = 0;
            st->rotateSpeed = 0;
            st->moved = 0;
            st->dx = 0;
            st->dy = 0;
            st->rotated = 0;
            st->bRotate = false;
            QString along = ((VLOAnimationButton*)g_utensilDHList.at(i))->getAlongQiJian();
            QString part = ((VLOAnimationButton*)g_utensilDHList.at(i))->getPartMoveQiJian();
            int way = ((VLOAnimationButton*)g_utensilDHList.at(i))->getMoveWaytoMove();
            int speed = ((VLOAnimationButton*)g_utensilDHList.at(i))->getSpeedtoMove();
            st->moveWay = way;
            st->moveSpeed = speed;
            st->part = part.toInt(0, 10);
            for (VLOUtensil* w = g_utensilList.first(); w; w = g_utensilList.next()) {
                QString name = w->getName().stripWhiteSpace();
                QString num = QString::number(w->getOnlyId(), 10);
                name.replace(name.find(num, 0, true), num.length(), "");
                for (int k = 0; k < UT_COUNT; k++) {
                    if (name == UTENSIL_TYPE_NAME[k]) {
                        name = UTENSIL_TYPE_CNAME[k];
                        break;
                    }
                }
                name = name + num;
                if (tr(name.latin1()) == mv) {
                    st->pUtensil = w;
                    if (st->pAlong)
                        break;
                }
                if (tr(name.latin1()) == along) {
                    st->pAlong = w;
                    if (st->pUtensil)
                        break;
                }
            }
            st->bRotate = false;
            if (st->pUtensil && st->pAlong)
                g_utensilStruct.append(st);
            else
                delete st;
        } else {
            utensil_struct* st = new utensil_struct;
            memset(st, 0, sizeof(utensil_struct));
            st->pUtensil = 0;
            st->part = 0;
            st->pAlong = 0;
            st->moveWay = 0;
            st->moveSpeed = 0;
            st->rotateWay = 0;
            st->startAngle = 0;
            st->endAngle = 0;
            st->rotateSpeed = 0;
            st->moved = 0;
            st->dx = 0;
            st->dy = 0;
            st->rotated = 0;
            st->bRotate = false;
            int way = ((VLOAnimationButton*)g_utensilDHList.at(i))->getRotateWaytoMove();
            int speed = ((VLOAnimationButton*)g_utensilDHList.at(i))->getSpeedtoRotate();
            double a1 = ((VLOAnimationButton*)g_utensilDHList.at(i))->getRotateStartAngle();
            double a2 = ((VLOAnimationButton*)g_utensilDHList.at(i))->getRotateEndAngle();
            st->rotateWay = way;
            st->rotateSpeed = speed;
            st->startAngle = a1;
            st->endAngle = a2;
            for (VLOUtensil* w = g_utensilList.first(); w; w = g_utensilList.next()) {
                QString name = w->getName().stripWhiteSpace();
                QString num = QString::number(w->getOnlyId(), 10);
                name.replace(name.find(num, 0, true), num.length(), "");
                for (int k = 0; k < UT_COUNT; k++) {
                    if (name == UTENSIL_TYPE_NAME[k]) {
                        name = UTENSIL_TYPE_CNAME[k];
                        break;
                    }
                }
                name = name + num;
                if (tr(name.latin1()) == rot) {
                    st->pUtensil = w;
                    break;
                }
            }
            st->bRotate = true;
            if (st->pUtensil)
                g_utensilStruct.append(st);
            else
                delete st;
        }
    }
    m_animTimer = new QTimer(this);
    connect(m_animTimer, SIGNAL(timeout()), this, SLOT(startToPlayAnimation()));
    m_animTimer->start(100, false);
}

/* The experiment file: a string list (header, settings, then each
 * utensil's type name and data, then "<<END>>") and an image list. */
void VLOCanvasView::saveToFile(const QString& file, const char* res)
{
    QStringList list;
    QValueList<QImage> imgs;
    imgs.clear();
    list.clear();
    list.append(QString("%1%2").arg(QString(FILE_FLAG)).arg(QString(FILE_VERSION)));
    list.append(QDateTime::currentDateTime().toString());
    list.append(g_strExpIntro);
    list.append(QString::number(g_iCentreX, 10));
    list.append(QString::number(g_iCentreY, 10));
    list.append(QString::number(g_iLineWidth, 10));
    list.append(QString::number(g_iExpSpeed, 10));
    list.append(QString::number(g_iUtensilColor, 10));
    list.append(QString::number(g_iBgColor, 10));
    list.append(QString::number(g_iNormalColor, 10));
    list.append(QString::number(g_bDrawNormal, 10));
    list.append(QString::number(g_bDrawReflection, 10));
    list.append(QString::number(g_bDrawOrigProlong, 10));
    list.append(QString::number(g_bDrawOrigRevProlong, 10));
    list.append(QString::number(g_bDrawReflectRevProlong, 10));
    list.append(QString::number(g_bDrawRefractRevProlong, 10));
    list.append(QString::number(m_bAutoRun, 10));
    if (m_dotWidget && m_dotWidget->isVisible()) {
        gbShowDotWidget = true;
        list.append(QString::number(1, 10));
    } else {
        gbShowDotWidget = false;
        list.append(QString::number(0, 10));
    }
    list.append(QString::number(g_utensilList.count(), 10));
    int count = g_utensilList.count();
    for (int i = 0; i < count; i++) {
        VLOUtensil* u = g_utensilList.at(i);
        list.append(QString(UTENSIL_TYPE_NAME[u->getType()]));
        u->saveDataToStringList(list);
        u->saveDataToImageList(imgs);
    }
    list.append(QString("<<END>>"));
    saveDataToFile(file, list);
    saveImageToFile(res, imgs);
    m_bModified = 0;
}

VLOCanvasView::VLOCanvasView(QWidget* parent, const char* name, WFlags f)
    : QWidget(parent, name, f), m_popup(0), m_timer(0)
{
    initUI();
}

void VLOCanvasView::openFromFile(const QString& file, const char* res)
{
    newProject();
    stop();
    QValueList<QImage> imgs;
    QStringList list;
    int n = 0;
    int ni = 0;
    readImageFromFile(res, imgs);
    readDataFromFile(file, list);
    QString head = list[n++];
    if (head.find(FILE_FLAG, 0) != 0) {
        NK2MessageBox::warning(this, "", tr("\xce\xc4\xbc\xfe\xb1\xea\xd6\xbe\xb2\xbb\xd5\xfd\xc8\xb7\xa3\xac\xb2\xbb\xc4\xdc\xbd\xf8\xd0\xd0\xb4\xa6\xc0\xed\xa3\xa1" /* GBK "文件标志不正确，不能进行处理！" */),
                           QString::null, QString::null, QString::null);
        return;
    }
    head.remove(0, strlen(FILE_FLAG));
    if (head.compare(QString(FILE_VERSION)) > 0) {
        NK2MessageBox::warning(this, "", tr("\xb4\xcb\xce\xc4\xbc\xfe\xb0\xe6\xb1\xbe\xcc\xab\xb8\xdf\xa3\xac\xb2\xbb\xc4\xdc\xbd\xf8\xd0\xd0\xb4\xa6\xc0\xed\xa3\xa1" /* GBK "此文件版本太高，不能进行处理！" */),
                           QString::null, QString::null, QString::null);
        return;
    }
    g_strFileVersion = head;
    n++;                                /* the save time */
    g_strExpIntro = list[n++];
    g_iCentreX = list[n++].toInt(0, 10);
    g_iCentreY = list[n++].toInt(0, 10);
    g_iLineWidth = list[n++].toInt(0, 10);
    g_iExpSpeed = list[n++].toInt(0, 10);
    g_iUtensilColor = list[n++].toInt(0, 10);
    g_iBgColor = list[n++].toInt(0, 10);
    g_iNormalColor = list[n++].toInt(0, 10);
    g_bDrawNormal = list[n++].toInt(0, 10);
    g_bDrawReflection = list[n++].toInt(0, 10);
    g_bDrawOrigProlong = list[n++].toInt(0, 10);
    g_bDrawOrigRevProlong = list[n++].toInt(0, 10);
    g_bDrawReflectRevProlong = list[n++].toInt(0, 10);
    g_bDrawRefractRevProlong = list[n++].toInt(0, 10);
    m_bAutoRun = list[n++].toInt(0, 10);
    gbShowDotWidget = list[n++].toInt(0, 10) != 0;
    int count = list[n++].toInt(0, 10);
    QString unused("");
    m_bLoading = 1;
    for (int i = 0; i < count; i++) {
        g_tCreateType = utensilNameToType(list[n++]);
        if (g_tCreateType == UT_NULL) {
            NK2MessageBox::warning(this, "", tr("\xce\xc4\xbc\xfe\xca\xfd\xbe\xdd\xb3\xf6\xb4\xed\xa3\xa1" /* GBK "文件数据出错！" */),
                           QString::null, QString::null, QString::null);
            m_bLoading = 0;
            newProject();
            return;
        }
        if (!createObject()) {
            NK2MessageBox::warning(this, "", tr("\xb4\xb4\xbd\xa8\xc6\xf7\xbc\xfe\xb3\xf6\xb4\xed\xa3\xa1" /* GBK "创建器件出错！" */),
                           QString::null, QString::null, QString::null);
            m_bLoading = 0;
            newProject();
            return;
        }
        g_pSelectedOne->readDataFromStringList(list, n);
        g_pSelectedOne->readDataFromImageList(imgs, ni);
        int t = g_pSelectedOne->getType();
        if (t == UT_WHITE_SCREEN)
            createWhiteWidget();
        else if (t == UT_DOT_LAMP_HOUSE
                 && ((VLODotLampHouse*)g_pSelectedOne)->getRelatingRealObject())
            gnCheckNum++;
    }
    if (gnCheckNum == 1 && gbShowDotWidget)
        showDotLampHouseRealPic();
    for (int i = 0; i < count; i++) {
        VLOUtensil* u = g_utensilList.at(i);
        u->attrChanged();
        u->addKernelObjects();
    }
    g_tCreateType = UT_NULL;
    g_pSelectedOne = 0;
    m_bLoading = 0;
    m_coordItem->setOrigin(g_iCentreX, g_iCentreY);
    m_coordItem->setBackgroundColor(QColor(g_iBgColor));
    m_coordItem->setForegroundColor(QColor(g_iUtensilColor));
    m_coordItem->setLineWidth(g_iLineWidth);
    m_coordItem->update();
    redraw();
    m_bModified = 0;
}

VLOCanvasView::~VLOCanvasView()
{
    if (m_coordItem) {
        delete m_coordItem;
        m_coordItem = 0;
    }
    if (m_longPressTimer) {
        delete m_longPressTimer;
        m_longPressTimer = 0;
    }
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
    if (m_popup) {
        delete m_popup;
        m_popup = 0;
    }
    if (m_dotWidget) {
        delete m_dotWidget;
        m_dotWidget = 0;
    }
    for (int i = 0; i < 10; i++) {
        if (m_wsWidget[i]) {
            delete m_wsWidget[i];
            m_wsWidget[i] = 0;
        }
    }
    gDotlampHouseHeightRate = 1.0;
    gnCheckNum = 0;
    gbShowDotWidget = false;
    gDotPos = QPoint(0, 0);
    if (m_dhPro) {
        delete m_dhPro;
        m_dhPro = 0;
    }
    if (m_animTimer) {
        delete m_animTimer;
        m_animTimer = 0;
    }
    g_utensilStruct.clear();
    g_utensilDHList.clear();
    freeGlobalVar();
}
