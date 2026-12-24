/* vlphualun.cpp -- vlpHuaLun, the settings of a VLPPulleyGroup. */

#include "vlphualun.h"
#include "vllineedit.h"
#include "nk2messagebox.h"
#include "mytoolbar.h"      /* YI_FONT_HEIGHT */
#include <qlabel.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qaccel.h>
#include "vlpzhongwu.h"
#include "vlpchoicehualun.h"
#include "vlptools.h"
#include <qtabwidget.h>
#include <qvbox.h>
#include <qframe.h>
#include <qcheckbox.h>
#include <string.h>

/* Where a load hangs in the pictures of the fixed pulley, the movable one and
 * the group's movable blocks with one and two wheels (names ours). */
static QPoint s_pntHookDing(9, 94);
static QPoint s_pntHookDong(17, 92);
static QPoint s_pntHookDong1(10, 35);
static QPoint s_pntHookDong2(10, 54);

/* The pages (name ours). */
static const char* PAGE_NAME[3] = { "\xbc\xf2\xb5\xa5\xb6\xa8\xbb\xac\xc2\xd6"  /* 简单定滑轮 */, "\xbc\xf2\xb5\xa5\xb6\xaf\xbb\xac\xc2\xd6"  /* 简单动滑轮 */, "\xd7\xe9\xd7\xb0\xbb\xac\xc2\xd6\xd7\xe9"  /* 组装滑轮组 */ };

#define DOT_RADIUS 5

/* How long the rope is (this and the next two: names ours). */
inline int vlpHuaLun::ropeDotsNum()
{
    int i;
    for (i = 0; i < VLPPulleyGroup::ROPE_DOTS; i++) {
        if (m_pDots[i] == GRD_NONE)
            break;
    }
    return i;
}

/* Whether the rope can go on to dot. */
inline long vlpHuaLun::isRopeDotFree(int dot)
{
    if (dot == GRD_DING_HOOK || dot == GRD_DONG_HOOK)
        return 0;
    if (m_iDingNum == 1 && (dot == GRD_DING2_LEFT || dot == GRD_DING2_RIGHT))
        return 0;
    if (m_iDongNum == 1 && (dot == GRD_DONG2_LEFT || dot == GRD_DONG2_RIGHT))
        return 0;
    int num = ropeDotsNum();
    for (int i = 0; i < num; i++) {
        if (m_pDots[i] == dot)
            return 0;
    }
    return 1;
}

/* A dot the rope can go on to, or 0 when it is finished. */
inline int vlpHuaLun::nextRopeDot()
{
    int num = ropeDotsNum();
    if (num == 0)
        return GRD_DING_HOOK;
    int last = m_pDots[num - 1];
    int i;
    if (last >= GRD_DING_HOOK && last <= GRD_DING2_RIGHT) {
        for (i = GRD_DONG_LEFT; i <= GRD_DONG2_RIGHT; i++) {
            if (isRopeDotFree(i))
                return i;
        }
    } else {
        for (i = GRD_DING_HOOK; i <= GRD_DING2_RIGHT; i++) {
            if (isRopeDotFree(i))
                return i;
        }
    }
    return GRD_NONE;
}

void VLPGroupPrivate::mousePressEvent(QMouseEvent* e)
{
    QWidget::mousePressEvent(e);
    if (!e)
        return;
    emit mousePressed(e->pos());
}

VLPGroupPrivate::~VLPGroupPrivate()
{
}

VLPGroupPrivate::VLPGroupPrivate(const QString& text, QWidget* parent)
    : QLabel(text, parent)
{
    m_pDialog = 0;
}

VLPGroupPrivate::VLPGroupPrivate(QWidget* parent)
    : QLabel(parent)
{
    m_pDialog = 0;
}

vlpHuaLun::~vlpHuaLun()
{
    if (m_pDots) {
        delete m_pDots;     /* made by new[] */
        m_pDots = 0;
    }
}

/* The rope: only every other piece is in sight, between the blocks. A finished
 * one gets its loose end. */
void vlpHuaLun::drawLines(QPainter& p)
{
    QPoint pnt = VLPPulleyGroup::getRopeDotsPoint(m_pntDing, m_pntDong, m_iDingNum, m_iDongNum, m_pDots[0]);
    int x = pnt.x();
    int y = pnt.y();
    int i;
    for (i = 0; i < VLPPulleyGroup::ROPE_DOTS - 1; i++) {
        if (m_pDots[i + 1] == GRD_NONE)
            break;
        QPoint next = VLPPulleyGroup::getRopeDotsPoint(m_pntDing, m_pntDong, m_iDingNum, m_iDongNum, m_pDots[i + 1]);
        if (i % 2 == 0)
            p.drawLine(x, y, next.x(), next.y());
        x = next.x();
        y = next.y();
    }
    if (nextRopeDot() != GRD_NONE)
        return;
    int last = m_pDots[i];
    int dy = 50;
    if (last >= GRD_DONG_HOOK && last <= GRD_DONG2_RIGHT)
        dy = -50;
    int dx;
    if (last == GRD_DING_LEFT || last == GRD_DING2_LEFT || last == GRD_DONG_LEFT || last == GRD_DONG2_LEFT)
        dx = -8;
    else
        dx = 8;
    p.drawLine(x, y, x + dx, y + dy);
}

/* A circle around every dot the rope can go on to. */
void vlpHuaLun::drawLineDots(QPainter& p)
{
    int num = ropeDotsNum();
    p.setPen(Qt::red);
    if (num == 0) {
        QPoint pnt = VLPPulleyGroup::getRopeDotsPoint(m_pntDing, m_pntDong, m_iDingNum, m_iDongNum, GRD_DING_HOOK);
        p.drawEllipse(pnt.x() - DOT_RADIUS, pnt.y() - DOT_RADIUS, DOT_RADIUS * 2, DOT_RADIUS * 2);
        pnt = VLPPulleyGroup::getRopeDotsPoint(m_pntDing, m_pntDong, m_iDingNum, m_iDongNum, GRD_DONG_HOOK);
        p.drawEllipse(pnt.x() - DOT_RADIUS, pnt.y() - DOT_RADIUS, DOT_RADIUS * 2, DOT_RADIUS * 2);
        return;
    }
    int last = m_pDots[num - 1];
    int i;
    if (last >= GRD_DING_HOOK && last <= GRD_DING2_RIGHT) {
        for (i = GRD_DONG_LEFT; i <= GRD_DONG2_RIGHT; i++) {
            if (isRopeDotFree(i)) {
                QPoint pnt = VLPPulleyGroup::getRopeDotsPoint(m_pntDing, m_pntDong, m_iDingNum, m_iDongNum,
                                                              (GROUP_ROPE_DOT_TYPE)i);
                p.drawEllipse(pnt.x() - DOT_RADIUS, pnt.y() - DOT_RADIUS, DOT_RADIUS * 2, DOT_RADIUS * 2);
            }
        }
    } else {
        for (i = GRD_DING_HOOK; i <= GRD_DING2_RIGHT; i++) {
            if (isRopeDotFree(i)) {
                QPoint pnt = VLPPulleyGroup::getRopeDotsPoint(m_pntDing, m_pntDong, m_iDingNum, m_iDongNum,
                                                              (GROUP_ROPE_DOT_TYPE)i);
                p.drawEllipse(pnt.x() - DOT_RADIUS, pnt.y() - DOT_RADIUS, DOT_RADIUS * 2, DOT_RADIUS * 2);
            }
        }
    }
}

void vlpHuaLun::drawZhongWuPicZu()
{
    QPixmap ding;
    QPixmap dong;
    QPixmap heavy;
    if (m_type != PGT_GROUP) {
        drawZhongWuPic();
        return;
    }
    QLabel* label = m_pPictureZu;
    if (m_iDingNum == 1)
        ding = m_pixDing1;
    else
        ding = m_pixDing2;
    if (m_iDongNum == 1)
        dong = m_pixDong1;
    else
        dong = m_pixDong2;
    if (m_heavy == PHT_WOOD_BOX)
        heavy = m_pixWoodBox;
    else if (m_heavy == PHT_IRON_BOX)
        heavy = m_pixIronBox;
    else if (m_heavy == PHT_WATER_BARREL)
        heavy = m_pixWaterBarrel;
    int dingX = (label->width() - ding.width()) / 2;
    int dingY = 4;
    int dongX = (label->width() - dong.width()) / 2;
    int dongY = dingY + ding.height() + 15;
    int x, y;
    if (m_iDongNum == 1) {
        x = dongX + s_pntHookDong1.x();
        y = dongY + s_pntHookDong1.y();
    } else {
        x = dongX + s_pntHookDong2.x();
        y = dongY + s_pntHookDong2.y();
    }
    QPixmap pix(label->size());
    pix.fill(m_colorBg);
    QPainter p(&pix);
    p.drawPixmap(dingX, dingY, ding);
    p.drawPixmap(dongX, dongY, dong);
    if (!heavy.isNull()) {
        int heavyX = x - heavy.width() / 2;
        int heavyY = y + 5;
        p.setPen(Qt::black);
        p.drawLine(x, y, x, heavyY);
        p.drawPixmap(heavyX, heavyY, heavy);
    }
    m_pntDing = QPoint(dingX, dingY);
    m_pntDong = QPoint(dongX, dongY);
    drawLines(p);
    drawLineDots(p);
    p.end();
    label->setBackgroundPixmap(pix);
}

void vlpHuaLun::drawZhongWuPic()
{
    QPixmap pulley;
    QPixmap heavy;
    QLabel* label;
    int x, y, hookX, hookY;
    if (m_type == PGT_IMMOBILE) {
        label = m_pPictureDing;
        pulley = m_pixDing;
        x = (label->width() - pulley.width()) / 2;
        y = 4;
        hookX = x + s_pntHookDing.x();
        hookY = y + s_pntHookDing.y();
    } else if (m_type == PGT_MOBILE) {
        label = m_pPictureDong;
        pulley = m_pixDong;
        x = (label->width() - pulley.width()) / 2;
        y = 4;
        hookX = x + s_pntHookDong.x();
        hookY = y + s_pntHookDong.y();
    } else {
        drawZhongWuPicZu();
        return;
    }
    if (m_heavy == PHT_WOOD_BOX)
        heavy = m_pixWoodBox;
    else if (m_heavy == PHT_IRON_BOX)
        heavy = m_pixIronBox;
    else if (m_heavy == PHT_WATER_BARREL)
        heavy = m_pixWaterBarrel;
    QPixmap pix(label->size());
    pix.fill(m_colorBg);
    QPainter p(&pix);
    p.drawPixmap(x, y, pulley);
    if (!heavy.isNull()) {
        int heavyX = hookX - heavy.width() / 2;
        int heavyY = hookY + 5;
        p.setPen(Qt::black);
        p.drawLine(hookX, hookY, hookX, heavyY);
        p.drawPixmap(heavyX, heavyY, heavy);
    }
    p.end();
    label->setBackgroundPixmap(pix);
}

void vlpHuaLun::clearZhongWu_Zu()
{
    m_heavy = PHT_NONE;
    drawZhongWuPic();
}

void vlpHuaLun::clearZhongWu_Dong()
{
    m_heavy = PHT_NONE;
    drawZhongWuPic();
}

void vlpHuaLun::clearZhongWu_Ding()
{
    m_heavy = PHT_NONE;
    drawZhongWuPic();
}

void vlpHuaLun::guaZhongWu()
{
    vlpZhongWu dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        m_heavy = dlg.getChoice();
        drawZhongWuPic();
    }
}

void vlpHuaLun::choiceZhongWu_Zu()
{
    guaZhongWu();
}

void vlpHuaLun::choiceZhongWu_Dong()
{
    guaZhongWu();
}

void vlpHuaLun::choiceZhongWu_Ding()
{
    guaZhongWu();
}

void vlpHuaLun::tabChanged()
{
    m_type = (PULLEY_GROUP_TYPE)(m_pTab->currentPageIndex() + 1);
    drawZhongWuPic();
}

void vlpHuaLun::resetRopeDots()
{
    memset(m_pDots, 0, sizeof(GROUP_ROPE_DOT_TYPE) * VLPPulleyGroup::ROPE_DOTS);
    drawZhongWuPicZu();
}

void vlpHuaLun::choiceDingHuaLun()
{
    vlpChoiceHuaLun dlg(HT_DING, this);
    if (dlg.exec() == QDialog::Accepted) {
        int old = m_iDingNum;
        m_iDingNum = dlg.getChoice();
        if (old != m_iDingNum)
            resetRopeDots();
    }
}

void vlpHuaLun::choiceDongHuaLun()
{
    vlpChoiceHuaLun dlg(HT_DONG, this);
    if (dlg.exec() == QDialog::Accepted) {
        int old = m_iDongNum;
        m_iDongNum = dlg.getChoice();
        if (old != m_iDongNum)
            resetRopeDots();
    }
}

/* A dot the rope can go on to is clicked: it goes there and around the wheel. */
void vlpHuaLun::picZuMousePressed(const QPoint& pnt)
{
    int num = ropeDotsNum();
    int dot = GRD_NONE;
    if (num == 0) {
        QPoint p = VLPPulleyGroup::getRopeDotsPoint(m_pntDing, m_pntDong, m_iDingNum, m_iDongNum, GRD_DING_HOOK);
        QRect r(p.x() - DOT_RADIUS, p.y() - DOT_RADIUS, DOT_RADIUS * 2, DOT_RADIUS * 2);
        if (r.contains(pnt)) {
            dot = GRD_DING_HOOK;
        } else {
            p = VLPPulleyGroup::getRopeDotsPoint(m_pntDing, m_pntDong, m_iDingNum, m_iDongNum, GRD_DONG_HOOK);
            r = QRect(p.x() - DOT_RADIUS, p.y() - DOT_RADIUS, DOT_RADIUS * 2, DOT_RADIUS * 2);
            if (r.contains(pnt))
                dot = GRD_DONG_HOOK;
        }
    } else {
        int last = m_pDots[num - 1];
        int i;
        if (last >= GRD_DING_HOOK && last <= GRD_DING2_RIGHT) {
            for (i = GRD_DONG_LEFT; i <= GRD_DONG2_RIGHT; i++) {
                if (isRopeDotFree(i)) {
                    QPoint p = VLPPulleyGroup::getRopeDotsPoint(m_pntDing, m_pntDong, m_iDingNum, m_iDongNum,
                                                                (GROUP_ROPE_DOT_TYPE)i);
                    QRect r(p.x() - DOT_RADIUS, p.y() - DOT_RADIUS, DOT_RADIUS * 2, DOT_RADIUS * 2);
                    if (r.contains(pnt)) {
                        dot = i;
                        break;
                    }
                }
            }
        } else {
            for (i = GRD_DING_HOOK; i <= GRD_DING2_RIGHT; i++) {
                if (isRopeDotFree(i)) {
                    QPoint p = VLPPulleyGroup::getRopeDotsPoint(m_pntDing, m_pntDong, m_iDingNum, m_iDongNum,
                                                                (GROUP_ROPE_DOT_TYPE)i);
                    QRect r(p.x() - DOT_RADIUS, p.y() - DOT_RADIUS, DOT_RADIUS * 2, DOT_RADIUS * 2);
                    if (r.contains(pnt)) {
                        dot = i;
                        break;
                    }
                }
            }
        }
    }
    if (dot != GRD_NONE) {
        m_pDots[num] = (GROUP_ROPE_DOT_TYPE)dot;
        if (dot == GRD_DING_LEFT)
            m_pDots[num + 1] = GRD_DING_RIGHT;
        else if (dot == GRD_DING_RIGHT)
            m_pDots[num + 1] = GRD_DING_LEFT;
        else if (dot == GRD_DING2_LEFT)
            m_pDots[num + 1] = GRD_DING2_RIGHT;
        else if (dot == GRD_DING2_RIGHT)
            m_pDots[num + 1] = GRD_DING2_LEFT;
        else if (dot == GRD_DONG_LEFT)
            m_pDots[num + 1] = GRD_DONG_RIGHT;
        else if (dot == GRD_DONG_RIGHT)
            m_pDots[num + 1] = GRD_DONG_LEFT;
        else if (dot == GRD_DONG2_LEFT)
            m_pDots[num + 1] = GRD_DONG2_RIGHT;
        else if (dot == GRD_DONG2_RIGHT)
            m_pDots[num + 1] = GRD_DONG2_LEFT;
    }
    drawZhongWuPicZu();
}

void vlpHuaLun::saveData()
{
    if (m_type == PGT_IMMOBILE) {
        m_dbEfficiency = m_pEfficiencyDing->text().toDouble();
        m_bShowPull = m_pShowPullDing->isChecked();
    } else if (m_type == PGT_MOBILE) {
        m_dbEfficiency = m_pEfficiencyDong->text().toDouble();
        m_bShowPull = m_pShowPullDong->isChecked();
    } else if (m_type == PGT_GROUP) {
        m_dbEfficiency = m_pEfficiencyZu->text().toDouble();
        m_bShowPull = m_pShowPullZu->isChecked();
        if (nextRopeDot() != GRD_NONE) {
            NK2MessageBox::warning(this, "", tr("\xc4\xfa\xbb\xb9\xce\xb4\xc8\xc6\xcd\xea\xcf\xdf\xa3\xa1"  /* 您还未绕完线！ */),
                                   QString::null, QString::null, QString::null, 0, -1);
            return;
        }
    } else {
        return;
    }
    if (m_dbEfficiency < 1 || m_dbEfficiency > 100) {
        NK2MessageBox::warning(this, "", tr("\xbb\xfa\xd0\xb5\xd0\xa7\xc2\xca\xb5\xc4\xb7\xb6\xce\xa7\xca\xc7\xa3\xba""1~100\xa3\xa1"  /* 机械效率的范围是：1~100！ */),
                               QString::null, QString::null, QString::null, 0, -1);
        if (m_type == PGT_IMMOBILE) {
            m_pEfficiencyDing->setFocus();
            m_pEfficiencyDing->selectAll();
        } else if (m_type == PGT_MOBILE) {
            m_pEfficiencyDong->setFocus();
            m_pEfficiencyDong->selectAll();
        } else {
            m_pEfficiencyZu->setFocus();
            m_pEfficiencyZu->selectAll();
        }
        return;
    }
    if (m_pGroup) {
        m_pGroup->setPulleyType(m_type);
        m_pGroup->setHeavyType(m_heavy);
        m_pGroup->setMachineEfficiency(m_dbEfficiency);
        m_pGroup->setShowLinePull(m_bShowPull);
        m_pGroup->setImmobilePulleyNum(m_iDingNum);
        m_pGroup->setMobilePulleyNum(m_iDongNum);
        m_pGroup->setRopeDots(m_pDots, VLPPulleyGroup::ROPE_DOTS, 0);
    }
    accept();
}

void vlpHuaLun::btnClickOk_Zu()
{
    saveData();
}

void vlpHuaLun::btnClickOk_Dong()
{
    saveData();
}

void vlpHuaLun::btnClickOk_Ding()
{
    saveData();
}

void vlpHuaLun::setData()
{
    QString str;
    str = QString::number(m_dbEfficiency);
    m_pEfficiencyDing->setText(str);
    m_pEfficiencyDong->setText(str);
    m_pEfficiencyZu->setText(str);
    m_pShowPullDing->setChecked(m_bShowPull);
    m_pShowPullDong->setChecked(m_bShowPull);
    m_pShowPullZu->setChecked(m_bShowPull);
}

void vlpHuaLun::createDialogC(QWidget* page)
{
    if (!page)
        return;
    m_pFrameZu = new QLabel(page);
    m_pFrameZu->setGeometry(0, 0, m_iPictureW, page->height());
    m_pFrameZu->setBackgroundColor(m_colorLine);
    m_pPictureZu = new VLPGroupPrivate(m_pFrameZu);
    m_pPictureZu->m_pDialog = this;
    connect(m_pPictureZu, SIGNAL(mousePressed(const QPoint &)), this, SLOT(picZuMousePressed(const QPoint &)));
    m_pPictureZu->setGeometry(2, 2, m_iPictureW - 4, page->height() - 4);
    int x = m_pPictureZu->x() + m_pPictureZu->width() + 5;
    int y = 5;
    m_pHeavyZu = new QPushButton(tr("\xd1\xa1\xd4\xf1\xd6\xd8\xce\xef"  /* 选择重物 */), page);
    m_pHeavyZu->setGeometry(x, y, m_iButtonW, m_iButtonH);
    connect(m_pHeavyZu, SIGNAL(clicked ()), this, SLOT(choiceZhongWu_Zu()));
    m_pClearZu = new QPushButton(tr("\xc7\xe5\xbf\xd5\xd6\xd8\xce\xef"  /* 清空重物 */), page);
    m_pClearZu->setGeometry(m_pHeavyZu->x() + m_pHeavyZu->width() + 6, y, m_iButtonW, m_iButtonH);
    connect(m_pClearZu, SIGNAL(clicked ()), this, SLOT(clearZhongWu_Zu()));
    y += m_iButtonH + 6;
    m_pChoiceDing = new QPushButton(tr("\xd1\xa1\xd4\xf1\xb6\xa8\xbb\xac\xc2\xd6"  /* 选择定滑轮 */), page);
    m_pChoiceDing->setGeometry(x, y, m_iButtonW, m_iButtonH);
    connect(m_pChoiceDing, SIGNAL(clicked ()), this, SLOT(choiceDingHuaLun()));
    m_pReset = new QPushButton(tr("\xd6\xd8\xd0\xc2\xc8\xc6\xcf\xdf"  /* 重新绕线 */), page);
    m_pReset->setGeometry(m_pChoiceDing->x() + m_pChoiceDing->width() + 6, y, m_iButtonW, m_iButtonH);
    connect(m_pReset, SIGNAL(clicked ()), this, SLOT(resetRopeDots()));
    y += m_iButtonH + 6;
    m_pChoiceDong = new QPushButton(tr("\xd1\xa1\xd4\xf1\xb6\xaf\xbb\xac\xc2\xd6"  /* 选择动滑轮 */), page);
    m_pChoiceDong->setGeometry(x, y, m_iButtonW, m_iButtonH);
    connect(m_pChoiceDong, SIGNAL(clicked ()), this, SLOT(choiceDongHuaLun()));
    y += m_iH * 2;
    QLabel* label = new QLabel(tr("\xbb\xfa\xd0\xb5\xd0\xa7\xc2\xca:"  /* 机械效率: */), page);
    label->setGeometry(x, y, m_iW * 3, m_iH);
    m_pEfficiencyZu = new VLLineEdit(page);
    m_pEfficiencyZu->setGeometry(label->x() + label->width(), label->y(), m_iW * 2, m_iH + 2);
    label = new QLabel(tr(" %"), page);
    label->setGeometry(m_pEfficiencyZu->x() + m_pEfficiencyZu->width(), m_pEfficiencyZu->y(), m_iW, m_iH);
    y += m_iH + 6;
    m_pShowPullZu = new QCheckBox(tr("\xcf\xd4\xca\xbe\xc9\xfe\xd7\xd3\xb5\xc4\xc0\xad\xc1\xa6"  /* 显示绳子的拉力 */), page);
    m_pShowPullZu->setGeometry(x, y, m_iW * 5, m_iH);
    y = page->height() - m_iButtonH * 2 + 10;
    m_pOkZu = new QPushButton(tr("\xc8\xb7\xb6\xa8"  /* 确定 */), page);
    m_pOkZu->setGeometry(x, y, m_iW * 2, m_iButtonH);
    m_pCancelZu = new QPushButton(tr("\xc8\xa1\xcf\xfb"  /* 取消 */), page);
    m_pCancelZu->setGeometry(m_pOkZu->x() + m_pOkZu->width() + 10, m_pOkZu->y(), m_pOkZu->width(), m_iButtonH);
    connect(m_pOkZu, SIGNAL(clicked ()), this, SLOT(btnClickOk_Zu()));
    connect(m_pCancelZu, SIGNAL(clicked ()), this, SLOT(reject ()));
}

void vlpHuaLun::createDialogB(QWidget* page)
{
    if (!page)
        return;
    m_pFrameDong = new QLabel(page);
    m_pFrameDong->setGeometry(0, 0, m_iPictureW, page->height());
    m_pFrameDong->setBackgroundColor(m_colorLine);
    m_pPictureDong = new QLabel(m_pFrameDong);
    m_pPictureDong->setGeometry(2, 2, m_iPictureW - 4, page->height() - 4);
    int x = m_pPictureDong->x() + m_pPictureDong->width() + 5;
    int y = 5;
    m_pHeavyDong = new QPushButton(tr("\xd1\xa1\xd4\xf1\xd6\xd8\xce\xef"  /* 选择重物 */), page);
    m_pHeavyDong->setGeometry(x, y, m_iButtonW, m_iButtonH);
    connect(m_pHeavyDong, SIGNAL(clicked ()), this, SLOT(choiceZhongWu_Dong()));
    m_pClearDong = new QPushButton(tr("\xc7\xe5\xbf\xd5\xd6\xd8\xce\xef"  /* 清空重物 */), page);
    m_pClearDong->setGeometry(m_pHeavyDong->x() + m_pHeavyDong->width() + 10, y, m_iButtonW, m_iButtonH);
    connect(m_pClearDong, SIGNAL(clicked ()), this, SLOT(clearZhongWu_Dong()));
    y += m_iH * 4;
    QLabel* label = new QLabel(tr("\xbb\xfa\xd0\xb5\xd0\xa7\xc2\xca:"  /* 机械效率: */), page);
    label->setGeometry(x, y, m_iW * 3, m_iH);
    m_pEfficiencyDong = new VLLineEdit(page);
    m_pEfficiencyDong->setGeometry(label->x() + label->width(), label->y(), m_iW * 2, m_iH + 2);
    label = new QLabel(tr(" %"), page);
    label->setGeometry(m_pEfficiencyDong->x() + m_pEfficiencyDong->width(), m_pEfficiencyDong->y(), m_iW, m_iH);
    y += m_iH + 6;
    m_pShowPullDong = new QCheckBox(tr("\xcf\xd4\xca\xbe\xc9\xfe\xd7\xd3\xb5\xc4\xc0\xad\xc1\xa6"  /* 显示绳子的拉力 */), page);
    m_pShowPullDong->setGeometry(x, y, m_iW * 5, m_iH);
    y = page->height() - m_iButtonH * 2;
    m_pOkDong = new QPushButton(tr("\xc8\xb7\xb6\xa8"  /* 确定 */), page);
    m_pOkDong->setGeometry(x, y, m_iW * 2, m_iButtonH);
    m_pCancelDong = new QPushButton(tr("\xc8\xa1\xcf\xfb"  /* 取消 */), page);
    m_pCancelDong->setGeometry(m_pOkDong->x() + m_pOkDong->width() + 10, m_pOkDong->y(), m_pOkDong->width(), m_iButtonH);
    connect(m_pOkDong, SIGNAL(clicked ()), this, SLOT(btnClickOk_Dong()));
    connect(m_pCancelDong, SIGNAL(clicked ()), this, SLOT(reject ()));
}

void vlpHuaLun::createDialogA(QWidget* page)
{
    if (!page)
        return;
    m_pFrameDing = new QLabel(page);
    m_pFrameDing->setGeometry(0, 0, m_iPictureW, page->height());
    m_pFrameDing->setBackgroundColor(m_colorLine);
    m_pPictureDing = new QLabel(m_pFrameDing);
    m_pPictureDing->setGeometry(2, 2, m_iPictureW - 4, page->height() - 4);
    int x = m_pPictureDing->x() + m_pPictureDing->width() + 5;
    int y = 5;
    m_pHeavyDing = new QPushButton(tr("\xd1\xa1\xd4\xf1\xd6\xd8\xce\xef"  /* 选择重物 */), page);
    m_pHeavyDing->setGeometry(x, y, m_iButtonW, m_iButtonH);
    connect(m_pHeavyDing, SIGNAL(clicked ()), this, SLOT(choiceZhongWu_Ding()));
    m_pClearDing = new QPushButton(tr("\xc7\xe5\xbf\xd5\xd6\xd8\xce\xef"  /* 清空重物 */), page);
    m_pClearDing->setGeometry(m_pHeavyDing->x() + m_pHeavyDing->width() + 10, y, m_iButtonW, m_iButtonH);
    connect(m_pClearDing, SIGNAL(clicked ()), this, SLOT(clearZhongWu_Ding()));
    y += m_iH * 4;
    QLabel* label = new QLabel(tr("\xbb\xfa\xd0\xb5\xd0\xa7\xc2\xca:"  /* 机械效率: */), page);
    label->setGeometry(x, y, m_iW * 3, m_iH);
    m_pEfficiencyDing = new VLLineEdit(page);
    m_pEfficiencyDing->setGeometry(label->x() + label->width(), label->y(), m_iW * 2, m_iH + 2);
    label = new QLabel(tr(" %"), page);
    label->setGeometry(m_pEfficiencyDing->x() + m_pEfficiencyDing->width(), m_pEfficiencyDing->y(), m_iW, m_iH);
    y += m_iH + 6;
    m_pShowPullDing = new QCheckBox(tr("\xcf\xd4\xca\xbe\xc9\xfe\xd7\xd3\xb5\xc4\xc0\xad\xc1\xa6"  /* 显示绳子的拉力 */), page);
    m_pShowPullDing->setGeometry(x, y, m_iW * 5, m_iH);
    y = page->height() - m_iButtonH * 2;
    m_pOkDing = new QPushButton(tr("\xc8\xb7\xb6\xa8"  /* 确定 */), page);
    m_pOkDing->setGeometry(x, y, m_iW * 2, m_iButtonH);
    m_pCancelDing = new QPushButton(tr("\xc8\xa1\xcf\xfb"  /* 取消 */), page);
    m_pCancelDing->setGeometry(m_pOkDing->x() + m_pOkDing->width() + 10, m_pOkDing->y(), m_pOkDing->width(), m_iButtonH);
    connect(m_pOkDing, SIGNAL(clicked ()), this, SLOT(btnClickOk_Ding()));
    connect(m_pCancelDing, SIGNAL(clicked ()), this, SLOT(reject ()));
}

vlpHuaLun::vlpHuaLun(VLPPulleyGroup* group, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 1, true, 0), m_pGroup(group)
{
    m_pDots = new GROUP_ROPE_DOT_TYPE[VLPPulleyGroup::ROPE_DOTS];
    if (m_pGroup) {
        m_type = m_pGroup->getPulleyType();
        m_heavy = m_pGroup->getHeavyType();
        m_dbEfficiency = m_pGroup->getMachineEfficiency();
        m_bShowPull = m_pGroup->isShowLinePull();
        m_iDingNum = m_pGroup->getImmobilePulleyNum();
        m_iDongNum = m_pGroup->getMobilePulleyNum();
        m_pGroup->getRopeDots(&m_pDots, VLPPulleyGroup::ROPE_DOTS);
    } else {
        m_type = PGT_IMMOBILE;
        m_heavy = PHT_NONE;
        m_dbEfficiency = 100;
        m_bShowPull = 1;
        m_iDingNum = 1;
        m_iDongNum = 1;
        memset(m_pDots, 0, sizeof(GROUP_ROPE_DOT_TYPE) * VLPPulleyGroup::ROPE_DOTS);
    }
    m_pixDing = vlpLoadPixmap("res/f_hl1");
    m_pixDing1 = vlpLoadPixmap("res/hl_ding1");
    m_pixDing2 = vlpLoadPixmap("res/hl_ding2");
    m_pixDong = vlpLoadPixmap("res/f_hl2");
    m_pixDong1 = vlpLoadPixmap("res/hl_dong1");
    m_pixDong2 = vlpLoadPixmap("res/hl_dong2");
    m_pixWoodBox = vlpLoadPixmap("res/f_hl_mu");
    m_pixIronBox = vlpLoadPixmap("res/f_hl_tie");
    m_pixWaterBarrel = vlpLoadPixmap("res/f_hl_ton");
    QPainter p(this);
    m_iH = YI_FONT_HEIGHT + 2;
    m_iW = YI_FONT_WIDTH;
    m_iButtonH = m_iH + 6;
    m_iButtonW = m_iW * 4 - 6;
    setCaption(tr("\xbb\xac\xc2\xd6\xc6\xf7\xbc\xfe\xc9\xe8\xd6\xc3"  /* 滑轮器件设置 */));
    setFixedSize(320, 214);
    m_colorBg = Qt::white;
    m_colorLine = foregroundColor();
    m_pTab = new QTabWidget(this);
    m_pTab->setFixedSize(width(), height());
    for (int i = 0; i < 3; i++) {
        m_pBox[i] = new QVBox(m_pTab);
        m_pPage[i] = new QFrame(m_pBox[i]);
        m_pPage[i]->setFixedSize(m_pTab->width() - 12, m_pTab->height() - 35);
        m_pTab->addTab(m_pBox[i], tr(PAGE_NAME[i]));
    }
    m_iPictureW = m_pPage[0]->width() / 9 * 4;
    createDialogA(m_pPage[0]);
    createDialogB(m_pPage[1]);
    createDialogC(m_pPage[2]);
    setData();
    m_pTab->setCurrentPage(m_type - 1);
    connect(m_pTab, SIGNAL(currentChanged(QWidget *)), this, SLOT(tabChanged()));
}
