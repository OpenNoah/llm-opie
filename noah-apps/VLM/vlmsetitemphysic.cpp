/* vlmsetitemphysic.cpp: vlmSetItemPhysic: the 物理属性 page of vlmSportObjectSet, see vlmsetitemphysic.h. */

#include "vlmsetitemphysic.h"
#include "nk2messagebox.h"
#include "vlcolorlabel.h"
#include "vlmcheckbox.h"
#include "vlmlinelabel.h"
#include "vlmnumlineedit.h"
#include "vlmtablabelitem.h"
#include <qbuttongroup.h>
#include <qcolor.h>
#include <qcombobox.h>
#include <qfont.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qradiobutton.h>
#include <qsize.h>
#include <qtabwidget.h>
#include <qvbox.h>
#include <stdlib.h>
#include "vlmkernel.h"
#include "vlmdraw.h"
#include "vlmguifun.h"
#include "mytoolbar.h"   /* YI_FONT_WIDTH, YI_FONT_HEIGHT */

#include "vlmcanvasview.h"
#include "vlmath.h"
#include <math.h>

extern QString pIdName;    /* vlmsportobjectset.cpp */
extern QString old_name;   /* vlmsportobjectset.cpp */

/* @0x494b50 */
void vlmSetItemPhysic::setNumTextA(const QString&)
{
    m_b2888 = true;
}

/* @0x494b5c */
void vlmSetItemPhysic::setNumTextB(const QString&)
{
    m_b2889 = true;
}

/* @0x494b68 */
void vlmSetItemPhysic::setNumTextC(const QString&)
{
    m_b2890 = true;
}

/* @0x494b74 */
void vlmSetItemPhysic::setNumTextD(const QString&)
{
    m_b2891 = true;
}

/* @0x494b80 */
void vlmSetItemPhysic::ZhiXianGuiDaoZuoBiaoFangShi(int a1)
{
    if (a1 == 0) {
        m_edit2220->show();
        m_edit2228->show();
        m_edit2232->hide();
        m_edit2236->hide();
    } else {
        m_edit2220->hide();
        m_edit2228->hide();
        m_edit2232->show();
        m_edit2236->show();
    }
}

/* @0x494c98 */
void vlmSetItemPhysic::createData_CWY()
{
    m_d2400[0] = aaaa.d232;
    m_d2400[1] = aaaa.d240;
}

/* @0x494ce0 */
QString vlmSetItemPhysic::getName()
{
    return pIdName;
}

/* @0x494d24 */
void vlmSetItemPhysic::write_temp()
{
    aaaa = s_obj[PHY_NO];
    aaaa.s480 = s_obj[PHY_NO].s480;
    aaaa.s484 = s_obj[PHY_NO].s484;
}

/* @0x495324 */
void vlmSetItemPhysic::createData_JBSX()
{
    write_temp();
    pIdName = s_obj[PHY_NO].s480;
    m_d2320[0] = aaaa.d264;
    switch (m_type260) {
    case THING_OBJ:
        m_d2320[1] = aaaa.d288;
        m_d2320[2] = aaaa.d224;
        m_d2320[3] = 1 - aaaa.d128;
        break;
    case THING_HUAKUAI:
        m_d2320[2] = aaaa.d224;
        m_d2320[3] = 1 - aaaa.d128;
        break;
    }
}

/* @0x495478 */
void vlmSetItemPhysic::createData_lianjieganggan()
{
    for (int i = 0; i < 5; i++)
        m_d2320[i] = E_GAN[PHY_NO][i];
    m_s2308 = s_obj[(int)m_d2320[0]].s480;
    m_s2312 = s_obj[(int)m_d2320[1]].s480;
    pIdName = E_GAN_name[PHY_NO];
    old_name = pIdName;
}

/* @0x4955f0 */
void vlmSetItemPhysic::creareData_xuanguaganggan()
{
    for (int i = 0; i < 6; i++)
        m_d2320[i] = GAN[PHY_NO][i];
    pIdName = GAN_name[PHY_NO];
    old_name = pIdName;
}

/* @0x495688 */
void vlmSetItemPhysic::createData_lianjiexisheng()
{
    for (int i = 0; i < 5; i++)
        m_d2320[i] = E_SH[PHY_NO][i];
    m_s2308 = s_obj[(int)m_d2320[0]].s480;
    m_s2312 = s_obj[(int)m_d2320[1]].s480;
    pIdName = E_SH_name[PHY_NO];
    old_name = pIdName;
}

/* @0x495800 */
void vlmSetItemPhysic::createData_xuanguaxisheng()
{
    for (int i = 0; i < 6; i++)
        m_d2320[i] = SH[PHY_NO][i];
    pIdName = SH_name[PHY_NO];
    old_name = pIdName;
}

/* @0x495898 */
void vlmSetItemPhysic::createData_lianjietanhuang()
{
    for (int i = 0; i < 5; i++)
        m_d2320[i] = E_TH[PHY_NO][i];
    pIdName = E_TH_name[PHY_NO];
    old_name = pIdName;
}

/* @0x49592c */
void vlmSetItemPhysic::createData_xuanguatanhuang()
{
    for (int i = 0; i < 6; i++)
        m_d2320[i] = TH[PHY_NO][i];
    pIdName = TH_name[PHY_NO];
    old_name = pIdName;
}

/* @0x4959c4 */
void vlmSetItemPhysic::createData_hualun()
{
    pIdName = hua_lun[PHY_NO].s28;
    old_name = pIdName;
    m_d2320[0] = hua_lun[PHY_NO].d8;
    m_d2320[1] = hua_lun[PHY_NO].d16;
}

/* @0x495a94 */
void vlmSetItemPhysic::createData_dingzi()
{
    pIdName = ding_zi[PHY_NO].s24;
    old_name = pIdName;
    m_d2320[0] = ding_zi[PHY_NO].d8;
    m_d2320[1] = ding_zi[PHY_NO].d16;
}

/* @0x495b54 */
void vlmSetItemPhysic::createData_yuanhuguidao()
{
    pIdName = CT_name[PHY_NO];
    old_name = CT_name[PHY_NO];
    for (int i = 0; i < 7; i++)
        m_d2320[i] = CT[PHY_NO][i];
    if (creating_key != 0) {
        m_d2320[2] = 0;
        m_d2320[3] = 2 * M_PI;
    }
    m_d2320[2] = m_d2320[2] * 180 * M_1_PI;
    m_d2320[3] = m_d2320[3] * 180 * M_1_PI;
    if (m_d2320[2] - (int)m_d2320[2] < 0.001)
        m_d2320[2] = (int)m_d2320[2];
    if (m_d2320[3] - (int)m_d2320[3] < 0.001)
        m_d2320[3] = (int)m_d2320[3];
}

/* @0x495d30 */
void vlmSetItemPhysic::createData_zunijiezhi()
{
    pIdName = ZZ_name[PHY_NO];
    old_name = ZZ_name[PHY_NO];
    m_d2320[0] = ZZ[PHY_NO][3];
    m_d2320[1] = ZZ[PHY_NO][1];
    m_d2320[2] = ZZ[PHY_NO][0];
    m_d2320[3] = ZZ[PHY_NO][2];
    m_d2320[4] = ZZ[PHY_NO][4];
    m_d2320[5] = ZZ[PHY_NO][5];
    m_d2320[6] = ZZ[PHY_NO][6];
}

/* @0x495e70 */
void vlmSetItemPhysic::createData_cichang()
{
    pIdName = BA_name[PHY_NO];
    old_name = BA_name[PHY_NO];
    m_d2320[0] = BA[PHY_NO][3];
    m_d2320[1] = BA[PHY_NO][1];
    m_d2320[2] = BA[PHY_NO][0];
    m_d2320[3] = BA[PHY_NO][2];
    m_d2320[4] = BA[PHY_NO][5];
    m_d2320[5] = 0;
    m_d2320[9] = 0;
    if (creating_key != 1) {
        if (BA[PHY_NO][4] == -1)
            m_d2320[5] = 1;
        if (BA[PHY_NO][4] == 10)
            m_d2320[9] = 1;
        if (BA[PHY_NO][4] == -10) {
            m_d2320[5] = 1;
            m_d2320[9] = 1;
        }
    }
    m_d2320[6] = (BA[PHY_NO][0] + BA[PHY_NO][2]) / 2;
    m_d2320[7] = (BA[PHY_NO][1] + BA[PHY_NO][3]) / 2;
    m_d2320[8] = (BA[PHY_NO][0] - BA[PHY_NO][2]) / 2;
    if (m_d2320[8] < 0)
        m_d2320[8] = 0 - m_d2320[8];
}

/* @0x496170 */
void vlmSetItemPhysic::createData_dianchang()
{
    pIdName = EA_name[PHY_NO];
    old_name = EA_name[PHY_NO];
    m_d2320[0] = EA[PHY_NO][3];
    m_d2320[1] = EA[PHY_NO][1];
    m_d2320[2] = EA[PHY_NO][0];
    m_d2320[3] = EA[PHY_NO][2];
    m_d2320[4] = EA[PHY_NO][5];
    m_d2320[5] = EA[PHY_NO][4] * 180 * M_1_PI;
}

/* @0x4962b4 */
void vlmSetItemPhysic::createData_dianhe()
{
    pIdName = EE_name[PHY_NO];
    old_name = EE_name[PHY_NO];
    m_d2320[0] = EE[PHY_NO][0];
    m_d2320[1] = EE[PHY_NO][1];
    m_d2320[2] = EE[PHY_NO][2];
}

/* @0x496394 */
void vlmSetItemPhysic::createData_yinli()
{
    pIdName = MMM_name[PHY_NO];
    old_name = MMM_name[PHY_NO];
    m_d2320[0] = MMM[PHY_NO][0];
    m_d2320[1] = MMM[PHY_NO][1];
    m_d2320[2] = MMM[PHY_NO][2];
}

/* @0x496474 */
void vlmSetItemPhysic::createData_value()
{
    if (m_type260 == THING_OBJ)
        return;
    switch (m_type260) {
    case THING_HUAKUAI:
        m_d2640[0] = aaaa.d8;
        m_d2640[1] = aaaa.d16;
        s_obj[PHY_NO].i76 = s_obj[aaaa.i72].i76;
        s_obj[PHY_NO].d56 = s_obj[aaaa.i72].d56;
        s_obj[PHY_NO].d64 = s_obj[aaaa.i72].d64;
        break;
    case THING_PINGBAN:
        m_d2640[0] = aaaa.d8;
        m_d2640[1] = aaaa.d16;
        m_d2640[2] = aaaa.d24;
        m_d2640[3] = aaaa.d32;
        break;
    case THING_XIEMIAN:
        m_d2640[0] = aaaa.d16;
        if (aaaa.i76 == 0)
            m_d2640[1] = aaaa.d56;
        else
            m_d2640[1] = aaaa.d64;
        m_d2640[2] = aaaa.d24;
        m_d2640[3] = aaaa.d32;
        if (aaaa.i76 == 0)
            s_obj[PHY_NO].d8 = aaaa.d16 / tan(aaaa.d56 / 180 * M_PI);
        else
            s_obj[PHY_NO].d8 = aaaa.d16 / tan(aaaa.d64 / 180 * M_PI);
        s_obj[PHY_NO].d56 = aaaa.d56;
        s_obj[PHY_NO].d64 = aaaa.d64;
        break;
    }
}

/* @0x4967d8 */
int vlmSetItemPhysic::savePic()
{
    QPoint p[3];
    if (m_i300 == 1 && aaaa.i0 == 1 && !m_s304.isNull() && !m_s304.isEmpty()) {
        bitmap[PHY_NO] = QImage(m_s304);
        bitmap[PHY_NO].setAlphaBuffer(true);
        bitmap_flash[PHY_NO] = QImage(m_s304);
        bitmap_flash[PHY_NO].setAlphaBuffer(true);
        s_obj[PHY_NO].s484 = aaaa.s484;
        s_obj[PHY_NO].i384 = 1;
        s_obj[PHY_NO].i388 = aaaa.i388;
        s_obj[PHY_NO].i392 = aaaa.i392;
        s_obj[PHY_NO].i396 = aaaa.i396;
        s_obj[PHY_NO].i400 = aaaa.i400;
        s_obj[PHY_NO].i364[0] = m_qcolor292.red();
        s_obj[PHY_NO].i364[1] = m_qcolor292.green();
        s_obj[PHY_NO].i364[2] = m_qcolor292.blue();
        s_obj[PHY_NO].i360 = qcolorToInt(m_qcolor292);
        s_obj[PHY_NO].i404 = qcolorToInt(m_qcolor284);
        s_obj[PHY_NO].i408 = aaaa.i408;
        makeTransparentImg(&bitmap_flash[PHY_NO], 0.55);
        return 1;
    }
    double t;
    double x, y;
    int w, h;
    switch (aaaa.i0) {
    case 1:
        bitmap[PHY_NO] = m_image312;
        s_obj[PHY_NO].i404 = gndcolor;
        s_obj[PHY_NO].i408 = 1;
        s_obj[PHY_NO].s484 = "";
        s_obj[PHY_NO].i384 = 0;
        s_obj[PHY_NO].i388 = -s_obj[PHY_NO].i356;
        s_obj[PHY_NO].i392 = -s_obj[PHY_NO].i356;
        s_obj[PHY_NO].i396 = s_obj[PHY_NO].i356;
        s_obj[PHY_NO].i400 = s_obj[PHY_NO].i356;
        s_obj[PHY_NO].i364[0] = m_qcolor292.red();
        s_obj[PHY_NO].i364[1] = m_qcolor292.green();
        s_obj[PHY_NO].i364[2] = m_qcolor292.blue();
        s_obj[PHY_NO].i360 = qcolorToInt(m_qcolor292);
        break;
    case 2:
        t = 0;
        if (s_obj[PHY_NO].i0 == 2) {
            if (s_obj[s_obj[PHY_NO].i72].i0 == 3)
                s_obj[PHY_NO].d96 = s_obj[PHY_NO].d232 - s_obj[s_obj[PHY_NO].i72].d232;
            if (s_obj[s_obj[PHY_NO].i72].i0 == 4) {
                s_obj[PHY_NO].d96 = s_obj[PHY_NO].d232 - s_obj[s_obj[PHY_NO].i72].d232;
                double y0 = s_obj[s_obj[PHY_NO].i72].d16 / -3 + s_obj[s_obj[PHY_NO].i72].d240;
                if (s_obj[PHY_NO].i76 == 0) {
                    t = s_obj[PHY_NO].d56 / 180 * M_PI;
                    s_obj[PHY_NO].d240 = y0 + (s_obj[PHY_NO].d232 - (2 * s_obj[s_obj[PHY_NO].i72].d8 / -3 + s_obj[s_obj[PHY_NO].i72].d232)) * tan(t) + s_obj[PHY_NO].d16 / 2 / cos(t);
                } else if (s_obj[PHY_NO].i76 == 1) {
                    t = s_obj[PHY_NO].d64 / 180 * M_PI;
                    s_obj[PHY_NO].d240 = y0 + (2 * s_obj[s_obj[PHY_NO].i72].d8 / 3 + s_obj[s_obj[PHY_NO].i72].d232 - s_obj[PHY_NO].d232) * tan(t) + s_obj[PHY_NO].d16 / 2 / cos(t);
                }
                s_obj[PHY_NO].d104 = s_obj[PHY_NO].d240 - s_obj[s_obj[PHY_NO].i72].d240;
            }
        }
        if (s_obj[s_obj[PHY_NO].i72].i0 == 4) {
            if (s_obj[PHY_NO].i76 == 0)
                t = s_obj[PHY_NO].d56;
            else
                t = s_obj[PHY_NO].d64;
        }
        bitmap[PHY_NO] = DrawBlock(s_obj[PHY_NO].d8 / ENLARGE, s_obj[PHY_NO].d16 / ENLARGE, t, s_obj[PHY_NO].i76);
        bitmap_flash[PHY_NO] = DrawBlock(s_obj[PHY_NO].d8 / ENLARGE, s_obj[PHY_NO].d16 / ENLARGE, t, s_obj[PHY_NO].i76);
        w = bitmap[PHY_NO].width();
        h = bitmap[PHY_NO].height();
        s_obj[PHY_NO].i388 = -w / 2;
        s_obj[PHY_NO].i392 = -h / 2;
        s_obj[PHY_NO].i396 = w - w / 2;
        s_obj[PHY_NO].i400 = h - h / 2;
        s_obj[PHY_NO].i384 = 1;
        break;
    case 3:
        w = (int)(s_obj[PHY_NO].d8 / ENLARGE);
        h = (int)(s_obj[PHY_NO].d16 / ENLARGE);
        bitmap[PHY_NO] = DrawBoard(w, h);
        bitmap_flash[PHY_NO] = DrawBoard(w, h);
        s_obj[PHY_NO].i388 = -w / 2;
        s_obj[PHY_NO].i392 = -h / 2;
        s_obj[PHY_NO].i396 = w - w / 2;
        s_obj[PHY_NO].i400 = h - h / 2;
        s_obj[PHY_NO].i384 = 1;
        break;
    case 4:
        w = (int)(s_obj[PHY_NO].d8 / ENLARGE);
        h = (int)(s_obj[PHY_NO].d16 / ENLARGE);
        bitmap[PHY_NO] = DrawBevel(w, h, s_obj[PHY_NO].i76);
        bitmap_flash[PHY_NO] = DrawBevel(w, h, s_obj[PHY_NO].i76);
        p[0].rx() = 0;
        p[0].ry() = 0;
        p[1].rx() = bitmap[PHY_NO].width();
        p[1].ry() = 0;
        if (s_obj[PHY_NO].i76 == 0) {
            p[2].rx() = 0;
            p[2].ry() = bitmap[PHY_NO].height();
        } else if (s_obj[PHY_NO].i76 == 1) {
            p[2].rx() = bitmap[PHY_NO].width();
            p[2].ry() = bitmap[PHY_NO].height();
        }
        s_obj[PHY_NO].i384 = 1;
        sjx_zhongxin_x(bitmap[PHY_NO].width() - p[0].rx(), bitmap[PHY_NO].height() - p[0].ry(), bitmap[PHY_NO].width() - p[1].rx(), bitmap[PHY_NO].height() - p[1].ry(), bitmap[PHY_NO].width() - p[2].rx(), bitmap[PHY_NO].height() - p[2].ry(), &x, &y);
        s_obj[PHY_NO].i388 = -(int)x;
        s_obj[PHY_NO].i392 = -(int)y;
        s_obj[PHY_NO].i396 = bitmap[PHY_NO].width() - (int)x;
        s_obj[PHY_NO].i400 = bitmap[PHY_NO].height() - (int)y;
        break;
    }
    makeTransparentImg(&bitmap_flash[PHY_NO], 0.55);
    return 1;
}

/* @0x4976d8 */
int vlmSetItemPhysic::drawPic()
{
    if (m_type260 != THING_OBJ)
        return 1;
    if (m_i300 != 0 && !m_s304.isNull() && !m_s304.isEmpty()) {
        m_image312 = QImage(m_s304);
        m_image312.setAlphaBuffer(true);
        bitmap_flash[PHY_NO] = QImage(m_s304);
        bitmap_flash[PHY_NO].setAlphaBuffer(true);
        aaaa.s484 = m_s304;
        aaaa.i408 = m_b308;
        aaaa.i388 = -m_image312.width() / 2;
        aaaa.i392 = -m_image312.height() / 2;
        aaaa.i396 = -aaaa.i388;
        aaaa.i400 = -aaaa.i392;
    } else if (aaaa.i0 == 1) {
        m_image312 = DrawBall(s_obj[PHY_NO].i356, m_qcolor292.red(), m_qcolor292.green(), m_qcolor292.blue());
        bitmap_flash[PHY_NO] = DrawBall(s_obj[PHY_NO].i356, m_qcolor292.red(), m_qcolor292.green(), m_qcolor292.blue());
    }
    if (m_label256 == 0)
        return 1;
    int x = (m_label256->width() - m_image312.width()) / 2;
    int y = (m_label256->height() - m_image312.height()) / 2;
    if (m_image312 != 0) {
        QPixmap pm(QSize(m_label256->width(), m_label256->height()));
        pm.fill(QColor(gndcolor));
        QPainter p(&pm);
        p.drawImage(x, y, m_image312);
        p.end();
        m_label256->setBackgroundPixmap(pm);
    }
    return 1;
}

/* @0x497c60 */
void vlmSetItemPhysic::setPicFileName(QString a1)
{
    m_s304 = a1;
    if (m_type260 == THING_OBJ)
        drawPic();
}

/* @0x497cc4 */
void vlmSetItemPhysic::setClarity(int a1)
{
    m_b308 = a1 & 1;
    if (m_type260 == THING_OBJ)
        drawPic();
}

/* @0x497cf8 */
void vlmSetItemPhysic::setDrawModle(int a1)
{
    m_i300 = a1;
    if (m_type260 == THING_OBJ)
        drawPic();
}

/* @0x497d28 */
void vlmSetItemPhysic::createData_QTWL()
{
    m_b2890 = false;
    m_b2891 = false;
    m_d2560[0] = aaaa.d272;
    m_d2560[1] = aaaa.d280;
    m_d2880 = sqrt(aaaa.d272 * aaaa.d272 + aaaa.d280 * aaaa.d280);
    if (aaaa.d272 == 0) {
        if (aaaa.d280 == 0)
            m_d2872 = 0;
        else if (aaaa.d280 > 0)
            m_d2872 = 90;
        else
            m_d2872 = 270;
    } else {
        m_d2872 = atan(aaaa.d280 / aaaa.d272) * M_1_PI * 180;
        if (aaaa.d272 < 0)
            m_d2872 = m_d2872 + 180;
        if (m_d2872 < 0)
            m_d2872 = m_d2872 + 360;
    }
    m_d2560[2] = m_d2880;
    m_d2560[3] = m_d2872;
}

/* @0x497f48 */
void vlmSetItemPhysic::createData_CSD()
{
    m_b2888 = false;
    m_b2889 = false;
    m_d2480[0] = aaaa.d248;
    m_d2480[1] = aaaa.d256;
    m_d2864 = sqrt(aaaa.d248 * aaaa.d248 + aaaa.d256 * aaaa.d256);
    if (aaaa.d248 == 0) {
        if (aaaa.d256 == 0)
            m_d2856 = 0;
        else if (aaaa.d256 > 0)
            m_d2856 = 90;
        else
            m_d2856 = 270;
    } else {
        m_d2856 = atan(aaaa.d256 / aaaa.d248) * M_1_PI * 180;
        if (aaaa.d248 < 0)
            m_d2856 = m_d2856 + 180;
        if (m_d2856 < 0)
            m_d2856 = m_d2856 + 360;
    }
    m_d2480[2] = m_d2864;
    m_d2480[3] = m_d2856;
}

/* @0x498168 */
void vlmSetItemPhysic::createData_ACTIONLESS()
{
    createData_JBSX();
    createData_value();
    createData_CWY();
    createData_CSD();
    createData_QTWL();
}

/* @0x4981f8 */
void vlmSetItemPhysic::setBackgroundColor(QColor a1)
{
    m_qcolor284 = a1;
    if (m_type260 == THING_OBJ)
        drawPic();
}

/* @0x49825c */
void vlmSetItemPhysic::setMobileColor(QColor a1)
{
    m_qcolor292 = a1;
    if (m_type260 == THING_OBJ)
        drawPic();
}

/* @0x4982c0 */
void vlmSetItemPhysic::createData_fuzhudian()
{
    pIdName = gu_ding_dian[PHY_NO].s88;
    old_name = pIdName;
    m_d2320[0] = gu_ding_dian[PHY_NO].d8;
    m_d2320[1] = gu_ding_dian[PHY_NO].d16;
    m_s2316 = gu_ding_dian[PHY_NO].s100;
    m_qcolor2284 = QColor(gu_ding_dian[PHY_NO].i40);
    m_b2848 = gu_ding_dian[PHY_NO].i52 != 0;
    m_i2832 = -1;
    m_i2836 = -1;
    for (int i = 0; i < 100; i++) {
        if (du_liang[i].i0 == 0)
            break;
        if ((du_liang[i].i0 == 1 || du_liang[i].i0 == -1) && du_liang[i].i40 == 2 && du_liang[i].s76 == gu_ding_dian[PHY_NO].s88) {
            if (du_liang[i].i44 == 100) {
                if (du_liang[i].s64 != "") {
                    m_i2832 = i;
                    m_s2308 = du_liang[i].s64;
                }
            } else if (du_liang[i].i44 == 101) {
                if (du_liang[i].s64 != "") {
                    m_i2836 = i;
                    m_s2312 = du_liang[i].s64;
                }
            }
        }
    }
}

/* @0x49856c */
void vlmSetItemPhysic::re_set()
{
    m_i2832 = -1;
    m_i2836 = -1;
    for (int i = 0; i < 100; i++) {
        if (du_liang[i].i0 == 0)
            break;
        if ((du_liang[i].i0 == 1 || du_liang[i].i0 == -1) && du_liang[i].i40 == 2 && du_liang[i].s76 == gu_ding_dian[PHY_NO].s88) {
            if (du_liang[i].i44 == 100) {
                if (du_liang[i].s64 != "")
                    m_i2832 = i;
            } else if (du_liang[i].i44 == 101) {
                if (du_liang[i].s64 != "")
                    m_i2836 = i;
            }
        }
    }
}

/* @0x498700 */
void vlmSetItemPhysic::getWidgetId(QWidget* a1)
{
    if (a1 == m_box1432)
        m_i1448 = 0;
    else
        m_i1448 = 1;
    getTabId(m_i1448);
}

/* @0x498744 */
void vlmSetItemPhysic::initComBox(QComboBox* a1)
{
    if (a1->count() != 0)
        a1->clear();
    for (int i = 0; s_obj[i].d264 != 0; i++)
        a1->insertItem(s_obj[i].s480);
}

/* @0x49882c */
void vlmSetItemPhysic::createLabelForYL()
{
    if (m_label256 != 0) {
        m_label256->show();
        return;
    }
    m_label256 = new QLabel(this);
    m_label256->setGeometry(8 * m_i160 + 30, 11, 280 - (8 * m_i160 + 30), 120);
    drawPic();
    m_label256->show();
}

/* @0x49894c */
void vlmSetItemPhysic::vlmSetFont(vlmTabLabelItem* a1, bool a2)
{
    if (a1 == 0)
        return;
    QFont f(a1->font());
    f.setBold(a2);
    a1->setFont(f);
}

/* @0x498a2c */
void vlmSetItemPhysic::moveLable(int a1, int a2, int a3)
{
    m_line192->move(a2, a3);
    m_line196->move(a2, a3);
    m_line200->move(a2, m_line192->height() + a3);
    for (int i = 0; i < 7; i++) {
        if (a1 == i) {
            m_line204[i]->hide();
            vlmSetFont(m_tab164[i], true);
        } else {
            m_line204[i]->show();
            vlmSetFont(m_tab164[i], false);
        }
    }
}

/* @0x498b98 */
void vlmSetItemPhysic::createLabelForCWY()
{
    if (m_label244 != 0) {
        m_label244->show();
        return;
    }
    m_label244 = new QLabel(this);
    int y = 11;
    int dy = 7;
    m_label244->setGeometry(8 * m_i160 + 30, y, 320 - (8 * m_i160 + 30), 120);
    y += 29;
    QLabel* label1 = new QLabel(tr("X:"), m_label244);
    label1->setGeometry(7, y, 7 * m_i160, m_i156);
    label1->setAlignment(AlignRight);
    m_edit592 = new VLMNumLineEdit(m_d2400[0], m_label244);
    m_edit592->setGeometry(label1->width() + 14, y, 80, m_i156);
    QLabel* label2 = new QLabel(tr("(\xc3\xd7)"), m_label244);   /* (米) */
    label2->setGeometry(m_edit592->x() + m_edit592->width() + 7, y, 4 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label3 = new QLabel(tr("Y:"), m_label244);
    label3->setGeometry(7, y, 7 * m_i160, m_i156);
    label3->setAlignment(AlignRight);
    m_edit596 = new VLMNumLineEdit(m_d2400[1], m_label244);
    m_edit596->setGeometry(label3->width() + 14, y, 80, m_i156);
    QLabel* label4 = new QLabel(tr("(\xc3\xd7)"), m_label244);   /* (米) */
    label4->setGeometry(m_edit592->x() + m_edit592->width() + 7, y, 4 * m_i160, m_i156);
    m_label244->show();
}

/* @0x4992c0 */
void vlmSetItemPhysic::createLeftTab()
{
    m_line192 = new vlmLineLabel(1, m_i156 + 5, this);
    m_line196 = new vlmLineLabel(9 * m_i160, 1, this);
    m_line200 = new vlmLineLabel(9 * m_i160, 1, this);
    for (int i = 0; i < 7; i++)
        m_line204[i] = new vlmLineLabel(1, m_i156 + 5, this);
    m_line232 = new vlmLineLabel(320 - 9 * m_i160, 1, this);
    for (int i = 0; i < 7; i++)
        m_line204[i]->move(m_line196->width() + 9, i * (m_i156 + 5) + 10);
    m_line232->move(m_line196->width() + 9, 9);
    for (int i = 0; i < 7; i++)
        m_tab164[i] = 0;
    int y = 10;
    switch (m_type260) {
    case THING_OBJ:
        m_tab164[0] = new vlmTabLabelItem(tr("\xbb\xf9\xb1\xbe\xca\xf4\xd0\xd4"), 8 * m_i160, m_i156, 0, 12, this);   /* 基本属性 */
        m_tab164[0]->move(10, y);
        connect(m_tab164[0], SIGNAL(labelPlace (int)), this, SLOT(drawRangle(int)));
        y += m_i156 + 5;
        m_tab164[1] = new vlmTabLabelItem(tr("\xb3\xf5\xce\xbb\xd2\xc6"), 8 * m_i160, m_i156, 1, 12, this);   /* 初位移 */
        m_tab164[1]->move(10, y);
        connect(m_tab164[1], SIGNAL(labelPlace (int)), this, SLOT(drawRangle(int)));
        y += m_i156 + 5;
        m_tab164[2] = new vlmTabLabelItem(tr("\xb3\xf5\xcb\xd9\xb6\xc8"), 8 * m_i160, m_i156, 2, 12, this);   /* 初速度 */
        m_tab164[2]->move(10, y);
        connect(m_tab164[2], SIGNAL(labelPlace (int)), this, SLOT(drawRangle(int)));
        y += m_i156 + 5;
        m_tab164[3] = new vlmTabLabelItem(tr("\xc6\xe4\xcb\xfc\xcd\xe2\xc1\xa6\xd7\xf7\xd3\xc3"), 8 * m_i160, m_i156, 3, 12, this);   /* 其它外力作用 */
        m_tab164[3]->move(10, y);
        connect(m_tab164[3], SIGNAL(labelPlace (int)), this, SLOT(drawRangle(int)));
        y += m_i156 + 5;
        m_tab164[4] = new vlmTabLabelItem(tr("\xd4\xa4\xc0\xc0"), 8 * m_i160, m_i156, 4, 12, this);   /* 预览 */
        m_tab164[4]->move(10, y);
        connect(m_tab164[4], SIGNAL(labelPlace (int)), this, SLOT(drawRangle(int)));
        break;
    case THING_HUAKUAI:
    case THING_PINGBAN:
    case THING_XIEMIAN:
        m_tab164[0] = new vlmTabLabelItem(tr("\xbb\xf9\xb1\xbe\xca\xf4\xd0\xd4"), 8 * m_i160, m_i156, 0, 12, this);   /* 基本属性 */
        m_tab164[0]->move(10, y);
        connect(m_tab164[0], SIGNAL(labelPlace (int)), this, SLOT(drawRangleHK(int)));
        y += m_i156 + 5;
        if (m_type260 == THING_HUAKUAI)
            m_tab164[1] = new vlmTabLabelItem(tr("\xbb\xac\xbf\xe9\xca\xf4\xd0\xd4"), 8 * m_i160, m_i156, 1, 12, this);   /* 滑块属性 */
        else if (m_type260 == THING_PINGBAN)
            m_tab164[1] = new vlmTabLabelItem(tr("\xc6\xbd\xb0\xe5\xca\xf4\xd0\xd4"), 8 * m_i160, m_i156, 1, 12, this);   /* 平板属性 */
        else if (m_type260 == THING_XIEMIAN)
        m_tab164[1] = new vlmTabLabelItem(tr("\xd0\xb1\xc3\xe6\xca\xf4\xd0\xd4"), 8 * m_i160, m_i156, 1, 12, this);   /* 斜面属性 */
        m_tab164[1]->move(10, y);
        connect(m_tab164[1], SIGNAL(labelPlace (int)), this, SLOT(drawRangleHK(int)));
        y += m_i156 + 5;
        m_tab164[2] = new vlmTabLabelItem(tr("\xb3\xf5\xce\xbb\xd2\xc6"), 8 * m_i160, m_i156, 2, 12, this);   /* 初位移 */
        m_tab164[2]->move(10, y);
        connect(m_tab164[2], SIGNAL(labelPlace (int)), this, SLOT(drawRangleHK(int)));
        y += m_i156 + 5;
        m_tab164[3] = new vlmTabLabelItem(tr("\xb3\xf5\xcb\xd9\xb6\xc8"), 8 * m_i160, m_i156, 3, 12, this);   /* 初速度 */
        m_tab164[3]->move(10, y);
        connect(m_tab164[3], SIGNAL(labelPlace (int)), this, SLOT(drawRangleHK(int)));
        y += m_i156 + 5;
        m_tab164[4] = new vlmTabLabelItem(tr("\xc6\xe4\xcb\xfc\xcd\xe2\xc1\xa6\xd7\xf7\xd3\xc3"), 8 * m_i160, m_i156, 4, 12, this);   /* 其它外力作用 */
        m_tab164[4]->move(10, y);
        connect(m_tab164[4], SIGNAL(labelPlace (int)), this, SLOT(drawRangleHK(int)));
        break;
    }
}

/* @0x49aa5c */
vlmSetItemPhysic::~vlmSetItemPhysic()
{
}

/* @0x49b504 */
void vlmSetItemPhysic::setR(const QString& a1)
{
    bool ok = true;
    aaaa.d288 = m_edit272->text().toDouble(&ok);
    if (!ok || aaaa.d288 < 0)
        aaaa.d288 = 0;
    if (aaaa.d288 / ENLARGE > 100)
        aaaa.d288 = ENLARGE * 100;
    m_edit272->setText(QString::number(aaaa.d288));
    s_obj[PHY_NO].d288 = aaaa.d288;
    s_obj[PHY_NO].i356 = (int)(aaaa.d288 / ENLARGE + 0.5);
    if (s_obj[PHY_NO].i356 < 3)
        s_obj[PHY_NO].i356 = 3;
    drawPic();
}

/* @0x49b834 */
void vlmSetItemPhysic::createLabelForJBSX()
{
    if (m_label236 != 0) {
        m_label236->show();
        return;
    }
    m_qcolor284 = QColor(100, 100, 100);
    if (m_type260 == 1) {
        m_i300 = s_obj[PHY_NO].i384;
        m_s304 = s_obj[PHY_NO].s484;
        m_b308 = 0;
    }
    m_label236 = new QLabel(this);
    int y = 11;
    int dy = 7;
    m_label236->setGeometry(8 * m_i160 + 30, y, 320 - (8 * m_i160 + 30), 150);
    y += 4;
    QLabel* label1 = new QLabel(tr("\xc3\xfb\xb3\xc6:"), m_label236);   /* 名称: */
    label1->setGeometry(7, y, 6 * m_i160, m_i156);
    label1->setAlignment(AlignRight);
    m_edit264 = new QLineEdit(pIdName, m_label236);
    m_edit264->setGeometry(label1->width() + 14, y, 80, m_i156 + 3);
    m_edit264->setDefInputMethods(31, 8);
    y += m_i156 + dy;
    QLabel* label2 = new QLabel(tr("\xd6\xca\xc1\xbf M:"), m_label236);   /* 质量 M: */
    label2->setGeometry(7, y, 6 * m_i160, m_i156);
    label2->setAlignment(AlignRight);
    m_edit268 = new VLMNumLineEdit(m_d2320[0], m_label236);
    m_edit268->setGeometry(label2->width() + 14, y, 80, m_i156 + 1);
    QLabel* label3 = new QLabel(tr("(\xc7\xa7\xbf\xcb)"), m_label236);   /* (千克) */
    label3->setGeometry(m_edit268->x() + m_edit268->width() + 7, y, 4 * m_i160, m_i156);
    if (m_type260 == THING_OBJ || m_type260 == THING_HUAKUAI) {
        y += m_i156 + dy;
        if (m_type260 == 1) {
            QLabel* label4 = new QLabel(tr("\xb0\xeb\xbe\xb6 R:"), m_label236);   /* 半径 R: */
            label4->setGeometry(7, y, 6 * m_i160, m_i156);
            label4->setAlignment(AlignRight);
            m_edit272 = new VLMNumLineEdit(m_d2320[1], m_label236);
            m_edit272->setGeometry(label4->width() + 14, y, 80, m_i156 + 1);
            QLabel* label5 = new QLabel(tr("(\xc3\xd7)"), m_label236);   /* (米) */
            label5->setGeometry(m_edit272->x() + m_edit272->width() + 7, y, 4 * m_i160, m_i156);
            connect(m_edit272, SIGNAL(textChanged ( const QString & )), this, SLOT(setR(const QString &)));
            setR(m_edit272->text());
        }
        y += m_i156 + dy;
        QLabel* label6 = new QLabel(tr("\xb5\xe7\xc1\xbf Q:"), m_label236);   /* 电量 Q: */
        label6->setGeometry(7, y, 6 * m_i160, m_i156);
        label6->setAlignment(AlignRight);
        m_edit276 = new VLMNumLineEdit(m_d2320[2], m_label236);
        m_edit276->setGeometry(label6->width() + 14, y, 80, m_i156 + 1);
        QLabel* label7 = new QLabel(tr("(\xbf\xe2\xc2\xd8)"), m_label236);   /* (库仑) */
        label7->setGeometry(m_edit276->x() + m_edit276->width() + 7, y, 4 * m_i160, m_i156);
        y += m_i156 + dy;
        QLabel* label8 = new QLabel(tr("\xb5\xaf\xd0\xd4\xcf\xb5\xca\xfd:"), m_label236);   /* 弹性系数: */
        label8->setGeometry(7, y, 6 * m_i160, m_i156);
        label8->setAlignment(AlignRight);
        m_edit280 = new VLMNumLineEdit(m_d2320[3], m_label236);
        m_edit280->setGeometry(label8->width() + 14, y, 80, m_i156 + 1);
    }
    m_label236->show();
}

/* @0x49c7ec */
void vlmSetItemPhysic::createDianHe()
{
    QLabel* label1 = new QLabel(tr("\xc3\xfb\xb3\xc6:"), this);   /* 名称: */
    int y = 10;
    int dy = 3;
    label1->setGeometry(3, y, 8 * m_i160, m_i156);
    m_edit264 = new QLineEdit(pIdName, this);
    m_edit264->setGeometry(label1->x() + label1->width(), y, 80, m_i156 + 3);
    m_edit264->setDefInputMethods(31, 8);
    y += m_i156 + 5 * dy;
    QLabel* label2 = new QLabel(tr("\xce\xbb\xd6\xc3\xd7\xf8\xb1\xea:"), this);   /* 位置坐标: */
    label2->setGeometry(3, y, 8 * m_i160, m_i156);
    int x = label2->x() + label2->width() - 10;
    y += m_i156 + dy;
    QLabel* label3 = new QLabel(tr("X:"), this);
    label3->setGeometry(x, y, 2 * m_i160, m_i156);
    m_edit592 = new VLMNumLineEdit(m_d2320[0], this);
    m_edit592->setGeometry(label3->x() + label3->width(), y, 80, m_i156);
    QLabel* label4 = new QLabel(tr("(\xc3\xd7)"), this);   /* (米) */
    label4->setGeometry(m_edit592->x() + m_edit592->width() + 3, y, 4 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label5 = new QLabel(tr("Y:"), this);
    label5->setGeometry(x, y, 2 * m_i160, m_i156);
    m_edit596 = new VLMNumLineEdit(m_d2320[1], this);
    m_edit596->setGeometry(label5->x() + label5->width(), y, 80, m_i156);
    QLabel* label6 = new QLabel(tr("(\xc3\xd7)"), this);   /* (米) */
    label6->setGeometry(m_edit596->x() + m_edit596->width() + 3, y, 4 * m_i160, m_i156);
    y += m_i156 + 3 * dy;
    if (m_type260 == THING_EE)
        label6 = new QLabel(tr("\xb5\xe7\xc1\xbf Q:"), this);   /* 电量 Q: */
    else if (m_type260 == THING_MM)
        label6 = new QLabel(tr("\xd6\xca\xc1\xbf M:"), this);   /* 质量 M: */
    label6->setGeometry(3, y, 6 * m_i160, m_i156);
    m_edit1152 = new VLMNumLineEdit(m_d2320[2], this);
    m_edit1152->setGeometry(label6->x() + label6->width(), y, 80, m_i156);
    if (m_type260 == THING_EE)
        label6 = new QLabel(tr("(\xbf\xe2\xc2\xd8)"), this);   /* (库仑) */
    else if (m_type260 == THING_MM)
        label6 = new QLabel(tr("\xc7\xa7\xbf\xcb"), this);   /* 千克 */
    label6->setGeometry(m_edit1152->x() + m_edit1152->width() + 3, y, 4 * m_i160, m_i156);
}

/* @0x49d614 */
void vlmSetItemPhysic::createLabelForHK()
{
    if (m_label240 != 0) {
        m_label240->show();
        return;
    }
    m_label240 = new QLabel(this);
    m_label240->setGeometry(8 * m_i160 + 30, 10, 320 - (8 * m_i160 + 30), 120);
    switch (m_type260) {
    case THING_HUAKUAI: {
        int y = 30;
        int dy = 7;
        QLabel* label1 = new QLabel(tr("\xbb\xac\xbf\xe9\xb3\xa4\xb6\xc8:"), m_label240);   /* 滑块长度: */
        label1->setGeometry(7, y, 7 * m_i160, m_i156);
        label1->setAlignment(AlignRight);
        m_edit316 = new VLMNumLineEdit(m_d2640[0], m_label240);
        m_edit316->setGeometry(label1->width() + 14, y, 80, m_i156);
        QLabel* label2 = new QLabel(tr("(\xc3\xd7)"), m_label240);   /* (米) */
        label2->setGeometry(m_edit316->x() + m_edit316->width() + 7, y, 4 * m_i160, m_i156);
        y += m_i156 + dy;
        QLabel* label3 = new QLabel(tr("\xbb\xac\xbf\xe9\xbf\xed\xb6\xc8:"), m_label240);   /* 滑块宽度: */
        label3->setGeometry(7, y, 7 * m_i160, m_i156);
        label3->setAlignment(AlignRight);
        m_edit320 = new VLMNumLineEdit(m_d2640[1], m_label240);
        m_edit320->setGeometry(label3->width() + 14, y, 80, m_i156);
        QLabel* label4 = new QLabel(tr("(\xc3\xd7)"), m_label240);   /* (米) */
        label4->setGeometry(m_edit320->x() + m_edit320->width() + 7, y, 4 * m_i160, m_i156);
        y += m_i156 + 3 * dy;
        m_check324 = new vlmCheckBox(12, tr("\xb9\xcc\xb6\xa8\xd4\xda\xb6\xd4\xcf\xf3\xc9\xcf"), m_label240);   /* 固定在对象上 */
        m_check324->setGeometry(14, y, 9 * m_i160, m_i156);
        m_check324->setChecked(aaaa.i92 % 2);
        if (s_obj[aaaa.i72].i0 == 4)
            m_check324->hide();
        break;
    }
    case THING_PINGBAN: {
        int y = 10;
        int dy = 3;
        QLabel* label1 = new QLabel(tr("\xc6\xbd\xb0\xe5\xb3\xa4\xb6\xc8:"), m_label240);   /* 平板长度: */
        label1->setGeometry(3, y, 7 * m_i160, m_i156);
        m_edit316 = new VLMNumLineEdit(m_d2640[0], m_label240);
        m_edit316->setGeometry(label1->width() + 6, y, 80, m_i156);
        QLabel* label2 = new QLabel(tr("(\xc3\xd7)"), m_label240);   /* (米) */
        label2->setGeometry(m_edit316->x() + m_edit316->width() + 3, y, 4 * m_i160, m_i156);
        y += m_i156 + dy;
        QLabel* label3 = new QLabel(tr("\xc6\xbd\xb0\xe5\xbf\xed\xb6\xc8:"), m_label240);   /* 平板宽度: */
        label3->setGeometry(3, y, 7 * m_i160, m_i156);
        m_edit320 = new VLMNumLineEdit(m_d2640[1], m_label240);
        m_edit320->setGeometry(label3->width() + 6, y, 80, m_i156);
        QLabel* label4 = new QLabel(tr("(\xc3\xd7)"), m_label240);   /* (米) */
        label4->setGeometry(m_edit320->x() + m_edit320->width() + 3, y, 4 * m_i160, m_i156);
        y += m_i156 + dy;
        QLabel* label5 = new QLabel(tr("\xc6\xbd\xb0\xe5\xd3\xeb\xb5\xd8\xc3\xe6\xb5\xc4\xc4\xa6\xb2\xc1\xcf\xb5\xca\xfd:"), m_label240);   /* 平板与地面的摩擦系数: */
        label5->setGeometry(3, y, 14 * m_i160, m_i156);
        y += m_i156 + dy;
        m_edit328 = new VLMNumLineEdit(m_d2640[2], m_label240);
        m_edit328->setGeometry(m_edit320->x(), y, 80, m_i156);
        y += m_i156 + dy;
        QLabel* label6 = new QLabel(tr("\xc6\xbd\xb0\xe5\xd3\xeb\xbb\xac\xbf\xe9\xbc\xe4\xb5\xc4\xc4\xa6\xb2\xc1\xcf\xb5\xca\xfd:"), m_label240);   /* 平板与滑块间的摩擦系数: */
        label6->setGeometry(3, y, 16 * m_i160, m_i156);
        y += m_i156 + dy;
        m_edit332 = new VLMNumLineEdit(m_d2640[3], m_label240);
        m_edit332->setGeometry(m_edit320->x(), y, 80, m_i156);
        break;
    }
    case THING_XIEMIAN: {
        int y = 0;
        int dy = 2;
        m_radio336 = new QRadioButton(tr("\xd7\xf3\xb1\xdf"), m_label240);   /* 左边 */
        m_radio336->setGeometry(2, y, 5 * m_i160, m_i156);
        m_radio340 = new QRadioButton(tr("\xd3\xd2\xb1\xdf"), m_label240);   /* 右边 */
        m_radio340->setGeometry(m_radio336->x() + m_radio336->width() + 2, y, 5 * m_i160, m_i156);
        m_group348.insert(m_radio336);
        m_group348.insert(m_radio340);
        m_group348.setButton(aaaa.i76);
        y += m_i156 + dy;
        QLabel* label1 = new QLabel(tr("\xd0\xb1\xc3\xe6\xb8\xdf\xb6\xc8:"), m_label240);   /* 斜面高度: */
        label1->setGeometry(2, y, 7 * m_i160, m_i156);
        m_edit320 = new VLMNumLineEdit(m_d2640[0], m_label240);
        m_edit320->setGeometry(label1->width() + 4, y, 80, m_i156);
        QLabel* label2 = new QLabel(tr("(\xc3\xd7)"), m_label240);   /* (米) */
        label2->setGeometry(m_edit320->x() + m_edit320->width() + 2, y, 4 * m_i160, m_i156);
        y += m_i156 + dy;
        QLabel* label3 = new QLabel(tr("\xc7\xe3\xd0\xb1\xbd\xc7\xb6\xc8:"), m_label240);   /* 倾斜角度: */
        label3->setGeometry(2, y, 7 * m_i160, m_i156);
        m_edit344 = new VLMNumLineEdit(m_d2640[1], m_label240);
        m_edit344->setGeometry(label3->width() + 4, y, 80, m_i156);
        QLabel* label4 = new QLabel(tr("(\xb6\xc8)"), m_label240);   /* (度) */
        label4->setGeometry(m_edit344->x() + m_edit344->width() + 2, y, 7 * m_i160, m_i156);
        y += m_i156 + dy;
        QLabel* label5 = new QLabel(tr("\xd0\xb1\xc3\xe6\xd3\xeb\xb5\xd8\xc3\xe6\xb5\xc4\xc4\xa6\xb2\xc1\xcf\xb5\xca\xfd:"), m_label240);   /* 斜面与地面的摩擦系数: */
        label5->setGeometry(2, y, 14 * m_i160, m_i156);
        y += m_i156 + dy;
        m_edit328 = new VLMNumLineEdit(m_d2640[2], m_label240);
        m_edit328->setGeometry(m_edit320->x(), y, 80, m_i156);
        y += m_i156 + dy;
        QLabel* label6 = new QLabel(tr("\xd0\xb1\xc3\xe6\xd3\xeb\xbb\xac\xbf\xe9\xbc\xe4\xb5\xc4\xc4\xa6\xb2\xc1\xcf\xb5\xca\xfd:"), m_label240);   /* 斜面与滑块间的摩擦系数: */
        label6->setGeometry(2, y, 16 * m_i160, m_i156);
        y += m_i156 + dy;
        m_edit332 = new VLMNumLineEdit(m_d2640[3], m_label240);
        m_edit332->setGeometry(m_edit320->x(), y, 80, m_i156);
        break;
    }
    }
    m_label240->show();
}

/* @0x49f3fc */
void vlmSetItemPhysic::crateFuZhuDian()
{
    QLabel* label1 = new QLabel(tr("\xc3\xfb\xb3\xc6:"), this);   /* 名称: */
    int y = 10;
    int dy = 14;
    label1->setGeometry(10, y, 4 * m_i160, m_i156);
    m_edit264 = new QLineEdit(pIdName, this);
    m_edit264->setGeometry(label1->x() + label1->width(), y, 80, m_i156 + 3);
    m_edit264->setDefInputMethods(31, 8);
    QLabel* label2 = new QLabel(tr("\xb6\xaf\xcc\xac\xcf\xd4\xca\xbe:"), this);   /* 动态显示: */
    label2->setGeometry(4 * m_i160 + 106, y, 7 * m_i160, m_i156);
    m_edit2268 = new QLineEdit(m_s2316, this);
    m_edit2268->setGeometry(label2->x() + label2->width() - 6, y, 96, m_i156 + 3);
    m_edit2268->setDefInputMethods(31, 8);
    y += m_i156 + dy;
    QLabel* label3 = new QLabel(tr("\xce\xbb\xd6\xc3\xd7\xf8\xb1\xea:"), this);   /* 位置坐标: */
    label3->setGeometry(10, y, 5 * m_i160, m_i156);
    QLabel* label4 = new QLabel(tr("X:"), this);
    label4->setAlignment(AlignRight);
    label4->setGeometry(5 * m_i160 + 10, y, 3 * m_i160, m_i156);
    m_edit2216 = new VLMNumLineEdit(m_d2320[0], this);
    m_edit2216->setGeometry(label4->x() + label4->width(), y, 80, m_i156);
    QLabel* label5 = new QLabel(tr("\xb1\xe4\xc1\xbf:"), this);   /* 变量: */
    label5->setAlignment(AlignRight);
    label5->setGeometry(m_edit2216->x() + m_edit2216->width(), y, 4 * m_i160, m_i156);
    m_edit2260 = new QLineEdit(m_s2308, this);
    m_edit2260->setGeometry(label5->x() + label5->width(), y, 96, m_i156);
    m_edit2260->setDefInputMethods(19, 1);
    y += m_i156 + dy / 2;
    QLabel* label6 = new QLabel(tr("Y:"), this);
    label6->setAlignment(AlignRight);
    label6->setGeometry(5 * m_i160 + 10, y, 3 * m_i160, m_i156);
    m_edit2224 = new VLMNumLineEdit(m_d2320[1], this);
    m_edit2224->setGeometry(label6->x() + label6->width(), y, 80, m_i156);
    QLabel* label7 = new QLabel(tr("\xb1\xe4\xc1\xbf:"), this);   /* 变量: */
    label7->setAlignment(AlignRight);
    label7->setGeometry(m_edit2216->x() + m_edit2216->width(), y, 4 * m_i160, m_i156);
    m_edit2264 = new QLineEdit(m_s2312, this);
    m_edit2264->setGeometry(label7->x() + label7->width(), y, 96, m_i156);
    m_edit2264->setDefInputMethods(19, 1);
    y += m_i156 + dy;
    QLabel* label8 = new QLabel(tr("\xb8\xa8\xd6\xfa\xb5\xe3\xd1\xd5\xc9\xab:"), this);   /* 辅助点颜色: */
    label8->setGeometry(10, y, 7 * m_i160, m_i156);
    m_color2272 = new vlColorLabel(m_qcolor2284, this);
    m_color2272->setGeometry(label8->x() + label8->width(), y, 4 * m_i160, m_i156);
    connect(m_color2272, SIGNAL(retrnColor(QColor)), this, SLOT(retrnColor(QColor)));
    m_check2276 = new vlmCheckBox(12, tr("\xcf\xd4\xca\xbe\xb9\xec\xbc\xa3"), this);   /* 显示轨迹 */
    m_check2276->setGeometry(m_color2272->x() + m_color2272->width() + 60, y, 8 * m_i160, m_i156);
}

/* @0x4a03a8 */
void vlmSetItemPhysic::crateDingZi()
{
    QLabel* label1 = new QLabel(tr("\xc3\xfb\xb3\xc6:"), this);   /* 名称: */
    int y = 10;
    int dy = 4;
    label1->setGeometry(30, y, 4 * m_i160, m_i156);
    m_edit264 = new QLineEdit(pIdName, this);
    m_edit264->setGeometry(label1->x() + label1->width(), y, 80, m_i156 + 3);
    m_edit264->setDefInputMethods(31, 8);
    y += m_i156 + 3 * dy;
    QLabel* label2 = new QLabel(tr("\xce\xbb\xd6\xc3\xd7\xf8\xb1\xea:"), this);   /* 位置坐标: */
    label2->setGeometry(30, y, 8 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label3 = new QLabel(tr("X:"), this);
    label3->setAlignment(AlignRight);
    label3->setGeometry(30, y, 4 * m_i160, m_i156);
    m_edit2216 = new VLMNumLineEdit(m_d2320[0], this);
    m_edit2216->setGeometry(label3->x() + label3->width(), y, 80, m_i156);
    QLabel* label4 = new QLabel(tr("(\xc3\xd7)"), this);   /* (米) */
    label4->setAlignment(AlignRight);
    label4->setGeometry(m_edit2216->x() + m_edit2216->width(), y, 3 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label5 = new QLabel(tr("Y:"), this);
    label5->setAlignment(AlignRight);
    label5->setGeometry(30, y, 4 * m_i160, m_i156);
    m_edit2224 = new VLMNumLineEdit(m_d2320[1], this);
    m_edit2224->setGeometry(label5->x() + label5->width(), y, 80, m_i156);
    QLabel* label6 = new QLabel(tr("(\xc3\xd7)"), this);   /* (米) */
    label6->setAlignment(AlignRight);
    label6->setGeometry(m_edit2224->x() + m_edit2224->width(), y, 3 * m_i160, m_i156);
}

/* @0x4a0d4c */
void vlmSetItemPhysic::crateYuanHuGuiDao()
{
    QLabel* label1 = new QLabel(tr("\xc3\xfb\xb3\xc6:"), this);   /* 名称: */
    int y = 10;
    int dy = 4;
    label1->setGeometry(3, y, 4 * m_i160, m_i156);
    m_edit264 = new QLineEdit(pIdName, this);
    m_edit264->setGeometry(label1->x() + label1->width(), y, 60, m_i156 + 3);
    m_edit264->setDefInputMethods(31, 8);
    y += m_i156 + 3 * dy;
    QLabel* label2 = new QLabel(tr("\xd6\xd0\xd0\xc4\xd7\xf8\xb1\xea:"), this);   /* 中心坐标: */
    label2->setGeometry(3, y, 8 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label3 = new QLabel(tr("X:"), this);
    label3->setAlignment(AlignRight);
    label3->setGeometry(3, y, 4 * m_i160, m_i156);
    m_edit2216 = new VLMNumLineEdit(m_d2320[0], this);
    m_edit2216->setGeometry(label3->x() + label3->width(), y, 60, m_i156);
    QLabel* label4 = new QLabel(tr("(\xc3\xd7)"), this);   /* (米) */
    label4->setAlignment(AlignRight);
    label4->setGeometry(m_edit2216->x() + m_edit2216->width(), y, 3 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label5 = new QLabel(tr("Y:"), this);
    label5->setAlignment(AlignRight);
    label5->setGeometry(3, y, 4 * m_i160, m_i156);
    m_edit2224 = new VLMNumLineEdit(m_d2320[1], this);
    m_edit2224->setGeometry(label5->x() + label5->width(), y, 60, m_i156);
    QLabel* label6 = new QLabel(tr("(\xc3\xd7)"), this);   /* (米) */
    label6->setAlignment(AlignRight);
    label6->setGeometry(m_edit2224->x() + m_edit2224->width(), y, 3 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label7 = new QLabel(tr("\xb0\xeb\xbe\xb6:"), this);   /* 半径: */
    label7->setAlignment(AlignRight);
    label7->setGeometry(3, y, 4 * m_i160, m_i156);
    m_edit2248 = new VLMNumLineEdit(m_d2320[4], this);
    m_edit2248->setGeometry(label7->x() + label7->width(), y, 60, m_i156);
    QLabel* label8 = new QLabel(tr("(\xc3\xd7)"), this);   /* (米) */
    label8->setAlignment(AlignRight);
    label8->setGeometry(m_edit2248->x() + m_edit2248->width(), y, 3 * m_i160, m_i156);
    y = 10;
    QLabel* label9 = new QLabel(tr("\xc4\xa6\xb2\xc1\xcf\xb5\xca\xfd:"), this);   /* 摩擦系数: */
    label9->setAlignment(AlignRight);
    label9->setGeometry(160, y, 7 * m_i160, m_i156);
    m_edit2240 = new VLMNumLineEdit(m_d2320[5], this);
    m_edit2240->setGeometry(label9->x() + label9->width(), y, 60, m_i156);
    y += m_i156 + dy;
    QLabel* label10 = new QLabel(tr("\xbe\xb2\xc4\xa6\xb2\xc1\xcf\xb5\xca\xfd:"), this);   /* 静摩擦系数: */
    label10->setAlignment(AlignRight);
    label10->setGeometry(160, y, 7 * m_i160, m_i156);
    m_edit2244 = new VLMNumLineEdit(m_d2320[6], this);
    m_edit2244->setGeometry(label10->x() + label10->width(), y, 60, m_i156);
    y += m_i156 + 3 * dy;
    QLabel* label11 = new QLabel(tr("\xc6\xf0\xca\xbc\xbd\xc7:"), this);   /* 起始角: */
    label11->setGeometry(160, y, 6 * m_i160, m_i156);
    m_edit2252 = new VLMNumLineEdit(m_d2320[2], this);
    m_edit2252->setGeometry(label11->x() + label11->width(), y, 60, m_i156);
    QLabel* label12 = new QLabel(tr("(\xb6\xc8)"), this);   /* (度) */
    label12->setAlignment(AlignRight);
    label12->setGeometry(m_edit2252->x() + m_edit2252->width(), y, 3 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label13 = new QLabel(tr("\xd6\xd5\xd6\xb9\xbd\xc7:"), this);   /* 终止角: */
    label13->setGeometry(160, y, 6 * m_i160, m_i156);
    m_edit2256 = new VLMNumLineEdit(m_d2320[3], this);
    m_edit2256->setGeometry(label13->x() + label13->width(), y, 60, m_i156);
    QLabel* label14 = new QLabel(tr("(\xb6\xc8)"), this);   /* (度) */
    label14->setAlignment(AlignRight);
    label14->setGeometry(m_edit2256->x() + m_edit2256->width(), y, 3 * m_i160, m_i156);
}

/* @0x4a2394 */
void vlmSetItemPhysic::crateZhiXianGuiDao()
{
    QLabel* label1 = new QLabel(tr("\xc3\xfb\xb3\xc6:"), this);   /* 名称: */
    int y = 10;
    int dy = 4;
    label1->setGeometry(3, y, 4 * m_i160, m_i156);
    m_edit264 = new QLineEdit(pIdName, this);
    m_edit264->setGeometry(label1->x() + label1->width(), y, 80, m_i156 + 3);
    m_edit264->setDefInputMethods(31, 8);
    y += m_i156 + dy;
    QRadioButton* radio2 = new QRadioButton(tr("\xd6\xb1\xbd\xc7\xd7\xf8\xb1\xea\xb7\xbd\xca\xbd"), this);   /* 直角坐标方式 */
    radio2->setGeometry(3, y, 10 * m_i160, m_i156);
    m_group1972.insert(radio2);
    y += m_i156 + dy;
    QRadioButton* radio3 = new QRadioButton(tr("\xbc\xab\xd7\xf8\xb1\xea\xb7\xbd\xca\xbd"), this);   /* 极坐标方式 */
    radio3->setGeometry(3, y, 10 * m_i160, m_i156);
    m_group1972.insert(radio3);
    y += m_i156 + dy;
    QLabel* label4 = new QLabel(tr("\xb6\xcb\xb5\xe3[1]\xd7\xf8\xb1\xea:"), this);   /* 端点[1]坐标: */
    label4->setGeometry(3, y, 8 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label5 = new QLabel(tr("X:"), this);
    label5->setAlignment(AlignRight);
    label5->setGeometry(3, y, 3 * m_i160, m_i156);
    m_edit2216 = new VLMNumLineEdit(m_d2320[0], this);
    m_edit2216->setGeometry(label5->x() + label5->width(), y, 80, m_i156);
    QLabel* label6 = new QLabel(tr("(\xc3\xd7)"), this);   /* (米) */
    label6->setAlignment(AlignRight);
    label6->setGeometry(m_edit2216->x() + m_edit2216->width(), y, 3 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label7 = new QLabel(tr("Y:"), this);
    label7->setAlignment(AlignRight);
    label7->setGeometry(3, y, 3 * m_i160, m_i156);
    m_edit2224 = new VLMNumLineEdit(m_d2320[1], this);
    m_edit2224->setGeometry(label7->x() + label7->width(), y, 80, m_i156);
    QLabel* label8 = new QLabel(tr("(\xc3\xd7)"), this);   /* (米) */
    label8->setAlignment(AlignRight);
    label8->setGeometry(m_edit2224->x() + m_edit2224->width(), y, 3 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label9 = new QLabel(tr("\xc4\xa6\xb2\xc1\xcf\xb5\xca\xfd:"), this);   /* 摩擦系数: */
    label9->setGeometry(3, y, 6 * m_i160, m_i156);
    m_edit2240 = new VLMNumLineEdit(m_d2320[2], this);
    m_edit2240->setGeometry(label9->x() + label9->width(), y, 80, m_i156);
    y = 10;
    QLabel* label10 = new QLabel(tr("\xb6\xcb\xb5\xe3[2]\xd7\xf8\xb1\xea:"), this);   /* 端点[2]坐标: */
    label10->setGeometry(160, y, 8 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label11 = new QLabel(tr("X:"), this);
    label11->setAlignment(AlignRight);
    label11->setGeometry(160, y, 3 * m_i160, m_i156);
    m_edit2220 = new VLMNumLineEdit(m_d2320[6], this);
    m_edit2220->setGeometry(label11->x() + label11->width(), y, 80, m_i156);
    QLabel* label12 = new QLabel(tr("(\xc3\xd7)"), this);   /* (米) */
    label12->setAlignment(AlignRight);
    label12->setGeometry(m_edit2220->x() + m_edit2220->width(), y, 3 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label13 = new QLabel(tr("Y:"), this);
    label13->setAlignment(AlignRight);
    label13->setGeometry(160, y, 3 * m_i160, m_i156);
    m_edit2228 = new VLMNumLineEdit(m_d2320[7], this);
    m_edit2228->setGeometry(label13->x() + label13->width(), y, 80, m_i156);
    QLabel* label14 = new QLabel(tr("(\xc3\xd7)"), this);   /* (米) */
    label14->setAlignment(AlignRight);
    label14->setGeometry(m_edit2228->x() + m_edit2228->width(), y, 3 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label15 = new QLabel(tr("\xb3\xa4\xb6\xc8:"), this);   /* 长度: */
    label15->setAlignment(AlignRight);
    label15->setGeometry(160, y, 3 * m_i160, m_i156);
    m_edit2232 = new VLMNumLineEdit(m_d2320[8], this);
    m_edit2232->setGeometry(label15->x() + label15->width(), y, 80, m_i156);
    QLabel* label16 = new QLabel(tr("(\xc3\xd7)"), this);   /* (米) */
    label16->setAlignment(AlignRight);
    label16->setGeometry(m_edit2232->x() + m_edit2232->width(), y, 3 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label17 = new QLabel(tr("\xbd\xc7\xb6\xc8:"), this);   /* 角度: */
    label17->setAlignment(AlignRight);
    label17->setGeometry(160, y, 3 * m_i160, m_i156);
    m_edit2236 = new VLMNumLineEdit(m_d2320[9], this);
    m_edit2236->setGeometry(label17->x() + label17->width(), y, 80, m_i156);
    QLabel* label18 = new QLabel(tr("(\xb6\xc8)"), this);   /* (度) */
    label18->setAlignment(AlignRight);
    label18->setGeometry(m_edit2236->x() + m_edit2236->width(), y, 3 * m_i160, m_i156);
    y += 2 * (m_i156 + dy);
    QLabel* label19 = new QLabel(tr("\xbe\xb2\xc4\xa6\xb2\xc1\xcf\xb5\xca\xfd:"), this);   /* 静摩擦系数: */
    label19->setGeometry(160, y, 6 * m_i160, m_i156);
    m_edit2244 = new VLMNumLineEdit(m_d2320[3], this);
    m_edit2244->setGeometry(label19->x() + label19->width(), y, 80, m_i156);
    connect(&m_group1972, SIGNAL(released (int)), this, SLOT(ZhiXianGuiDaoZuoBiaoFangShi(int)));
    m_group1972.setButton(0);
    ZhiXianGuiDaoZuoBiaoFangShi(0);
}

/* @0x4a410c */
void vlmSetItemPhysic::crateLianJieXiSheng()
{
    QLabel* label1 = new QLabel(tr("\xc3\xfb\xb3\xc6:"), this);   /* 名称: */
    int y = 10;
    int dy = 8;
    label1->setGeometry(3, y, 4 * m_i160, m_i156);
    m_edit264 = new QLineEdit(pIdName, this);
    m_edit264->setGeometry(label1->x() + label1->width(), y, 80, m_i156 + 3);
    m_edit264->setDefInputMethods(31, 8);
    y += m_i156 + dy;
    QLabel* label2 = new QLabel(tr("\xc1\xac\xbd\xd3:"), this);   /* 连接: */
    label2->setGeometry(3, y, 4 * m_i160, m_i156);
    m_label1964 = new QLabel(m_s2308, this);
    m_label1964->setGeometry(m_edit264->x(), y, 8 * m_i160, m_i156);
    y += m_i156 + dy / 2;
    m_label1968 = new QLabel(m_s2312, this);
    m_label1968->setGeometry(m_edit264->x(), y, 8 * m_i160, m_i156);
}

/* @0x4a4574 */
void vlmSetItemPhysic::crateXuanGuaXiSheng()
{
    QLabel* label1 = new QLabel(tr("\xc3\xfb\xb3\xc6:"), this);   /* 名称: */
    int y = 10;
    int dy = 4;
    label1->setGeometry(3, y, 4 * m_i160, m_i156);
    m_edit264 = new QLineEdit(pIdName, this);
    m_edit264->setGeometry(label1->x() + label1->width(), y, 80, m_i156 + 3);
    m_edit264->setDefInputMethods(31, 8);
    y += m_i156 + 2 * dy;
    QLabel* label2 = new QLabel(tr("\xd0\xfc\xb9\xd2:"), this);   /* 悬挂: */
    label2->setGeometry(3, y, 4 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label3 = new QLabel(tr("\xb9\xcc\xb6\xa8\xb6\xcb\xd7\xf8\xb1\xea:"), this);   /* 固定端坐标: */
    label3->setGeometry(3, y, 10 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label4 = new QLabel(tr("X:"), this);
    label4->setAlignment(AlignRight);
    label4->setGeometry(3, y, 5 * m_i160, m_i156);
    m_edit1164 = new VLMNumLineEdit(m_d2320[0], this);
    m_edit1164->setGeometry(label4->x() + label4->width(), y, 80, m_i156);
    QLabel* label5 = new QLabel(tr("(\xc3\xd7)"), this);   /* (米) */
    label5->setAlignment(AlignRight);
    label5->setGeometry(m_edit1164->x() + m_edit1164->width(), y, 3 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label6 = new QLabel(tr("Y:"), this);
    label6->setAlignment(AlignRight);
    label6->setGeometry(3, y, 5 * m_i160, m_i156);
    m_edit1168 = new VLMNumLineEdit(m_d2320[1], this);
    m_edit1168->setGeometry(label6->x() + label6->width(), y, 80, m_i156);
    QLabel* label7 = new QLabel(tr("(\xc3\xd7)"), this);   /* (米) */
    label7->setAlignment(AlignRight);
    label7->setGeometry(m_edit1168->x() + m_edit1168->width(), y, 3 * m_i160, m_i156);
    y += m_i156 + 2 * dy;
    QLabel* label8 = new QLabel(tr("\xb3\xa4\xb6\xc8:"), this);   /* 长度: */
    label8->setAlignment(AlignRight);
    label8->setGeometry(3, y, 5 * m_i160, m_i156);
    m_edit316 = new VLMNumLineEdit(m_d2320[2], this);
    m_edit316->setGeometry(label8->x() + label8->width(), y, 80, m_i156);
    QLabel* label9 = new QLabel(tr("(\xc3\xd7)"), this);   /* (米) */
    label9->setAlignment(AlignRight);
    label9->setGeometry(m_edit316->x() + m_edit316->width(), y, 3 * m_i160, m_i156);
}

/* @0x4a5364 */
void vlmSetItemPhysic::crateLianJieTanHuang()
{
    QLabel* label1 = new QLabel(tr("\xc3\xfb\xb3\xc6:"), this);   /* 名称: */
    int y = 10;
    int dy = 4;
    label1->setGeometry(3, y, 4 * m_i160, m_i156);
    m_edit264 = new QLineEdit(pIdName, this);
    m_edit264->setGeometry(label1->x() + label1->width(), y, 80, m_i156 + 3);
    m_edit264->setDefInputMethods(31, 8);
    y += m_i156 + 2 * dy;
    QLabel* label2 = new QLabel(tr("\xc1\xac\xbd\xd3\xd6\xca\xb5\xe3\xb5\xc4\xc3\xfb\xb3\xc6:"), this);   /* 连接质点的名称: */
    label2->setGeometry(3, y, 10 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label3 = new QLabel(tr("\xd6\xca\xb5\xe3""1:"), this);   /* 质点1: */
    label3->setGeometry(23, y, 4 * m_i160, m_i156);
    m_combo1956 = new QComboBox(this);
    m_combo1956->setGeometry(label3->x() + label3->width(), y, 8 * m_i160, m_i156 + 3);
    initComBox(m_combo1956);
    m_combo1956->setCurrentItem((int)(m_d2320[0]));
    y += m_i156 + dy;
    QLabel* label4 = new QLabel(tr("\xd6\xca\xb5\xe3""2:"), this);   /* 质点2: */
    label4->setGeometry(23, y, 4 * m_i160, m_i156);
    m_combo1960 = new QComboBox(this);
    m_combo1960->setGeometry(label4->x() + label4->width(), y, 8 * m_i160, m_i156 + 3);
    initComBox(m_combo1960);
    m_combo1960->setCurrentItem((int)(m_d2320[1]));
    y += m_i156 + 2 * dy;
    QLabel* label5 = new QLabel(tr("\xd7\xf7\xd3\xc3\xc0\xe0\xd0\xcd:"), this);   /* 作用类型: */
    label5->setAlignment(AlignRight);
    label5->setGeometry(3, y, 6 * m_i160, m_i156);
    QRadioButton* radio6 = new QRadioButton(tr("\xcb\xab\xb7\xbd\xcf\xf2\xd7\xf7\xd3\xc3"), this);   /* 双方向作用 */
    radio6->setGeometry(label5->x() + label5->width(), y, 8 * m_i160, m_i156);
    m_group1712.insert(radio6);
    QRadioButton* radio7 = new QRadioButton(tr("\xc0\xad\xc9\xec\xca\xb1\xd7\xf7\xd3\xc3"), this);   /* 拉伸时作用 */
    radio7->setGeometry(160, y, 8 * m_i160, m_i156);
    m_group1712.insert(radio7);
    y += m_i156 + dy;
    QRadioButton* radio8 = new QRadioButton(tr("\xd1\xb9\xcb\xf5\xca\xb1\xd7\xf7\xd3\xc3"), this);   /* 压缩时作用 */
    radio8->setGeometry(label5->x() + label5->width(), y, 8 * m_i160, m_i156);
    m_group1712.insert(radio8);
    m_group1712.setButton((int)(m_d2320[4]));
    y = 10;
    QLabel* label9 = new QLabel(tr("\xbe\xf3\xc7\xbf\xcf\xb5\xca\xfd:"), this);   /* 倔强系数: */
    label9->setAlignment(AlignRight);
    label9->setGeometry(160, y, 6 * m_i160, m_i156);
    m_edit1700 = new VLMNumLineEdit(m_d2320[3], this);
    m_edit1700->setGeometry(label9->x() + label9->width() + 5, y, 26, m_i156);
    QLabel* label10 = new QLabel(tr("(\xc5\xa3/\xc3\xd7)"), this);   /* (牛/米) */
    label10->setAlignment(AlignRight);
    label10->setGeometry(m_edit1700->x() + m_edit1700->width() + 5, y, 4 * m_i160, m_i156);
    y += m_i156 + 3 * dy;
    QLabel* label11 = new QLabel(tr("\xb5\xaf\xbb\xc9\xd4\xad\xb3\xa4:"), this);   /* 弹簧原长: */
    label11->setAlignment(AlignRight);
    label11->setGeometry(160, y, 6 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label12 = new QLabel(tr("L:"), this);
    label12->setAlignment(AlignRight);
    label12->setGeometry(160, y, 3 * m_i160, m_i156);
    m_edit1708 = new VLMNumLineEdit(m_d2320[2], this);
    m_edit1708->setGeometry(label12->x() + label12->width() + 5, y, 80, m_i156);
    QLabel* label13 = new QLabel(tr("(\xc3\xd7)"), this);   /* (米) */
    label13->setAlignment(AlignRight);
    label13->setGeometry(m_edit1708->x() + m_edit1708->width() + 5, y, 3 * m_i160, m_i156);
}

/* @0x4a67c0 */
void vlmSetItemPhysic::crateXuanGuaTanHuang()
{
    QLabel* label1 = new QLabel(tr("\xc3\xfb\xb3\xc6:"), this);   /* 名称: */
    int y = 10;
    int dy = 4;
    label1->setGeometry(3, y, 4 * m_i160, m_i156);
    m_edit264 = new QLineEdit(pIdName, this);
    m_edit264->setGeometry(label1->x() + label1->width(), y, 80, m_i156 + 3);
    m_edit264->setDefInputMethods(31, 8);
    y += m_i156 + dy;
    QLabel* label2 = new QLabel(tr("\xd0\xfc\xb9\xd2\xb5\xc4\xd6\xca\xb5\xe3\xc3\xfb\xb3\xc6:"), this);   /* 悬挂的质点名称: */
    label2->setGeometry(3, y, 10 * m_i160, m_i156);
    y += m_i156 + dy;
    m_combo1704 = new QComboBox(this);
    m_combo1704->setGeometry(23, y, 8 * m_i160, m_i156 + 3);
    initComBox(m_combo1704);
    m_combo1704->setCurrentItem((int)(m_d2320[5]));
    y += m_i156 + dy;
    QLabel* label3 = new QLabel(tr("\xb9\xcc\xb6\xa8\xb6\xcb\xd7\xf8\xb1\xea:"), this);   /* 固定端坐标: */
    label3->setGeometry(3, y, 10 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label4 = new QLabel(tr("X:"), this);
    label4->setAlignment(AlignRight);
    label4->setGeometry(3, y, 5 * m_i160, m_i156);
    m_edit1164 = new VLMNumLineEdit(m_d2320[0], this);
    m_edit1164->setGeometry(label4->x() + label4->width(), y, 80, m_i156);
    QLabel* label5 = new QLabel(tr("(\xc3\xd7)"), this);   /* (米) */
    label5->setAlignment(AlignRight);
    label5->setGeometry(m_edit1164->x() + m_edit1164->width(), y, 3 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label6 = new QLabel(tr("Y:"), this);
    label6->setAlignment(AlignRight);
    label6->setGeometry(3, y, 5 * m_i160, m_i156);
    m_edit1168 = new VLMNumLineEdit(m_d2320[1], this);
    m_edit1168->setGeometry(label6->x() + label6->width(), y, 80, m_i156);
    QLabel* label7 = new QLabel(tr("(\xc3\xd7)"), this);   /* (米) */
    label7->setAlignment(AlignRight);
    label7->setGeometry(m_edit1168->x() + m_edit1168->width(), y, 3 * m_i160, m_i156);
    y = 10;
    QLabel* label8 = new QLabel(tr("\xbe\xf3\xc7\xbf\xcf\xb5\xca\xfd:"), this);   /* 倔强系数: */
    label8->setAlignment(AlignRight);
    label8->setGeometry(160, y, 6 * m_i160, m_i156);
    m_edit1700 = new VLMNumLineEdit(m_d2320[3], this);
    m_edit1700->setGeometry(label8->x() + label8->width() + 5, y, 26, m_i156);
    QLabel* label9 = new QLabel(tr("(\xc5\xa3/\xc3\xd7)"), this);   /* (牛/米) */
    label9->setAlignment(AlignRight);
    label9->setGeometry(m_edit1700->x() + m_edit1700->width() + 5, y, 4 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label10 = new QLabel(tr("\xb5\xaf\xbb\xc9\xd4\xad\xb3\xa4:"), this);   /* 弹簧原长: */
    label10->setAlignment(AlignRight);
    label10->setGeometry(160, y, 6 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label11 = new QLabel(tr("L:"), this);
    label11->setAlignment(AlignRight);
    label11->setGeometry(160, y, 3 * m_i160, m_i156);
    m_edit1708 = new VLMNumLineEdit(m_d2320[2], this);
    m_edit1708->setGeometry(label11->x() + label11->width() + 5, y, 80, m_i156);
    QLabel* label12 = new QLabel(tr("(\xc3\xd7)"), this);   /* (米) */
    label12->setAlignment(AlignRight);
    label12->setGeometry(m_edit1708->x() + m_edit1708->width() + 5, y, 3 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label13 = new QLabel(tr("\xd7\xf7\xd3\xc3\xc0\xe0\xd0\xcd:"), this);   /* 作用类型: */
    label13->setAlignment(AlignRight);
    label13->setGeometry(160, y, 6 * m_i160, m_i156);
    y += m_i156 + dy;
    QRadioButton* radio14 = new QRadioButton(tr("\xcb\xab\xb7\xbd\xcf\xf2\xd7\xf7\xd3\xc3"), this);   /* 双方向作用 */
    radio14->setGeometry(label13->x() + label13->width() / 2, y, 8 * m_i160, m_i156);
    m_group1712.insert(radio14);
    y += m_i156 + dy;
    QRadioButton* radio15 = new QRadioButton(tr("\xc0\xad\xc9\xec\xca\xb1\xd7\xf7\xd3\xc3"), this);   /* 拉伸时作用 */
    radio15->setGeometry(label13->x() + label13->width() / 2, y, 8 * m_i160, m_i156);
    m_group1712.insert(radio15);
    y += m_i156 + dy;
    QRadioButton* radio16 = new QRadioButton(tr("\xd1\xb9\xcb\xf5\xca\xb1\xd7\xf7\xd3\xc3"), this);   /* 压缩时作用 */
    radio16->setGeometry(label13->x() + label13->width() / 2, y, 8 * m_i160, m_i156);
    m_group1712.insert(radio16);
    m_group1712.setButton((int)(m_d2320[4]));
}

/* @0x4a8088 */
void vlmSetItemPhysic::setRangeRect(int y, int dy, int x, double a4, double a5, double a6, double a7, QWidget* a8)
{
    y += m_i156 + dy;
    QLabel* label1 = new QLabel(tr("\xc9\xcf\xb1\xdf\xbd\xe7:"), a8);   /* 上边界: */
    label1->setAlignment(AlignRight);
    label1->setGeometry(x, y, 5 * m_i160, m_i156);
    m_edit1164 = new VLMNumLineEdit(a4, a8);
    m_edit1164->setGeometry(label1->x() + label1->width(), y, 60, m_i156);
    QLabel* label2 = new QLabel(tr("(\xc3\xd7)"), a8);   /* (米) */
    label2->setAlignment(AlignRight);
    label2->setGeometry(m_edit1164->x() + m_edit1164->width(), y, 3 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label3 = new QLabel(tr("\xcf\xc2\xb1\xdf\xbd\xe7:"), a8);   /* 下边界: */
    label3->setAlignment(AlignRight);
    label3->setGeometry(x, y, 5 * m_i160, m_i156);
    m_edit1168 = new VLMNumLineEdit(a5, a8);
    m_edit1168->setGeometry(label3->x() + label3->width(), y, 60, m_i156);
    QLabel* label4 = new QLabel(tr("(\xc3\xd7)"), a8);   /* (米) */
    label4->setAlignment(AlignRight);
    label4->setGeometry(m_edit1168->x() + m_edit1168->width(), y, 3 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label5 = new QLabel(tr("\xd7\xf3\xb1\xdf\xbd\xe7:"), a8);   /* 左边界: */
    label5->setAlignment(AlignRight);
    label5->setGeometry(x, y, 5 * m_i160, m_i156);
    m_edit1172 = new VLMNumLineEdit(a6, a8);
    m_edit1172->setGeometry(label5->x() + label5->width(), y, 60, m_i156);
    QLabel* label6 = new QLabel(tr("(\xc3\xd7)"), a8);   /* (米) */
    label6->setAlignment(AlignRight);
    label6->setGeometry(m_edit1172->x() + m_edit1172->width(), y, 3 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label7 = new QLabel(tr("\xd3\xd2\xb1\xdf\xbd\xe7:"), a8);   /* 右边界: */
    label7->setAlignment(AlignRight);
    label7->setGeometry(x, y, 5 * m_i160, m_i156);
    m_edit1176 = new VLMNumLineEdit(a7, a8);
    m_edit1176->setGeometry(label7->x() + label7->width(), y, 60, m_i156);
    QLabel* label8 = new QLabel(tr("(\xc3\xd7)"), a8);   /* (米) */
    label8->setAlignment(AlignRight);
    label8->setGeometry(m_edit1176->x() + m_edit1176->width(), y, 3 * m_i160, m_i156);
}

/* @0x4a8d98 */
void vlmSetItemPhysic::crateJieZhi()
{
    QLabel* label1 = new QLabel(tr("\xc3\xfb\xb3\xc6:"), this);   /* 名称: */
    int y = 10;
    int dy = 4;
    label1->setGeometry(3, y, 4 * m_i160, m_i156);
    m_edit264 = new QLineEdit(pIdName, this);
    m_edit264->setGeometry(label1->x() + label1->width(), y, 80, m_i156 + 3);
    m_edit264->setDefInputMethods(31, 8);
    y += m_i156 + 2 * dy;
    QLabel* label2 = new QLabel(tr("\xbc\xc6\xcb\xe3\xb7\xbd\xb7\xa8\xd1\xa1\xd4\xf1:"), this);   /* 计算方法选择: */
    label2->setGeometry(3, y, 8 * m_i160, m_i156);
    y += m_i156 + dy;
    QRadioButton* radio3 = new QRadioButton(tr("\xc1\xa6\xa3\xbdN\xa1\xc1\xcb\xd9\xb6\xc8"), this);   /* 力＝N×速度 */
    radio3->setGeometry(5, y, 9 * m_i160, m_i156);
    m_group1452.insert(radio3);
    QLabel* label4 = new QLabel(tr("K"), this);
    label4->setGeometry(9 * m_i160 + 3, y - m_i156 / 2, m_i160, m_i156);
    y += m_i156 + dy;
    QRadioButton* radio5 = new QRadioButton(tr("\xc1\xa6\xa3\xbdN\xa1\xc1\xd6\xca\xc1\xbf\xa1\xc1\xcb\xd9\xb6\xc8"), this);   /* 力＝N×质量×速度 */
    radio5->setGeometry(5, y, 12 * m_i160, m_i156);
    m_group1452.insert(radio5);
    QLabel* label6 = new QLabel(tr("K"), this);
    label6->setGeometry(12 * m_i160 + 3, y - m_i156 / 2, m_i160, m_i156);
    y += m_i156 + dy;
    QRadioButton* radio7 = new QRadioButton(tr("\xc1\xa6\xa3\xbdN\xa1\xc1\xcc\xe5\xbb\xfd\xa1\xc1\xcb\xd9\xb6\xc8"), this);   /* 力＝N×体积×速度 */
    radio7->setGeometry(5, y, 12 * m_i160, m_i156);
    m_group1452.insert(radio7);
    QLabel* label8 = new QLabel(tr("K"), this);
    label8->setGeometry(12 * m_i160 + 3, y - m_i156 / 2, m_i160, m_i156);
    m_group1452.setButton((int)(m_d2320[6]));
    y += m_i156 + 2 * dy;
    QLabel* label9 = new QLabel(tr("\xcf\xe0\xb9\xd8\xcf\xb5\xca\xfd  N:"), this);   /* 相关系数  N: */
    label9->setGeometry(3, y, 8 * m_i160, m_i156);
    m_edit1696 = new VLMNumLineEdit(m_d2320[4], this);
    m_edit1696->setGeometry(label9->x() + label9->width(), y, 40, m_i156);
    QLabel* label10 = new QLabel(tr("    K:"), this);
    label10->setGeometry(m_edit1696->x() + m_edit1696->width(), y, 4 * m_i160, m_i156);
    m_edit1700 = new VLMNumLineEdit(m_d2320[5], this);
    m_edit1700->setGeometry(label10->x() + label10->width(), y, 40, m_i156);
    y = 10;
    QLabel* label11 = new QLabel(tr("\xd7\xe8\xc4\xe1\xbd\xe9\xd6\xca\xc7\xf8\xd3\xf2:"), this);   /* 阻尼介质区域: */
    label11->setGeometry(160, y, 10 * m_i160, m_i156);
    setRangeRect(10, 4, 160, m_d2320[0], m_d2320[1], m_d2320[2], m_d2320[3], this);
}

/* @0x4a9da0 */
void vlmSetItemPhysic::setRotundity(int y, int dy, int x, double a4, double a5, double a6, QWidget* a7)
{
    QLabel* label1 = new QLabel(tr("\xd6\xd0\xd0\xc4\xd7\xf8\xb1\xea:"), a7);   /* 中心坐标: */
    label1->setGeometry(x, y, 6 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label2 = new QLabel(tr("X:"), a7);
    label2->setAlignment(AlignRight);
    label2->setGeometry(x, y, 5 * m_i160, m_i156);
    m_edit1440 = new VLMNumLineEdit(a4, a7);
    m_edit1440->setGeometry(label2->x() + label2->width(), y, 60, m_i156);
    QLabel* label3 = new QLabel(tr("(\xc3\xd7)"), a7);   /* (米) */
    label3->setAlignment(AlignRight);
    label3->setGeometry(m_edit1440->x() + m_edit1440->width(), y, 3 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label4 = new QLabel(tr("Y:"), a7);
    label4->setAlignment(AlignRight);
    label4->setGeometry(x, y, 5 * m_i160, m_i156);
    m_edit1444 = new VLMNumLineEdit(a5, a7);
    m_edit1444->setGeometry(label4->x() + label4->width(), y, 60, m_i156);
    QLabel* label5 = new QLabel(tr("(\xc3\xd7)"), a7);   /* (米) */
    label5->setAlignment(AlignRight);
    label5->setGeometry(m_edit1444->x() + m_edit1444->width(), y, 3 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label6 = new QLabel(tr("\xb0\xeb\xbe\xb6:"), a7);   /* 半径: */
    label6->setAlignment(AlignRight);
    label6->setGeometry(x, y, 5 * m_i160, m_i156);
    m_edit2248 = new VLMNumLineEdit(a6, a7);
    m_edit2248->setGeometry(label6->x() + label6->width(), y, 60, m_i156);
    QLabel* label7 = new QLabel(tr("(\xc3\xd7)"), a7);   /* (米) */
    label7->setAlignment(AlignRight);
    label7->setGeometry(m_edit2248->x() + m_edit2248->width(), y, 3 * m_i160, m_i156);
}

/* @0x4aa8c8 */
void vlmSetItemPhysic::crateChiChang()
{
    QLabel* label1 = new QLabel(tr("\xc3\xfb\xb3\xc6:"), this);   /* 名称: */
    int y = 10;
    int dy = 6;
    label1->setGeometry(3, y, 4 * m_i160, m_i156);
    m_edit264 = new QLineEdit(pIdName, this);
    m_edit264->setGeometry(label1->x() + label1->width(), y, 60, m_i156 + 3);
    m_edit264->setDefInputMethods(31, 8);
    y += m_i156 + dy;
    QLabel* label2 = new QLabel(tr("\xb4\xc5\xb8\xd0\xd3\xa6\xc7\xbf\xb6\xc8:"), this);   /* 磁感应强度: */
    label2->setGeometry(3, y, 8 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label3 = new QLabel(tr("B:"), this);
    label3->setGeometry(3, y, 2 * m_i160, m_i156);
    m_edit1180 = new VLMNumLineEdit(m_d2320[4], this);
    m_edit1180->setGeometry(label3->x() + label3->width(), y, 60, m_i156);
    QLabel* label4 = new QLabel(tr("(\xcc\xd8\xcb\xb9\xc0\xad)"), this);   /* (特斯拉) */
    label4->setGeometry(m_edit1180->x() + m_edit1180->width() + 3, y, 5 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label5 = new QLabel(tr("\xb4\xc5\xb3\xa1\xb7\xbd\xcf\xf2:"), this);   /* 磁场方向: */
    label5->setGeometry(3, y, 8 * m_i160, m_i156);
    y += m_i156 + dy;
    QRadioButton* radio6 = new QRadioButton(tr("\xb4\xb9\xd6\xb1\xcf\xf2\xcd\xe2"), this);   /* 垂直向外 */
    radio6->setGeometry(53, y, 8 * m_i160, m_i156);
    m_group1184.insert(radio6);
    y += m_i156 + dy;
    QRadioButton* radio7 = new QRadioButton(tr("\xb4\xb9\xd6\xb1\xcf\xf2\xc4\xda"), this);   /* 垂直向内 */
    radio7->setGeometry(53, y, 8 * m_i160, m_i156);
    m_group1184.insert(radio7);
    m_group1184.setButton((int)(m_d2320[5]));
    y = 5;
    QLabel* label8 = new QLabel(tr("\xb4\xc5\xb3\xa1\xc7\xf8\xd3\xf2:"), this);   /* 磁场区域: */
    label8->setGeometry(160, y, 6 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label9 = new QLabel(this);
    label9->setGeometry(160, y, 160, 115);
    m_tabs1428 = new QTabWidget(label9);
    m_tabs1428->setFixedSize(label9->width() - 10, label9->height());
    m_box1432 = new QVBox(m_tabs1428, 0, 0, 1);
    m_tabs1428->addTab(m_box1432, tr("\xbe\xd8\xd0\xce"));   /* 矩形 */
    connect(m_tabs1428, SIGNAL(currentChanged ( QWidget * )), this, SLOT(getWidgetId(QWidget *)));
    QLabel* label10 = new QLabel(m_box1432);
    label10->setGeometry(0, 0, m_tabs1428->width(), m_tabs1428->height());
    setRangeRect(-m_i156, 4, 0, m_d2320[0], m_d2320[1], m_d2320[2], m_d2320[3], label10);
    m_box1436 = new QVBox(m_tabs1428, 0, 0, 1);
    m_tabs1428->addTab(m_box1436, tr("\xd4\xb2\xd0\xce"));   /* 圆形 */
    QLabel* label11 = new QLabel(m_box1436);
    label11->setGeometry(0, 0, m_tabs1428->width(), m_tabs1428->height());
    setRotundity(0, 4, 0, m_d2320[6], m_d2320[7], m_d2320[8], label11);
    m_tabs1428->setCurrentPage((int)(m_d2320[9]));
    getTabId((int)(m_d2320[9]));
}

/* @0x4ab988 */
void vlmSetItemPhysic::crateDianChang()
{
    QLabel* label1 = new QLabel(tr("\xc3\xfb\xb3\xc6:"), this);   /* 名称: */
    int y = 10;
    int dy = 20;
    label1->setGeometry(3, y, 4 * m_i160, m_i156);
    m_edit264 = new QLineEdit(pIdName, this);
    m_edit264->setGeometry(label1->x() + label1->width(), y, 60, m_i156 + 3);
    m_edit264->setDefInputMethods(31, 8);
    y += m_i156 + dy;
    QLabel* label2 = new QLabel(tr("\xb5\xe7\xb3\xa1\xc7\xbf\xb6\xc8:"), this);   /* 电场强度: */
    label2->setGeometry(3, y, 8 * m_i160, m_i156);
    y += m_i156 + dy / 2;
    QLabel* label3 = new QLabel(tr("E:"), this);
    label3->setGeometry(3, y, 2 * m_i160, m_i156);
    m_edit1156 = new VLMNumLineEdit(m_d2320[4], this);
    m_edit1156->setGeometry(label3->x() + label3->width(), y, 60, m_i156);
    QLabel* label4 = new QLabel(tr("(\xc5\xa3/\xbf\xe2)"), this);   /* (牛/库) */
    label4->setGeometry(m_edit1156->x() + m_edit1156->width() + 3, y, 4 * m_i160, m_i156);
    y += m_i156 + dy;
    QLabel* label5 = new QLabel(tr("\xb5\xe7\xb3\xa1\xb7\xbd\xcf\xf2:"), this);   /* 电场方向: */
    label5->setGeometry(3, y, 6 * m_i160, m_i156);
    m_edit1160 = new VLMNumLineEdit(m_d2320[5], this);
    m_edit1160->setGeometry(label5->x() + label5->width(), y, 60, m_i156);
    QLabel* label6 = new QLabel(tr("(\xb6\xc8)"), this);   /* (度) */
    label6->setGeometry(m_edit1160->x() + m_edit1160->width() + 3, y, 2 * m_i160, m_i156);
    y = 10;
    QLabel* label7 = new QLabel(tr("\xb5\xe7\xb3\xa1\xc7\xf8\xd3\xf2:"), this);   /* 电场区域: */
    label7->setAlignment(AlignRight);
    label7->setGeometry(160, y, 6 * m_i160, m_i156);
    setRangeRect(10, 10, 160, m_d2320[0], m_d2320[1], m_d2320[2], m_d2320[3], this);
}

/* @0x4ac478 */
void vlmSetItemPhysic::createOneWidget()
{
    switch (m_type260) {
    case 5: case 6:
        createDianHe();
        break;
    case 7:
        crateDianChang();
        break;
    case 8:
        crateChiChang();
        break;
    case 9:
        crateJieZhi();
        break;
    case 10:
        crateXuanGuaTanHuang();
        break;
    case 11:
        crateLianJieTanHuang();
        break;
    case 12: case 14:
        crateXuanGuaXiSheng();
        break;
    case 13: case 15:
        crateLianJieXiSheng();
        break;
    case 16:
        crateZhiXianGuiDao();
        break;
    case 17:
        crateYuanHuGuiDao();
        break;
    case 18: case 19:
        crateDingZi();
        break;
    case 20:
        crateFuZhuDian();
        break;
    }
}

/* @0x4ac588 */
void vlmSetItemPhysic::createData_zhixianguidao()
{
    pIdName = TB_name[PHY_NO];
    old_name = TB_name[PHY_NO];
    m_d2320[0] = TB[PHY_NO][5];
    m_d2320[1] = TB[PHY_NO][6];
    m_d2320[2] = TB[PHY_NO][9];
    m_d2320[3] = TB[PHY_NO][10];
    m_d2320[4] = TB[PHY_NO][5];
    m_d2320[5] = TB[PHY_NO][6];
    m_d2320[6] = TB[PHY_NO][7];
    m_d2320[7] = TB[PHY_NO][8];
    double dx = TB[PHY_NO][7] - TB[PHY_NO][5];
    double dy = TB[PHY_NO][8] - TB[PHY_NO][6];
    double l = sqrt(dx * dx + dy * dy);
    double a;
    if (dx == 0) {
        if (dy == 0)
            a = 0;
        else if (dy > 0)
            a = 90;
        else
            a = 270;
    } else {
        a = atan(dy / dx) * M_1_PI * 180;
        if (dx < 0)
            a = a + 180;
        if (a < 0)
            a = a + 360;
    }
    m_d2320[8] = 0;
    m_d2320[9] = 0;
    char buf[50];
    gcvt(l, 5, buf);
    m_d2320[8] = QString(buf).toDouble();
    gcvt(a, 5, buf);
    m_d2320[9] = QString(buf).toDouble();
}

/* @0x4ac9f8 */
void vlmSetItemPhysic::createData()
{
    switch (m_type260) {
    case 0:
        break;
    case 1: case 2: case 3: case 4:
        createData_ACTIONLESS();
        break;
    case 5:
        createData_dianhe();
        break;
    case 6:
        createData_yinli();
        break;
    case 7:
        createData_dianchang();
        break;
    case 8:
        createData_cichang();
        break;
    case 9:
        createData_zunijiezhi();
        break;
    case 10:
        createData_xuanguatanhuang();
        break;
    case 11:
        createData_lianjietanhuang();
        break;
    case 12:
        createData_xuanguaxisheng();
        break;
    case 13:
        createData_lianjiexisheng();
        break;
    case 14:
        creareData_xuanguaganggan();
        break;
    case 15:
        createData_lianjieganggan();
        break;
    case 16:
        createData_zhixianguidao();
        break;
    case 17:
        createData_yuanhuguidao();
        break;
    case 18:
        createData_dingzi();
        break;
    case 19:
        createData_hualun();
        break;
    case 20:
        createData_fuzhudian();
        break;
    }
}

/* @0x4acb58 */
int vlmSetItemPhysic::isIsIdName(QLineEdit* a1)
{
    QString s = a1->text();
    if (s.isNull() || s.isEmpty()) {
        NK2MessageBox::warning(this, "", tr("\xb6\xd4\xcf\xf3\xc3\xfb\xb3\xc6\xb2\xbb\xc4\xdc\xce\xaa\xbf\xd5!"));   /* 对象名称不能为空! */
        setFocusProxy(a1);
        return 0;
    }
    return 1;
}

/* @0x4ace70 */
int vlmSetItemPhysic::ifIsZero(VLMNumLineEdit* e, QString text, int key, bool neg, bool zero, bool pos)
{
    double v = e->text().toDouble();
    QMessageBox box(m_s2280, text, QMessageBox::Information, QMessageBox::Yes | QMessageBox::Default, QMessageBox::No | QMessageBox::Escape, 0, this, 0, true, WStyle_DialogBorder);
    box.setTextFormat(RichText);
    box.setButtonText(QMessageBox::Yes, tr("\xca\xc7"));   /* 是 */
    box.setButtonText(QMessageBox::No, tr("\xb7\xf1"));   /* 否 */
    if ((!neg && v < 0) || (!zero && v == 0) || (!pos && v > 0)) {
        if (box.exec() == QMessageBox::No) {
            setFocusProxy(e);
            return 0;
        }
    }
    return 1;
}

/* @0x4ad2c4 */
int vlmSetItemPhysic::isIsIdName(QLineEdit* a1, QString a2)
{
    QString s = a1->text();
    if (!isIsIdName(a1))
        return 0;
    if (creat_key == 0) {
        if (sub_struct_name_to_index(s) != -1 && pIdName != a2) {
            NK2MessageBox::warning(this, "", tr("\xc4\xfa\xca\xe4\xc8\xeb\xb5\xc4\xb6\xd4\xcf\xf3\xc3\xfb\xb3\xc6\xd3\xeb\xd2\xd1\xd3\xd0\xb5\xc4\xb6\xd4\xcf\xf3\xc3\xfb\xb3\xc6\xd6\xd8\xb8\xb4\xa3\xac\xc7\xeb\xd6\xd8\xd0\xc2\xca\xe4\xc8\xeb!"));   /* 您输入的对象名称与已有的对象名称重复，请重新输入! */
            setFocusProxy(a1);
            return 0;
        }
    } else {
        if (sub_struct_name_to_index(s) != -1 && sub_struct_name_to_index(s) != sub_struct_count - 1) {
            NK2MessageBox::warning(this, "", tr("\xc4\xfa\xca\xe4\xc8\xeb\xb5\xc4\xb6\xd4\xcf\xf3\xc3\xfb\xb3\xc6\xd3\xeb\xd2\xd1\xd3\xd0\xb5\xc4\xb6\xd4\xcf\xf3\xc3\xfb\xb3\xc6\xd6\xd8\xb8\xb4\xa3\xac\xc7\xeb\xd6\xd8\xd0\xc2\xca\xe4\xc8\xeb!"));   /* 您输入的对象名称与已有的对象名称重复，请重新输入! */
            setFocusProxy(a1);
            return 0;
        }
    }
    return 1;
}

/* @0x4ada54 */
int vlmSetItemPhysic::saveData_lianjieganggan()
{
    m_s2280 = tr("\xc1\xac\xbd\xd3\xb8\xd5\xb8\xcb\xc9\xe8\xd6\xc3");   /* 连接刚杆设置 */
    if (!isIsIdName(m_edit264, E_GAN_name[PHY_NO]))
        return 0;
    for (int i = 0; i < 5; i++)
        E_GAN[PHY_NO][i] = m_d2320[i];
    E_GAN[PHY_NO][2] = 1;
    if (s_obj[(int)E_GAN[PHY_NO][0]].d264 < s_obj[(int)E_GAN[PHY_NO][1]].d264)
        E_GAN[PHY_NO][3] = s_obj[(int)E_GAN[PHY_NO][0]].d264 * 100000;
    else
        E_GAN[PHY_NO][3] = s_obj[(int)E_GAN[PHY_NO][1]].d264 * 100000;
    E_GAN[PHY_NO][4] = 0;
    change_name_in_sub_struct(old_name, pIdName);
    E_GAN_name[PHY_NO] = pIdName;
    return 1;
}

/* @0x4adf7c */
int vlmSetItemPhysic::saveData_lianjiexisheng()
{
    m_s2280 = tr("\xc1\xac\xbd\xd3\xcf\xb8\xc9\xfe\xc9\xe8\xd6\xc3");   /* 连接细绳设置 */
    if (!isIsIdName(m_edit264, E_SH_name[PHY_NO]))
        return 0;
    for (int i = 0; i < 5; i++)
        E_SH[PHY_NO][i] = m_d2320[i];
    E_SH[PHY_NO][3] = 1;
    E_SH[PHY_NO][4] = 1;
    change_name_in_sub_struct(old_name, pIdName);
    E_SH_name[PHY_NO] = pIdName;
    return 1;
}

/* @0x4ae3a4 */
int vlmSetItemPhysic::ifValidDouble(VLMNumLineEdit* a1)
{
    bool ok = true;
    a1->text().toDouble(&ok);
    if (!ok) {
        NK2MessageBox::warning(this, "", tr("\xb2\xbb\xca\xc7\xd2\xbb\xb8\xf6\xd3\xd0\xd0\xa7\xb5\xc4\xca\xb5\xca\xfd!"));   /* 不是一个有效的实数! */
        setFocusProxy(a1);
        return 0;
    }
    return 1;
}

/* @0x4ae6d0 */
int vlmSetItemPhysic::saveData_CWY()
{
    if (m_edit592 == 0 || m_edit596 == 0)
        return 1;
    if (!ifValidDouble(m_edit592) || !ifValidDouble(m_edit596))
        return 0;
    aaaa.d232 = m_edit592->text().toDouble();
    aaaa.d240 = m_edit596->text().toDouble();
    s_obj[PHY_NO].d232 = aaaa.d232;
    s_obj[PHY_NO].d240 = aaaa.d240;
    s_obj[PHY_NO].i348 = (int)(CENTRX + aaaa.d232 / ENLARGE + 0.5);
    s_obj[PHY_NO].i352 = (int)(CENTRY - aaaa.d240 / ENLARGE + 0.5);
    return 1;
}

/* @0x4ae9f8 */
int vlmSetItemPhysic::saveData_JBSX()
{
    QString s;
    switch (m_type260) {
    case THING_OBJ:
    case THING_HUAKUAI:
    case THING_PINGBAN:
    case THING_XIEMIAN:
        if (!isIsIdName(m_edit264))
            return 0;
        if (obj_name_to_index(1, pIdName) != -1 && obj_name_to_index(1, pIdName) != PHY_NO) {
            NK2MessageBox::warning(this, "", tr("\xd2\xd1\xbe\xad\xd3\xd0\xcd\xac\xc3\xfb\xb5\xc4\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xa3\xac\xc7\xeb\xca\xe4\xc8\xeb\xc6\xe4\xcb\xfc\xb5\xc4\xc3\xfb\xb3\xc6\xa1\xa3"));   /* 已经有同名的运动对象，请输入其它的名称。 */
            setFocusProxy(m_edit264);
            return 0;
        }
        if (s_obj[PHY_NO].s480 != pIdName)
            chang_du_liang_name(s_obj[PHY_NO].s480, pIdName);
        s_obj[PHY_NO].s480 = pIdName;
        if (!ifValidDouble(m_edit268))
            return 0;
        aaaa.d264 = m_edit268->text().toDouble();
        if (aaaa.d264 <= 0) {
            NK2MessageBox::warning(this, "", tr("\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xb5\xc4\xd6\xca\xc1\xbf\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda\xc1\xe3\xa3\xa1"));   /* 运动对象的质量必须大于零！ */
            setFocusProxy(m_edit268);
            return 0;
        }
        s_obj[PHY_NO].d264 = aaaa.d264;
        if (m_type260 == THING_PINGBAN || m_type260 == THING_XIEMIAN)
            break;
        if (!ifValidDouble(m_edit276))
            return 0;
        aaaa.d224 = m_edit276->text().toDouble();
        s_obj[PHY_NO].d224 = aaaa.d224;
        if (!ifValidDouble(m_edit280))
            return 0;
        aaaa.d128 = m_edit280->text().toDouble();
        if (aaaa.d128 < 0 || aaaa.d128 > 1) {
            NK2MessageBox::warning(this, "", tr("\xb5\xaf\xd0\xd4\xcf\xb5\xca\xfd\xb5\xc4\xb7\xb6\xce\xa7\xca\xc7[0,1]"));   /* 弹性系数的范围是[0,1] */
            setFocusProxy(m_edit280);
            return 0;
        }
        s_obj[PHY_NO].d128 = 1 - aaaa.d128;
        break;
    }
    return 1;
}

/* @0x4af7ac */
int vlmSetItemPhysic::saveData_xuanguaganggan()
{
    m_s2280 = tr("\xd0\xfc\xb9\xd2\xb8\xd5\xb8\xcb\xc9\xe8\xd6\xc3");   /* 悬挂刚杆设置 */
    if (!isIsIdName(m_edit264, GAN_name[PHY_NO]))
        return 0;
    if (!ifValidDouble(m_edit1164) || !ifValidDouble(m_edit1168) || !ifValidDouble(m_edit316))
        return 0;
    m_d2320[0] = m_edit1164->text().toDouble();
    m_d2320[1] = m_edit1168->text().toDouble();
    m_d2320[2] = m_edit316->text().toDouble();
    if (m_d2320[2] <= 0) {
        NK2MessageBox::warning(this, "", tr("\xc9\xfe\xd7\xd3\xb5\xc4\xb3\xa4\xb6\xc8\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda""0"));   /* 绳子的长度必须大于0 */
        setFocusProxy(m_edit316);
        return 0;
    }
    for (int i = 0; i < 6; i++)
        GAN[PHY_NO][i] = m_d2320[i];
    GAN[PHY_NO][3] = 1;
    GAN[PHY_NO][4] = 0;
    change_name_in_sub_struct(old_name, pIdName);
    GAN_name[PHY_NO] = pIdName;
    double a = xy_to_rad(s_obj[(int)GAN[PHY_NO][5]].d232 - GAN[PHY_NO][0], s_obj[(int)GAN[PHY_NO][5]].d240 - GAN[PHY_NO][1]);
    s_obj[(int)GAN[PHY_NO][5]].d232 = GAN[PHY_NO][2] * cos(a) + GAN[PHY_NO][0];
    s_obj[(int)GAN[PHY_NO][5]].d240 = GAN[PHY_NO][2] * sin(a) + GAN[PHY_NO][1];
    set_sh_e_sh();
    return 1;
}

/* @0x4b0104 */
int vlmSetItemPhysic::saveData_xuanguaxisheng()
{
    m_s2280 = tr("\xd0\xfc\xb9\xd2\xcf\xb8\xc9\xfe\xc9\xe8\xd6\xc3");   /* 悬挂细绳设置 */
    if (!isIsIdName(m_edit264, SH_name[PHY_NO]))
        return 0;
    if (!ifValidDouble(m_edit1164) || !ifValidDouble(m_edit1168) || !ifValidDouble(m_edit316))
        return 0;
    m_d2320[0] = m_edit1164->text().toDouble();
    m_d2320[1] = m_edit1168->text().toDouble();
    m_d2320[2] = m_edit316->text().toDouble();
    if (m_d2320[2] <= 0) {
        NK2MessageBox::warning(this, "", tr("\xc9\xfe\xd7\xd3\xb5\xc4\xb3\xa4\xb6\xc8\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda""0"));   /* 绳子的长度必须大于0 */
        setFocusProxy(m_edit316);
        return 0;
    }
    for (int i = 0; i < 6; i++)
        SH[PHY_NO][i] = m_d2320[i];
    SH[PHY_NO][3] = s_obj[(int)SH[PHY_NO][5]].d264 * 100000 / SH[PHY_NO][2];
    SH[PHY_NO][4] = 1;
    change_name_in_sub_struct(old_name, pIdName);
    SH_name[PHY_NO] = pIdName;
    double a = xy_to_rad(s_obj[(int)SH[PHY_NO][5]].d232 - SH[PHY_NO][0], s_obj[(int)SH[PHY_NO][5]].d240 - SH[PHY_NO][1]);
    s_obj[(int)SH[PHY_NO][5]].d232 = SH[PHY_NO][2] * cos(a) + SH[PHY_NO][0];
    s_obj[(int)SH[PHY_NO][5]].d240 = SH[PHY_NO][2] * sin(a) + SH[PHY_NO][1];
    set_sh_e_sh();
    return 1;
}

/* @0x4b0acc */
int vlmSetItemPhysic::saveData_lianjietanhuang()
{
    m_s2280 = tr("\xc1\xac\xbd\xd3\xb5\xaf\xbb\xc9\xc9\xe8\xd6\xc3");   /* 连接弹簧设置 */
    if (!isIsIdName(m_edit264, E_TH_name[PHY_NO]))
        return 0;
    if (!ifValidDouble(m_edit1700) || !ifValidDouble(m_edit1708))
        return 0;
    m_d2320[0] = m_combo1956->currentItem();
    m_d2320[1] = m_combo1960->currentItem();
    m_d2320[3] = m_edit1700->text().toDouble();
    m_d2320[2] = m_edit1708->text().toDouble();
    if (m_d2320[0] == m_d2320[1]) {
        NK2MessageBox::warning(this, "", tr("\xb5\xaf\xbb\xc9\xb5\xc4\xc1\xbd\xb6\xcb\xb2\xbb\xc4\xdc\xc1\xac\xd4\xda\xcd\xac\xd2\xbb\xb8\xf6\xd6\xca\xb5\xe3\xc9\xcf\xa1\xa3"));   /* 弹簧的两端不能连在同一个质点上。 */
        setFocusProxy(m_combo1956);
        return 0;
    }
    if (m_d2320[2] <= 0) {
        NK2MessageBox::warning(this, "", tr("\xb5\xaf\xbb\xc9\xb5\xc4\xd4\xad\xb3\xa4\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda""0"));   /* 弹簧的原长必须大于0 */
        setFocusProxy(m_edit1708);
        return 0;
    }
    if (!ifIsZero(m_edit1700, tr("\xc4\xfa\xc8\xb7\xb6\xa8\xd5\xe2\xb8\xf6\xb5\xaf\xbb\xc9\xb5\xc4\xbe\xf3\xc7\xbf\xcf\xb5\xca\xfd\xd0\xa1\xd3\xda\xbb\xf2\xb5\xc8\xd3\xda 0 \xc2\xf0?"), creat_key, false, false, true))   /* 您确定这个弹簧的倔强系数小于或等于 0 吗? */
        return 0;
    m_d2320[4] = m_group1712.id(m_group1712.selected());
    for (int i = 0; i < 5; i++)
        E_TH[PHY_NO][i] = m_d2320[i];
    change_name_in_sub_struct(old_name, pIdName);
    E_TH_name[PHY_NO] = pIdName;
    return 1;
}

/* @0x4b14bc */
int vlmSetItemPhysic::saveData_xuanguatanhuang()
{
    m_s2280 = tr("\xd0\xfc\xb9\xd2\xb5\xaf\xbb\xc9\xc9\xe8\xd6\xc3");   /* 悬挂弹簧设置 */
    if (!isIsIdName(m_edit264, TH_name[PHY_NO]))
        return 0;
    if (!ifValidDouble(m_edit1164) || !ifValidDouble(m_edit1168) || !ifValidDouble(m_edit1700) ||
        !ifValidDouble(m_edit1708))
        return 0;
    m_d2320[0] = m_edit1164->text().toDouble();
    m_d2320[1] = m_edit1168->text().toDouble();
    m_d2320[3] = m_edit1700->text().toDouble();
    m_d2320[2] = m_edit1708->text().toDouble();
    if (m_d2320[2] <= 0) {
        NK2MessageBox::warning(this, "", tr("\xb5\xaf\xbb\xc9\xb5\xc4\xd4\xad\xb3\xa4\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda""0\xa1\xa3"));   /* 弹簧的原长必须大于0。 */
        setFocusProxy(m_edit1708);
        return 0;
    }
    if (!ifIsZero(m_edit1700, tr("\xc4\xfa\xc8\xb7\xb6\xa8\xd5\xe2\xb8\xf6\xb5\xaf\xbb\xc9\xb5\xc4\xbe\xf3\xc7\xbf\xcf\xb5\xca\xfd\xd0\xa1\xd3\xda\xbb\xf2\xb5\xc8\xd3\xda 0 \xc2\xf0?"), creat_key, false, false, true))   /* 您确定这个弹簧的倔强系数小于或等于 0 吗? */
        return 0;
    m_d2320[4] = m_group1712.id(m_group1712.selected());
    m_d2320[5] = m_combo1704->currentItem();
    for (int i = 0; i < 6; i++)
        TH[PHY_NO][i] = m_d2320[i];
    change_name_in_sub_struct(old_name, pIdName);
    TH_name[PHY_NO] = pIdName;
    return 1;
}

/* @0x4b1e38 */
int vlmSetItemPhysic::saveData_hualun()
{
    m_s2280 = tr("\xbb\xac\xc2\xd6\xc9\xe8\xd6\xc3");   /* 滑轮设置 */
    if (!isIsIdName(m_edit264))
        return 0;
    if (sub_struct_name_to_index(pIdName) != -1 && pIdName != hua_lun[PHY_NO].s28) {
        NK2MessageBox::warning(this, "", tr("\xc4\xfa\xca\xe4\xc8\xeb\xb5\xc4\xb6\xd4\xcf\xf3\xc3\xfb\xb3\xc6\xd3\xeb\xd2\xd4\xd3\xd0\xb5\xc4\xb6\xd4\xcf\xf3\xc3\xfb\xb3\xc6\xd6\xd8\xb8\xb4\xa3\xac\xc7\xeb\xd6\xd8\xd0\xc2\xca\xe4\xc8\xeb\xa1\xa3"));   /* 您输入的对象名称与以有的对象名称重复，请重新输入。 */
        setFocusProxy(m_edit264);
        return 0;
    }
    if (!ifValidDouble(m_edit2216) || !ifValidDouble(m_edit2224))
        return 0;
    hua_lun[PHY_NO].d8 = m_edit2216->text().toDouble();
    hua_lun[PHY_NO].d16 = m_edit2224->text().toDouble();
    hua_lun[PHY_NO].i0 = 1;
    if (hua_lun[PHY_NO].s28 != pIdName)
        change_name_in_sub_struct(hua_lun[PHY_NO].s28, pIdName);
    hua_lun[PHY_NO].s28 = pIdName;
    return 1;
}

/* @0x4b25e4 */
int vlmSetItemPhysic::saveData_dingzi()
{
    m_s2280 = tr("\xb6\xa4\xd7\xd3\xc9\xe8\xd6\xc3");   /* 钉子设置 */
    if (!ifValidDouble(m_edit2216) || !ifValidDouble(m_edit2224))
        return 0;
    if (!isIsIdName(m_edit264))
        return 0;
    if (ding_zi[PHY_NO].s24 != pIdName)
        change_name_in_sub_struct(ding_zi[PHY_NO].s24, pIdName);
    ding_zi[PHY_NO].s24 = pIdName;
    ding_zi[PHY_NO].d8 = m_edit2216->text().toDouble();
    ding_zi[PHY_NO].d16 = m_edit2224->text().toDouble();
    ding_zi[PHY_NO].i0 = 1;
    return 1;
}

/* @0x4b2ab8 */
int vlmSetItemPhysic::saveData_yuanhuguidao()
{
    m_s2280 = tr("\xd4\xb2\xbb\xa1\xb9\xec\xb5\xc0\xc9\xe8\xd6\xc3");   /* 圆弧轨道设置 */
    if (!isIsIdName(m_edit264, CT_name[PHY_NO]))
        return 0;
    if (!ifValidDouble(m_edit2216) || !ifValidDouble(m_edit2224) || !ifValidDouble(m_edit2248) ||
        !ifValidDouble(m_edit2252) || !ifValidDouble(m_edit2256) || !ifValidDouble(m_edit2240) ||
        !ifValidDouble(m_edit2244))
        return 0;
    m_d2320[0] = m_edit2216->text().toDouble();
    m_d2320[1] = m_edit2224->text().toDouble();
    m_d2320[2] = m_edit2252->text().toDouble() * M_PI / 180;
    m_d2320[3] = m_edit2256->text().toDouble() * M_PI / 180;
    m_d2320[4] = m_edit2248->text().toDouble();
    m_d2320[5] = m_edit2240->text().toDouble();
    m_d2320[6] = m_edit2244->text().toDouble();
    if (m_d2320[3] < m_d2320[2]) {
        NK2MessageBox::warning(this, "", tr("\xd6\xd5\xd6\xb9\xbd\xc7\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda\xc6\xf0\xca\xbc\xbd\xc7\xa1\xa3"));   /* 终止角必须大于起始角。 */
        setFocusProxy(m_edit2252);
        return 0;
    }
    if (m_d2320[4] <= 0) {
        NK2MessageBox::warning(this, "", tr("\xd4\xb2\xbb\xa1\xd0\xcd\xb9\xec\xb5\xc0\xb5\xc4\xb0\xeb\xbe\xb6\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda\xc1\xe3\xa1\xa3"));   /* 圆弧型轨道的半径必须大于零。 */
        setFocusProxy(m_edit2248);
        return 0;
    }
    if (m_d2320[2] < -6.283186307179586 || m_d2320[2] > 6.283186307179586) {
        NK2MessageBox::warning(this, "", tr("\xc6\xf0\xca\xbc\xbd\xc7\xb5\xc4\xb7\xb6\xce\xa7\xca\xc7[-360,+360]\xa1\xa3"));   /* 起始角的范围是[-360,+360]。 */
        setFocusProxy(m_edit2252);
        return 0;
    }
    if (m_d2320[3] < -6.283186307179586 || m_d2320[3] > 6.283186307179586) {
        NK2MessageBox::warning(this, "", tr("\xd6\xd5\xd6\xb9\xbd\xc7\xb5\xc4\xb7\xb6\xce\xa7\xca\xc7[-360,+360]\xa1\xa3"));   /* 终止角的范围是[-360,+360]。 */
        setFocusProxy(m_edit2256);
        return 0;
    }
    if (m_d2320[5] < 0) {
        NK2MessageBox::warning(this, "", tr("\xc4\xa6\xb2\xc1\xcf\xb5\xca\xfd\xb2\xbb\xc4\xdc\xd0\xa1\xd3\xda""0"));   /* 摩擦系数不能小于0 */
        setFocusProxy(m_edit2240);
        return 0;
    }
    if (m_d2320[6] < 0) {
        NK2MessageBox::warning(this, "", tr("\xbe\xb2\xc4\xa6\xb2\xc1\xcf\xb5\xca\xfd\xb2\xbb\xc4\xdc\xd0\xa1\xd3\xda""0"));   /* 静摩擦系数不能小于0 */
        setFocusProxy(m_edit2244);
        return 0;
    }
    for (int i = 0; i < 7; i++)
        CT[PHY_NO][i] = m_d2320[i];
    change_name_in_sub_struct(old_name, pIdName);
    CT_name[PHY_NO] = pIdName;
    return 1;
}

/* @0x4b3de0 */
int vlmSetItemPhysic::saveData_zhixianguidao()
{
    m_s2280 = tr("\xd6\xb1\xcf\xdf\xb9\xec\xb5\xc0\xc9\xe8\xd6\xc3");   /* 直线轨道设置 */
    if (!isIsIdName(m_edit264, TB_name[PHY_NO]))
        return 0;
    if (!ifValidDouble(m_edit2216) || !ifValidDouble(m_edit2224))
        return 0;
    double x1, y1, x2, y2;
    if (m_group1972.id(m_group1972.selected()) == 1) {
        if (!ifValidDouble(m_edit2232) || !ifValidDouble(m_edit2236))
            return 0;
        x1 = m_edit2216->text().toDouble();
        y1 = m_edit2224->text().toDouble();
        double l = m_edit2232->text().toDouble();
        double a = m_edit2236->text().toDouble();
        if (l <= 0) {
            NK2MessageBox::warning(this, "", tr("\xb3\xa4\xb6\xc8\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda""0"));   /* 长度必须大于0 */
            setFocusProxy(m_edit2232);
            return 0;
        }
        double dy = sin(a / 180 * M_PI);
        double dx = cos(a / 180 * M_PI);
        char buf[50];
        x2 = x1 + l * dx;
        y2 = y1 + l * dy;
        gcvt(x2, 5, buf);
        m_edit2220->setText(QString(buf));
        gcvt(y2, 5, buf);
        m_edit2228->setText(QString(buf));
        m_group1972.setButton(0);
        ZhiXianGuiDaoZuoBiaoFangShi(0);
    }
    if (!ifValidDouble(m_edit2220) || !ifValidDouble(m_edit2228) || !ifValidDouble(m_edit2240) ||
        !ifValidDouble(m_edit2244))
        return 0;
    double mc = m_edit2240->text().toDouble();
    double jmc = m_edit2244->text().toDouble();
    if (mc < 0) {
        NK2MessageBox::warning(this, "", tr("\xc4\xa6\xb2\xc1\xcf\xb5\xca\xfd\xb2\xbb\xc4\xdc\xd0\xa1\xd3\xda""0"));   /* 摩擦系数不能小于0 */
        setFocusProxy(m_edit2240);
        return 0;
    }
    if (jmc < 0) {
        NK2MessageBox::warning(this, "", tr("\xbe\xb2\xc4\xa6\xb2\xc1\xcf\xb5\xca\xfd\xb2\xbb\xc4\xdc\xd0\xa1\xd3\xda""0"));   /* 静摩擦系数不能小于0 */
        setFocusProxy(m_edit2244);
        return 0;
    }
    x1 = m_edit2216->text().toDouble();
    y1 = m_edit2224->text().toDouble();
    x2 = m_edit2220->text().toDouble();
    y2 = m_edit2228->text().toDouble();
    TB[PHY_NO][5] = x1;
    TB[PHY_NO][6] = y1;
    TB[PHY_NO][7] = x2;
    TB[PHY_NO][8] = y2;
    TB[PHY_NO][9] = mc;
    TB[PHY_NO][10] = jmc;
    double dx = fabs(x1 - x2) < 1e-70 ? 1e-70 : x1 - x2;
    double dy = y1 - y2;
    double k = -dx / (fabs(dy) < 1e-70 ? 1e-70 : dy);
    double a = atan(-1 / k);
    double k1 = dy / dx;
    TB[PHY_NO][0] = 1;
    TB[PHY_NO][1] = k;
    TB[PHY_NO][2] = k * (x1 * k1 - y1);
    TB[PHY_NO][3] = sqrt(k * k + 1);
    TB[PHY_NO][4] = a;
    change_name_in_sub_struct(old_name, pIdName);
    TB_name[PHY_NO] = pIdName;
    return 1;
}

/* @0x4b5120 */
int vlmSetItemPhysic::saveData_zunijiezhi()
{
    m_s2280 = tr("\xd7\xe8\xc4\xe1\xbd\xe9\xd6\xca\xc9\xe8\xd6\xc3");   /* 阻尼介质设置 */
    if (!isIsIdName(m_edit264, ZZ_name[PHY_NO]))
        return 0;
    if (!ifValidDouble(m_edit1164) || !ifValidDouble(m_edit1168) || !ifValidDouble(m_edit1172) ||
        !ifValidDouble(m_edit1176) || !ifValidDouble(m_edit1696) || !ifValidDouble(m_edit1700))
        return 0;
    m_d2320[4] = m_edit1696->text().toDouble();
    qDebug("pDouble[4] == %f", m_d2320[4]);
    qDebug("creat_key == %d", creat_key);
    if (m_d2320[4] <= 0) {
        QMessageBox box(m_s2280, tr("\xc4\xfa\xc8\xb7\xb6\xa8\xd5\xe2\xb8\xf6\xd7\xe8\xc4\xe1\xcf\xb5\xca\xfd'N'\xd0\xa1\xd3\xda\xbb\xf2\xb5\xc8\xd3\xda 0 \xc2\xf0?"), QMessageBox::Information, QMessageBox::Yes | QMessageBox::Default, QMessageBox::No | QMessageBox::Escape, 0, this, 0, true, WStyle_DialogBorder);   /* 您确定这个阻尼系数'N'小于或等于 0 吗? */
        box.setTextFormat(RichText);
        box.setButtonText(QMessageBox::Yes, tr("\xca\xc7"));   /* 是 */
        box.setButtonText(QMessageBox::No, tr("\xb7\xf1"));   /* 否 */
        if (box.exec() == QMessageBox::No) {
            setFocusProxy(m_edit1696);
            return 0;
        }
    }
    m_d2320[3] = m_edit1164->text().toDouble();
    m_d2320[1] = m_edit1168->text().toDouble();
    m_d2320[0] = m_edit1172->text().toDouble();
    m_d2320[2] = m_edit1176->text().toDouble();
    m_d2320[6] = m_group1452.id(m_group1452.selected());
    if (m_d2320[0] > m_d2320[2]) {
        double t = m_d2320[0];
        m_d2320[0] = m_d2320[2];
        m_d2320[2] = t;
    }
    if (m_d2320[1] > m_d2320[3]) {
        double t = m_d2320[1];
        m_d2320[1] = m_d2320[3];
        m_d2320[3] = t;
    }
    m_d2320[5] = m_edit1700->text().toDouble();
    for (int i = 0; i < 7; i++)
        ZZ[PHY_NO][i] = m_d2320[i];
    change_name_in_sub_struct(old_name, pIdName);
    ZZ_name[PHY_NO] = pIdName;
    return 1;
}

/* @0x4b5d0c */
int vlmSetItemPhysic::saveData_cichang()
{
    m_s2280 = tr("\xd4\xc8\xc7\xbf\xb4\xc5\xb3\xa1\xc9\xe8\xd6\xc3");   /* 匀强磁场设置 */
    if (!isIsIdName(m_edit264, BA_name[PHY_NO]))
        return 0;
    double d[6];
    for (int i = 0; i < 6; i++)
        d[i] = 0;
    if (m_tabs1428->currentPageIndex() == 0) {
        if (!ifValidDouble(m_edit1164) || !ifValidDouble(m_edit1168) || !ifValidDouble(m_edit1172) ||
            !ifValidDouble(m_edit1176))
            return 0;
        d[3] = m_edit1164->text().toDouble();
        d[1] = m_edit1168->text().toDouble();
        d[0] = m_edit1172->text().toDouble();
        d[2] = m_edit1176->text().toDouble();
    } else {
        if (!ifValidDouble(m_edit1440) || !ifValidDouble(m_edit1444) || !ifValidDouble(m_edit2248))
            return 0;
        double x = m_edit1440->text().toDouble();
        double y = m_edit1444->text().toDouble();
        double r = m_edit2248->text().toDouble();
        d[0] = x - r;
        d[1] = y + r;
        d[2] = x + r;
        d[3] = y - r;
    }
    if (!ifValidDouble(m_edit1180))
        return 0;
    if (!ifIsZero(m_edit1180, tr("\xc4\xfa\xc8\xb7\xb6\xa8\xd5\xe2\xb8\xf6\xd4\xc8\xc7\xbf\xb4\xc5\xb3\xa1\xb5\xc4\xb4\xc5\xb8\xd0\xd3\xa6\xc7\xbf\xb6\xc8\xce\xaa 0 \xc2\xf0?"), creat_key, false, false, true))   /* 您确定这个匀强磁场的磁感应强度为 0 吗? */
        return 0;
    if (m_edit1180->text().toDouble() < 0) {
        NK2MessageBox::warning(this, "", tr("\xb4\xc5\xb8\xd0\xd3\xa6\xc7\xbf\xb6\xc8\xb2\xbb\xc4\xdc\xce\xaa\xb8\xba\xca\xfd"));   /* 磁感应强度不能为负数 */
        setFocusProxy(m_edit1180);
        return 0;
    }
    d[5] = m_edit1180->text().toDouble();
    if (d[0] > d[2]) {
        double t = d[0];
        d[0] = d[2];
        d[2] = t;
    }
    if (d[1] > d[3]) {
        double t = d[1];
        d[1] = d[3];
        d[3] = t;
    }
    if (m_tabs1428->currentPageIndex() == 0) {
        if (m_group1184.id(m_group1184.selected()) == 0)
            d[4] = 1;
        else
            d[4] = -1;
    } else {
        if (m_group1184.id(m_group1184.selected()) == 0)
            d[4] = 10;
        else
            d[4] = -10;
    }
    for (int i = 0; i < 6; i++)
        BA[PHY_NO][i] = d[i];
    change_name_in_sub_struct(old_name, pIdName);
    BA_name[PHY_NO] = pIdName;
    return 1;
}

/* @0x4b6b7c */
int vlmSetItemPhysic::saveData_dianchang()
{
    m_s2280 = tr("\xd4\xc8\xc7\xbf\xb5\xe7\xb3\xa1\xc9\xe8\xd6\xc3");   /* 匀强电场设置 */
    if (!isIsIdName(m_edit264, EA_name[PHY_NO]))
        return 0;
    if (!ifValidDouble(m_edit1156) || !ifValidDouble(m_edit1160) || !ifValidDouble(m_edit1164) ||
        !ifValidDouble(m_edit1168) || !ifValidDouble(m_edit1172) || !ifValidDouble(m_edit1176))
        return 0;
    if (!ifIsZero(m_edit1156, tr("\xc4\xfa\xc8\xb7\xb6\xa8\xd5\xe2\xb8\xf6\xd4\xc8\xc7\xbf\xb5\xe7\xb3\xa1\xb5\xc4\xb5\xe7\xb3\xa1\xc7\xbf\xb6\xc8\xce\xaa 0 \xc2\xf0?"), creat_key, false, false, true))   /* 您确定这个匀强电场的电场强度为 0 吗? */
        return 0;
    if (m_edit1156->text().toDouble() < 0) {
        NK2MessageBox::warning(this, "", tr("\xb5\xe7\xb3\xa1\xc7\xbf\xb6\xc8\xb2\xbb\xc4\xdc\xce\xaa\xb8\xba\xca\xfd"));   /* 电场强度不能为负数 */
        setFocusProxy(m_edit1156);
        return 0;
    }
    double d[6];
    d[0] = m_edit1172->text().toDouble();
    d[1] = m_edit1168->text().toDouble();
    d[2] = m_edit1176->text().toDouble();
    d[3] = m_edit1164->text().toDouble();
    d[4] = m_edit1160->text().toDouble() * M_PI / 180;
    d[5] = m_edit1156->text().toDouble();
    if (d[4] < -6.283186307179586 || d[4] > 6.283186307179586) {
        NK2MessageBox::warning(this, "", tr("\xb5\xe7\xb3\xa1\xb7\xbd\xcf\xf2\xb5\xc4\xb7\xb6\xce\xa7\xca\xc7[-360,+360]\xa1\xa3"));   /* 电场方向的范围是[-360,+360]。 */
        setFocusProxy(m_edit1160);
        return 0;
    }
    if (d[0] > d[2]) {
        double t = d[0];
        d[0] = d[2];
        d[2] = t;
    }
    if (d[1] > d[3]) {
        double t = d[1];
        d[1] = d[3];
        d[3] = t;
    }
    for (int i = 0; i < 6; i++)
        EA[PHY_NO][i] = d[i];
    change_name_in_sub_struct(old_name, pIdName);
    EA_name[PHY_NO] = pIdName;
    return 1;
}

/* @0x4b7988 */
int vlmSetItemPhysic::saveData_dianhe()
{
    m_s2280 = tr("\xb5\xe3\xb5\xe7\xba\xc9\xc9\xe8\xd6\xc3");   /* 点电荷设置 */
    if (!isIsIdName(m_edit264, EE_name[PHY_NO]))
        return 0;
    change_name_in_sub_struct(old_name, pIdName);
    EE_name[PHY_NO] = pIdName;
    if (!ifValidDouble(m_edit592) || !ifValidDouble(m_edit596) || !ifValidDouble(m_edit1152))
        return 0;
    if (!ifIsZero(m_edit1152, tr("\xc4\xfa\xc8\xb7\xb6\xa8\xd5\xe2\xb8\xf6\xb5\xe3\xb5\xe7\xba\xc9\xb5\xe7\xc1\xbf\xce\xaa 0 \xc2\xf0?"), creat_key, false, false, true))   /* 您确定这个点电荷电量为 0 吗? */
        return 0;
    EE[PHY_NO][0] = m_edit592->text().toDouble();
    EE[PHY_NO][1] = m_edit596->text().toDouble();
    EE[PHY_NO][2] = m_edit1152->text().toDouble();
    return 1;
}

/* @0x4b802c */
int vlmSetItemPhysic::saveData_yinli()
{
    m_s2280 = tr("\xcd\xf2\xd3\xd0\xd2\xfd\xc1\xa6\xc9\xe8\xd6\xc3");   /* 万有引力设置 */
    if (!isIsIdName(m_edit264, MMM_name[PHY_NO]))
        return 0;
    if (!ifValidDouble(m_edit592) || !ifValidDouble(m_edit596) || !ifValidDouble(m_edit1152))
        return 0;
    if (!ifIsZero(m_edit1152, tr("\xc4\xfa\xc8\xb7\xb6\xa8\xd5\xe2\xb8\xf6\xcd\xf2\xd3\xd0\xd2\xfd\xc1\xa6\xd6\xca\xd0\xc4\xb5\xc4\xd6\xca\xc1\xbf\xce\xaa 0 \xc2\xf0?"), creat_key, false, false, true))   /* 您确定这个万有引力质心的质量为 0 吗? */
        return 0;
    MMM[PHY_NO][0] = m_edit592->text().toDouble();
    MMM[PHY_NO][1] = m_edit596->text().toDouble();
    MMM[PHY_NO][2] = m_edit1152->text().toDouble();
    change_name_in_sub_struct(old_name, pIdName);
    MMM_name[PHY_NO] = pIdName;
    return 1;
}

/* @0x4b86d8 */
void vlmSetItemPhysic::QTWLZYcoorChoice(int a1)
{
    switch (a1) {
    case 0:
        if (m_b2891) {
            if (!ifValidDouble(m_edit1144) || !ifValidDouble(m_edit1148))
                return;
            m_d2880 = m_edit1144->text().toDouble();
            m_d2872 = m_edit1148->text().toDouble();
            aaaa.d272 = m_d2880 * cos(m_d2872 * M_PI / 180);
            aaaa.d280 = m_d2880 * sin(m_d2872 * M_PI / 180);
            if (m_d2872 == 0 || m_d2872 == 180 || m_d2872 == 360 || m_d2872 == -180)
                aaaa.d280 = 0;
            if (m_d2872 == 90 || m_d2872 == 270 || m_d2872 == -90 || m_d2872 == -270)
                aaaa.d272 = 0;
            m_edit1136->setText(QString::number(aaaa.d272));
            m_edit1140->setText(QString::number(aaaa.d280));
        }
        m_label1120->setText("Fx:");
        m_label1128->setText("Fy:");
        m_label1124->setText(tr("(\xc5\xa3\xb6\xd9)"));   /* (牛顿) */
        m_label1132->setText(tr("(\xc5\xa3\xb6\xd9)"));   /* (牛顿) */
        m_edit1136->show();
        m_edit1140->show();
        m_edit1144->hide();
        m_edit1148->hide();
        m_b2890 = false;
        break;
    case 1:
        if (m_b2890) {
            if (!ifValidDouble(m_edit1136) || !ifValidDouble(m_edit1140))
                return;
            aaaa.d272 = m_edit1136->text().toDouble();
            aaaa.d280 = m_edit1140->text().toDouble();
            m_d2880 = sqrt(aaaa.d272 * aaaa.d272 + aaaa.d280 * aaaa.d280);
            if (aaaa.d272 == 0) {
                if (aaaa.d280 == 0)
                    m_d2872 = 0;
                else if (aaaa.d280 > 0)
                    m_d2872 = 90;
                else
                    m_d2872 = 270;
            } else {
                m_d2872 = atan(aaaa.d280 / aaaa.d272) * M_1_PI * 180;
                if (aaaa.d272 < 0)
                    m_d2872 = m_d2872 + 180;
                if (m_d2872 < 0)
                    m_d2872 = m_d2872 + 360;
            }
            m_edit1144->setText(QString::number(m_d2880));
            m_edit1148->setText(QString::number(m_d2872));
        }
        m_label1120->setText("|F|:");
        m_label1128->setText(tr("\xbd\xc7\xb6\xc8:"));   /* 角度: */
        m_label1124->setText(tr("(\xc5\xa3\xb6\xd9)"));   /* (牛顿) */
        m_label1132->setText(tr("(\xb6\xc8)"));   /* (度) */
        m_edit1136->hide();
        m_edit1140->hide();
        m_edit1144->show();
        m_edit1148->show();
        m_b2891 = false;
        break;
    }
}

/* @0x4b9688 */
int vlmSetItemPhysic::saveData_QTWL()
{
    if (m_group876.id(m_group876.selected()) == 1) {
        QTWLZYcoorChoice(0);
        m_group876.setButton(0);
    }
    if (m_edit1136 == 0 || m_edit1140 == 0)
        return 1;
    if (!ifValidDouble(m_edit1136) || !ifValidDouble(m_edit1140))
        return 0;
    aaaa.d272 = m_edit1136->text().toDouble();
    aaaa.d280 = m_edit1140->text().toDouble();
    s_obj[PHY_NO].d272 = aaaa.d272;
    s_obj[PHY_NO].d280 = aaaa.d280;
    return 1;
}

/* @0x4b997c */
void vlmSetItemPhysic::createLabelForQTWLZY()
{
    if (m_label252 != 0) {
        m_label252->show();
        return;
    }
    m_label252 = new QLabel(this);
    int y = 11;
    int dy = 4;
    m_label252->setGeometry(8 * m_i160 + 30, y, 320 - (8 * m_i160 + 30), 120);
    y = 5;
    QRadioButton* radio1 = new QRadioButton(tr("\xd6\xb1\xbd\xc7\xd7\xf8\xb1\xea\xb7\xbd\xca\xbd"), m_label252);   /* 直角坐标方式 */
    radio1->setGeometry(4, y, 10 * m_i160, m_i156);
    m_group876.insert(radio1);
    y += m_i156 + dy;
    QRadioButton* radio2 = new QRadioButton(tr("\xbc\xab\xd7\xf8\xb1\xea\xb7\xbd\xca\xbd"), m_label252);   /* 极坐标方式 */
    radio2->setGeometry(4, y, 10 * m_i160, m_i156);
    m_group876.insert(radio2);
    y += m_i156 + dy;
    m_label1120 = new QLabel(m_label252);
    m_label1120->setGeometry(4, y, 6 * m_i160, m_i156);
    m_label1120->setAlignment(AlignRight);
    m_edit1136 = new VLMNumLineEdit(m_d2560[0], m_label252);
    m_edit1136->setGeometry(m_label1120->width() + 8, y, 80, m_i156);
    m_edit1144 = new VLMNumLineEdit(m_d2560[2], m_label252);
    m_edit1144->setGeometry(m_label1120->width() + 8, y, 80, m_i156);
    m_label1124 = new QLabel(m_label252);
    m_label1124->setGeometry(m_edit1136->x() + m_edit1136->width() + 4, y, 4 * m_i160, m_i156);
    connect(m_edit1136, SIGNAL(textChanged ( const QString & )), this, SLOT(setNumTextC(const QString &)));
    connect(m_edit1144, SIGNAL(textChanged ( const QString & )), this, SLOT(setNumTextD(const QString &)));
    y += m_i156 + dy;
    m_label1128 = new QLabel(m_label252);
    m_label1128->setGeometry(4, y, 6 * m_i160, m_i156);
    m_label1128->setAlignment(AlignRight);
    m_edit1140 = new VLMNumLineEdit(m_d2560[1], m_label252);
    m_edit1140->setGeometry(m_label1128->width() + 8, y, 80, m_i156);
    m_edit1148 = new VLMNumLineEdit(m_d2560[3], m_label252);
    m_edit1148->setGeometry(m_label1128->width() + 8, y, 80, m_i156);
    m_label1132 = new QLabel(m_label252);
    m_label1132->setGeometry(m_edit1140->x() + m_edit1140->width() + 4, y, 5 * m_i160, m_i156);
    connect(m_edit1140, SIGNAL(textChanged ( const QString & )), this, SLOT(setNumTextC(const QString &)));
    connect(m_edit1148, SIGNAL(textChanged ( const QString & )), this, SLOT(setNumTextD(const QString &)));
    connect(&m_group876, SIGNAL(released (int)), this, SLOT(QTWLZYcoorChoice(int)));
    m_group876.setButton(0);
    QTWLZYcoorChoice(0);
    m_label252->show();
}

/* @0x4ba288 */
void vlmSetItemPhysic::CSDcoorChoice(int a1)
{
    switch (a1) {
    case 0:
        if (m_b2889) {
            if (!ifValidDouble(m_edit868) || !ifValidDouble(m_edit872))
                return;
            m_d2864 = m_edit868->text().toDouble();
            m_d2856 = m_edit872->text().toDouble();
            aaaa.d248 = m_d2864 * cos(m_d2856 * (M_PI / 180));
            aaaa.d256 = m_d2864 * sin(m_d2856 * (M_PI / 180));
            if (m_d2856 == 0 || m_d2856 == 180 || m_d2856 == 360 || m_d2856 == -180)
                aaaa.d256 = 0;
            if (m_d2856 == 90 || m_d2856 == 270 || m_d2856 == -90 || m_d2856 == -270)
                aaaa.d248 = 0;
            m_edit860->setText(QString::number(aaaa.d248));
            m_edit864->setText(QString::number(aaaa.d256));
        }
        m_label844->setText("Vx:");
        m_label852->setText("Vy:");
        m_label848->setText(tr("(\xc3\xd7/\xc3\xeb)"));   /* (米/秒) */
        m_label856->setText(tr("(\xc3\xd7/\xc3\xeb)"));   /* (米/秒) */
        m_edit860->show();
        m_edit864->show();
        m_edit868->hide();
        m_edit872->hide();
        m_b2888 = false;
        break;
    case 1:
        if (m_b2888) {
            if (!ifValidDouble(m_edit860) || !ifValidDouble(m_edit864))
                return;
            aaaa.d248 = m_edit860->text().toDouble();
            aaaa.d256 = m_edit864->text().toDouble();
            m_d2864 = sqrt(aaaa.d248 * aaaa.d248 + aaaa.d256 * aaaa.d256);
            if (aaaa.d248 == 0) {
                if (aaaa.d256 == 0)
                    m_d2856 = 0;
                else if (aaaa.d256 > 0)
                    m_d2856 = 90;
                else
                    m_d2856 = 270;
            } else {
                m_d2856 = atan(aaaa.d256 / aaaa.d248) * M_1_PI * 180;
                if (aaaa.d248 < 0)
                    m_d2856 = m_d2856 + 180;
                if (m_d2856 < 0)
                    m_d2856 = m_d2856 + 360;
            }
            m_edit868->setText(QString::number(m_d2864));
            m_edit872->setText(QString::number(m_d2856));
        }
        m_label844->setText("|V|:");
        m_label852->setText(tr("\xbd\xc7\xb6\xc8:"));   /* 角度: */
        m_label848->setText(tr("(\xc3\xd7/\xc3\xeb)"));   /* (米/秒) */
        m_label856->setText(tr("(\xb6\xc8)"));   /* (度) */
        m_edit860->hide();
        m_edit864->hide();
        m_edit868->show();
        m_edit872->show();
        m_b2889 = false;
        break;
    }
}

/* @0x4bb218 */
int vlmSetItemPhysic::saveData_CSD()
{
    if (m_group600.id(m_group600.selected()) == 1) {
        CSDcoorChoice(0);
        m_group600.setButton(0);
    }
    if (m_edit860 == 0 || m_edit864 == 0)
        return 1;
    if (!ifValidDouble(m_edit860) || !ifValidDouble(m_edit864))
        return 0;
    aaaa.d248 = m_edit860->text().toDouble();
    aaaa.d256 = m_edit864->text().toDouble();
    s_obj[PHY_NO].d248 = aaaa.d248;
    s_obj[PHY_NO].d256 = aaaa.d256;
    return 1;
}

/* @0x4bb50c */
void vlmSetItemPhysic::createLabelForCSD()
{
    if (m_label248 != 0) {
        m_label248->show();
        return;
    }
    m_label248 = new QLabel(this);
    int y = 11;
    int dy = 7;
    m_label248->setGeometry(8 * m_i160 + 30, y, 320 - (8 * m_i160 + 30), 120);
    y = 5;
    QRadioButton* radio1 = new QRadioButton(tr("\xd6\xb1\xbd\xc7\xd7\xf8\xb1\xea\xb7\xbd\xca\xbd"), m_label248);   /* 直角坐标方式 */
    radio1->setGeometry(7, y, 10 * m_i160, m_i156);
    m_group600.insert(radio1);
    y += m_i156 + dy;
    QRadioButton* radio2 = new QRadioButton(tr("\xbc\xab\xd7\xf8\xb1\xea\xb7\xbd\xca\xbd"), m_label248);   /* 极坐标方式 */
    radio2->setGeometry(7, y, 10 * m_i160, m_i156);
    m_group600.insert(radio2);
    y += m_i156 + dy;
    m_label844 = new QLabel(m_label248);
    m_label844->setGeometry(7, y, 7 * m_i160, m_i156);
    m_edit860 = new VLMNumLineEdit(m_d2480[0], m_label248);
    m_edit860->setGeometry(m_label844->width() / 2, y, 80, m_i156);
    m_edit868 = new VLMNumLineEdit(m_d2480[2], m_label248);
    m_edit868->setGeometry(m_label844->width() / 2, y, 80, m_i156);
    m_label848 = new QLabel(m_label248);
    m_label848->setGeometry(m_edit860->x() + m_edit860->width() + 7, y, 4 * m_i160, m_i156);
    connect(m_edit860, SIGNAL(textChanged ( const QString & )), this, SLOT(setNumTextA(const QString &)));
    connect(m_edit868, SIGNAL(textChanged ( const QString & )), this, SLOT(setNumTextB(const QString &)));
    y += m_i156 + dy;
    m_label852 = new QLabel(m_label248);
    m_label852->setGeometry(7, y, 7 * m_i160, m_i156);
    m_edit864 = new VLMNumLineEdit(m_d2480[1], m_label248);
    m_edit864->setGeometry(m_label852->width() / 2, y, 80, m_i156);
    m_edit872 = new VLMNumLineEdit(m_d2480[3], m_label248);
    m_edit872->setGeometry(m_label852->width() / 2, y, 80, m_i156);
    m_label856 = new QLabel(m_label248);
    m_label856->setGeometry(m_edit872->x() + m_edit872->width() + 7, y, 5 * m_i160, m_i156);
    connect(m_edit864, SIGNAL(textChanged ( const QString & )), this, SLOT(setNumTextA(const QString &)));
    connect(m_edit872, SIGNAL(textChanged ( const QString & )), this, SLOT(setNumTextB(const QString &)));
    connect(&m_group600, SIGNAL(released (int)), this, SLOT(CSDcoorChoice(int)));
    m_group600.setButton(0);
    CSDcoorChoice(0);
    m_label248->show();
}

/* @0x4bbe00 */
void vlmSetItemPhysic::drawRangle(int a1)
{
    int y = 0;
    switch (a1) {
    case 0:
        y = 9;
        hideAllWidget(m_label244, m_label248, m_label252, m_label256, 0, 0);
        createLabelForJBSX();
        break;
    case 1:
        y = m_i156 + 14;
        hideAllWidget(m_label248, m_label252, m_label256, m_label236, 0, 0);
        createLabelForCWY();
        break;
    case 2:
        y = 2 * m_i156 + 19;
        hideAllWidget(m_label252, m_label256, m_label236, m_label244, 0, 0);
        createLabelForCSD();
        break;
    case 3:
        y = 3 * m_i156 + 24;
        hideAllWidget(m_label256, m_label236, m_label244, m_label248, 0, 0);
        createLabelForQTWLZY();
        break;
    case 4:
        y = 4 * m_i156 + 29;
        hideAllWidget(m_label236, m_label244, m_label248, m_label252, 0, 0);
        createLabelForYL();
        break;
    }
    moveLable(a1, 9, y);
}

/* @0x4bc00c */
vlmSetItemPhysic::vlmSetItemPhysic(int w, int h, THINGTYPE type, QWidget* parent, const char* name)
    : QWidget(parent, name), m_i156(h), m_i160(w)
{
    QFont f;
    m_type260 = type;
    f = font();
    f.setPointSize(12);
    setFont(f);
    m_label236 = 0;
    m_label244 = 0;
    m_label248 = 0;
    m_label252 = 0;
    m_label256 = 0;
    m_label240 = 0;
    m_edit592 = 0;
    m_edit596 = 0;
    m_edit860 = 0;
    m_edit864 = 0;
    m_edit1136 = 0;
    m_edit1140 = 0;
    m_edit328 = 0;
    m_edit332 = 0;
    m_edit316 = 0;
    m_edit320 = 0;
    m_edit344 = 0;
    createData();
    if (type == THING_OBJ || type == THING_HUAKUAI || type == THING_PINGBAN || type == THING_XIEMIAN) {
        createLeftTab();
        drawRangle(0);
    } else
        createOneWidget();
    connect(m_edit264, SIGNAL(textChanged (const QString &)), this, SIGNAL(getString(const QString &)));
}

/* @0x4bcfdc */
void vlmSetItemPhysic::drawRangleHK(int a1)
{
    int y = 0;
    switch (a1) {
    case 0:
        y = 9;
        hideAllWidget(m_label240, m_label244, m_label248, m_label252, 0, 0);
        createLabelForJBSX();
        break;
    case 1:
        y = m_i156 + 14;
        hideAllWidget(m_label244, m_label248, m_label252, m_label236, 0, 0);
        createLabelForHK();
        break;
    case 2:
        y = 2 * m_i156 + 19;
        hideAllWidget(m_label248, m_label252, m_label236, m_label240, 0, 0);
        createLabelForCWY();
        break;
    case 3:
        y = 3 * m_i156 + 24;
        hideAllWidget(m_label252, m_label236, m_label240, m_label244, 0, 0);
        createLabelForCSD();
        break;
    case 4:
        y = 4 * m_i156 + 29;
        hideAllWidget(m_label236, m_label240, m_label244, m_label248, 0, 0);
        createLabelForQTWLZY();
        break;
    }
    moveLable(a1, 9, y);
}

/* @0x4bd1e8 */
int vlmSetItemPhysic::saveData_fuzhudian()
{
    bool ok = true;
    QString sx;
    QString sy;
    m_s2280 = tr("\xb8\xa8\xd6\xfa\xb5\xe3\xc9\xe8\xd6\xc3");   /* 辅助点设置 */
    sx = m_edit2260->text();
    sy = m_edit2264->text();
    if (!ifValidDouble(m_edit2216) || !ifValidDouble(m_edit2224))
        return 0;
    double x = m_edit2216->text().toDouble(&ok);
    double y = m_edit2224->text().toDouble(&ok);
    if (!isIsIdName(m_edit264))
        return 0;
    if (obj_name_to_index(2, pIdName) != -1 && obj_name_to_index(2, pIdName) != PHY_NO) {
        NK2MessageBox::warning(this, "", tr("\xd2\xd1\xbe\xad\xd3\xd0\xcd\xac\xc3\xfb\xb5\xc4\xb8\xa8\xd6\xfa\xb5\xe3\xa3\xac\xc7\xeb\xca\xe4\xc8\xeb\xc6\xe4\xcb\xfc\xb5\xc4\xc3\xfb\xb3\xc6\xa1\xa3"));   /* 已经有同名的辅助点，请输入其它的名称。 */
        setFocusProxy(m_edit264);
        return 0;
    }
    if (m_check2276->isChecked())
        gu_ding_dian[PHY_NO].i52 = 1;
    else
        gu_ding_dian[PHY_NO].i52 = 0;
    gu_ding_dian[PHY_NO].d8 = x;
    gu_ding_dian[PHY_NO].d16 = y;
    if (gu_ding_dian[PHY_NO].s88 != pIdName)
        chang_du_liang_name(gu_ding_dian[PHY_NO].s88, pIdName);
    gu_ding_dian[PHY_NO].s88 = pIdName;
    gu_ding_dian[PHY_NO].i0 = 1;
    gu_ding_dian[PHY_NO].i40 = qcolorToInt(m_color2272->backgroundColor());
    gu_ding_dian[PHY_NO].s100 = m_edit2268->text();
    if (m_i2832 >= 0) {
        if (sx.isEmpty() || sx == "") {
            if (du_liang[m_i2832].i0 == -1) {
                du_liang[m_i2832].i0 = 0;
                deal_du_liang_data();
            }
            if (du_liang[m_i2832].i0 == 1)
                myallbl.deletebl(myallbl.nametoindex(du_liang[m_i2832].s64));
        } else {
            int n = myallbl.nametoindex(du_liang[m_i2832].s64);
            if (myallbl.nametoindex(sx) == -1 || myallbl.nametoindex(sx) == n) {
                myallbl.b[n].name = sx;
                du_liang[m_i2832].s64 = sx;
            } else {
                NK2MessageBox::warning(this, "", tr("\xb1\xe4\xc1\xbf\xc3\xfb\xd6\xd8\xb8\xb4"));   /* 变量名重复 */
                setFocusProxy(m_edit2260);
                return 0;
            }
        }
    } else if (!sx.isEmpty() && sx != "") {
        if (myallbl.nametoindex(sx) != -1) {
            NK2MessageBox::warning(this, "", tr("\xb1\xe4\xc1\xbf\xc3\xfb\xd6\xd8\xb8\xb4"));   /* 变量名重复 */
            setFocusProxy(m_edit2260);
            return 0;
        }
        int i;
        for (i = 0; i < 100; i++)
            if (du_liang[i].i0 == 0)
                break;
        if (i >= 98) {
            NK2MessageBox::warning(this, "", tr("\xc4\xfa\xb5\xc4\xb1\xe4\xc1\xbf\xb6\xa8\xd2\xe5\xb5\xc4\xcc\xab\xb6\xe0\xc1\xcb\xa1\xa3"));   /* 您的变量定义的太多了。 */
            setFocusProxy(m_edit2260);
            return 0;
        }
        du_liang[i].i0 = -1;
        du_liang[i].i40 = 2;
        du_liang[i].i44 = 100;
        du_liang[i].s76 = gu_ding_dian[PHY_NO].s88;
        du_liang[i].s64 = sx;
        du_liang[i].s68 = gu_ding_dian[PHY_NO].s88 + tr(" \xd7\xf8\xb1\xea x ");   /*  坐标 x  */
        myallbl.b[myallbl.num].name = du_liang[i].s64;
        myallbl.b[myallbl.num].text = du_liang[i].s68;
        myallbl.b[myallbl.num].i4 = 1;
        myallbl.b[myallbl.num].i12 = 0;
        myallbl.b[myallbl.num].value = QString::number(gu_ding_dian[PHY_NO].d8);
        myallbl.b[myallbl.num].i8 = 0;
        myallbl.num++;
    }
    re_set();
    if (m_i2836 >= 0) {
        if (sy.isEmpty() || sy == "") {
            if (du_liang[m_i2836].i0 == -1) {
                du_liang[m_i2836].i0 = 0;
                deal_du_liang_data();
            }
            if (du_liang[m_i2836].i0 == 1)
                myallbl.deletebl(myallbl.nametoindex(du_liang[m_i2836].s64));
        } else {
            int n = myallbl.nametoindex(du_liang[m_i2836].s64);
            if (myallbl.nametoindex(sy) == -1 || myallbl.nametoindex(sy) == n) {
                myallbl.b[n].name = sy;
                du_liang[m_i2836].s64 = sy;
            } else {
                NK2MessageBox::warning(this, "", tr("\xb1\xe4\xc1\xbf\xc3\xfb\xd6\xd8\xb8\xb4"));   /* 变量名重复 */
                setFocusProxy(m_edit2264);
                return 0;
            }
        }
    } else if (!sy.isEmpty() && sy != "") {
        if (myallbl.nametoindex(sy) != -1) {
            NK2MessageBox::warning(this, "", tr("\xb1\xe4\xc1\xbf\xc3\xfb\xd6\xd8\xb8\xb4"));   /* 变量名重复 */
            setFocusProxy(m_edit2264);
            return 0;
        }
        int i;
        for (i = 0; i < 100; i++)
            if (du_liang[i].i0 == 0)
                break;
        if (i >= 98) {
            NK2MessageBox::warning(this, "", tr("\xc4\xfa\xb5\xc4\xb1\xe4\xc1\xbf\xb6\xa8\xd2\xe5\xb5\xc4\xcc\xab\xb6\xe0\xc1\xcb\xa1\xa3"));   /* 您的变量定义的太多了。 */
            setFocusProxy(m_edit2264);
            return 0;
        }
        du_liang[i].i0 = -1;
        du_liang[i].i40 = 2;
        du_liang[i].i44 = 101;
        du_liang[i].s76 = gu_ding_dian[PHY_NO].s88;
        du_liang[i].s64 = sy;
        du_liang[i].s68 = gu_ding_dian[PHY_NO].s88 + tr(" \xd7\xf8\xb1\xea y ");   /*  坐标 y  */
        myallbl.b[myallbl.num].name = du_liang[i].s64;
        myallbl.b[myallbl.num].text = du_liang[i].s68;
        myallbl.b[myallbl.num].i4 = 1;
        myallbl.b[myallbl.num].i12 = 0;
        myallbl.b[myallbl.num].value = QString::number(gu_ding_dian[PHY_NO].d16);
        myallbl.b[myallbl.num].i8 = 0;
        myallbl.num++;
    }
    return 1;
}

/* @0x4bffd0 */
int vlmSetItemPhysic::saveData_VALUE()
{
    switch (m_type260) {
    case THING_HUAKUAI:
        if (m_edit316 == 0 || m_edit320 == 0)
            return 1;
        if (!ifValidDouble(m_edit316) || !ifValidDouble(m_edit320))
            return 0;
        aaaa.d8 = m_edit316->text().toDouble();
        aaaa.d16 = m_edit320->text().toDouble();
        if (aaaa.d8 <= 0 || aaaa.d8 > ENLARGE * 400) {
            NK2MessageBox::warning(this, "", tr("\xd4\xda\xb5\xb1\xc7\xb0\xb5\xc4\xb1\xc8\xc0\xfd\xcf\xc2,\xc4\xbe\xbf\xe9\xb5\xc4\xb3\xa4\xb6\xc8\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda""0\xc7\xd2\xd0\xa1\xd3\xda" + QString::number(ENLARGE * 400) + "."));   /* 在当前的比例下,木块的长度必须大于0且小于 */
            setFocusProxy(m_edit316);
            return 0;
        }
        if (aaaa.d16 <= 0 || aaaa.d16 > ENLARGE * 300) {
            NK2MessageBox::warning(this, "", tr("\xd4\xda\xb5\xb1\xc7\xb0\xb5\xc4\xb1\xc8\xc0\xfd\xcf\xc2,\xc4\xbe\xbf\xe9\xb5\xc4\xb8\xdf\xb6\xc8\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda""0\xc7\xd2\xd0\xa1\xd3\xda" + QString::number(ENLARGE * 300) + "."));   /* 在当前的比例下,木块的高度必须大于0且小于 */
            setFocusProxy(m_edit320);
            return 0;
        }
        s_obj[PHY_NO].d8 = aaaa.d8;
        s_obj[PHY_NO].d16 = aaaa.d16;
        if (s_obj[aaaa.i72].i0 != 4)
            s_obj[PHY_NO].i92 = m_check324->isChecked();
        break;
    case THING_PINGBAN:
        if (m_edit316 == 0 || m_edit320 == 0)
            return 1;
        if (!ifValidDouble(m_edit316) || !ifValidDouble(m_edit320) || !ifValidDouble(m_edit328) ||
            !ifValidDouble(m_edit332))
            return 0;
        aaaa.d8 = m_edit316->text().toDouble();
        aaaa.d16 = m_edit320->text().toDouble();
        aaaa.d24 = m_edit328->text().toDouble();
        aaaa.d32 = m_edit332->text().toDouble();
        if (aaaa.d8 <= 0 || aaaa.d8 > ENLARGE * 800) {
            NK2MessageBox::warning(this, "", tr("\xd4\xda\xb5\xb1\xc7\xb0\xb5\xc4\xb1\xc8\xc0\xfd\xcf\xc2,\xc6\xbd\xb0\xe5\xb5\xc4\xb3\xa4\xb6\xc8\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda""0\xc7\xd2\xd0\xa1\xd3\xda\xb5\xc8\xd3\xda" + QString::number(ENLARGE * 800) + "."));   /* 在当前的比例下,平板的长度必须大于0且小于等于 */
            setFocusProxy(m_edit316);
            return 0;
        }
        if (aaaa.d16 <= 0 || aaaa.d16 > ENLARGE * 600) {
            NK2MessageBox::warning(this, "", tr("\xd4\xda\xb5\xb1\xc7\xb0\xb5\xc4\xb1\xc8\xc0\xfd\xcf\xc2,\xc6\xbd\xb0\xe5\xb5\xc4\xb8\xdf\xb6\xc8\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda""0\xc7\xd2\xd0\xa1\xd3\xda\xb5\xc8\xd3\xda" + QString::number(ENLARGE * 600) + "."));   /* 在当前的比例下,平板的高度必须大于0且小于等于 */
            setFocusProxy(m_edit320);
            return 0;
        }
        if (aaaa.d24 < 0) {
            NK2MessageBox::warning(this, "", tr("\xc4\xa6\xb2\xc1\xcf\xb5\xca\xfd\xb2\xbb\xc4\xdc\xd0\xa1\xd3\xda""0"));   /* 摩擦系数不能小于0 */
            setFocusProxy(m_edit328);
            return 0;
        }
        if (aaaa.d32 < 0) {
            NK2MessageBox::warning(this, "", tr("\xc4\xa6\xb2\xc1\xcf\xb5\xca\xfd\xb2\xbb\xc4\xdc\xd0\xa1\xd3\xda""0"));   /* 摩擦系数不能小于0 */
            setFocusProxy(m_edit332);
            return 0;
        }
        s_obj[PHY_NO].d8 = aaaa.d8;
        s_obj[PHY_NO].d16 = aaaa.d16;
        s_obj[PHY_NO].d24 = aaaa.d24;
        s_obj[PHY_NO].d32 = aaaa.d32;
        break;
    case THING_XIEMIAN:
        if (m_edit344 == 0 || m_edit320 == 0)
            return 1;
        if (!ifValidDouble(m_edit344) || !ifValidDouble(m_edit320) || !ifValidDouble(m_edit328) ||
            !ifValidDouble(m_edit332))
            return 0;
        aaaa.i76 = m_group348.id(m_group348.selected());
        aaaa.d16 = m_edit320->text().toDouble();
        aaaa.d24 = m_edit328->text().toDouble();
        aaaa.d32 = m_edit332->text().toDouble();
        if (aaaa.d16 <= 0 || aaaa.d16 > ENLARGE * 600) {
            NK2MessageBox::warning(this, "", tr("\xd4\xda\xb5\xb1\xc7\xb0\xb5\xc4\xb1\xc8\xc0\xfd\xcf\xc2,\xc6\xbd\xb0\xe5\xb5\xc4\xb8\xdf\xb6\xc8\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda""0\xc7\xd2\xd0\xa1\xd3\xda" + QString::number(ENLARGE * 600) + "."));   /* 在当前的比例下,平板的高度必须大于0且小于 */
            setFocusProxy(m_edit320);
            return 0;
        }
        if (aaaa.d24 < 0) {
            NK2MessageBox::warning(this, "", tr("\xc4\xa6\xb2\xc1\xcf\xb5\xca\xfd\xb2\xbb\xc4\xdc\xd0\xa1\xd3\xda""0"));   /* 摩擦系数不能小于0 */
            setFocusProxy(m_edit328);
            return 0;
        }
        if (aaaa.d32 < 0) {
            NK2MessageBox::warning(this, "", tr("\xc4\xa6\xb2\xc1\xcf\xb5\xca\xfd\xb2\xbb\xc4\xdc\xd0\xa1\xd3\xda""0"));   /* 摩擦系数不能小于0 */
            setFocusProxy(m_edit332);
            return 0;
        }
        if (aaaa.i76 == 0) {
            aaaa.d56 = m_edit344->text().toDouble();
            if (aaaa.d56 <= 0 || aaaa.d56 >= 90) {
                NK2MessageBox::warning(this, "", tr("\xd0\xb1\xc3\xe6\xb5\xc4\xc7\xe3\xd0\xb1\xbd\xc7\xb6\xc8\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda""0\xc7\xd2\xd0\xa1\xd3\xda""90\xb6\xc8\xa1\xa3"));   /* 斜面的倾斜角度必须大于0且小于90度。 */
                setFocusProxy(m_edit344);
                return 0;
            }
            aaaa.d8 = aaaa.d16 / tan(aaaa.d56 / 180 * M_PI);
            if (aaaa.d8 > ENLARGE * 800) {
                NK2MessageBox::warning(this, "", tr("\xd5\xe2\xb8\xf6\xd0\xb1\xc3\xe6\xcc\xab\xb4\xf3\xc1\xcb\xa1\xa3"));   /* 这个斜面太大了。 */
                setFocusProxy(m_edit320);
                return 0;
            }
        } else {
            aaaa.d64 = m_edit344->text().toDouble();
            if (aaaa.d64 <= 0 || aaaa.d64 >= 90) {
                NK2MessageBox::warning(this, "", tr("\xd0\xb1\xc3\xe6\xb5\xc4\xc7\xe3\xd0\xb1\xbd\xc7\xb6\xc8\xb1\xd8\xd0\xeb\xb4\xf3\xd3\xda""0\xc7\xd2\xd0\xa1\xd3\xda""90\xb6\xc8\xa1\xa3"));   /* 斜面的倾斜角度必须大于0且小于90度。 */
                setFocusProxy(m_edit344);
                return 0;
            }
            aaaa.d8 = aaaa.d16 / tan(aaaa.d64 / 180 * M_PI);
            if (aaaa.d8 > ENLARGE * 800) {
                NK2MessageBox::warning(this, "", tr("\xd5\xe2\xb8\xf6\xd0\xb1\xc3\xe6\xcc\xab\xb4\xf3\xc1\xcb\xa1\xa3"));   /* 这个斜面太大了。 */
                setFocusProxy(m_edit320);
                return 0;
            }
        }
        s_obj[PHY_NO].i76 = aaaa.i76;
        s_obj[PHY_NO].d56 = aaaa.d56;
        s_obj[PHY_NO].d64 = aaaa.d64;
        s_obj[PHY_NO].d8 = aaaa.d8;
        s_obj[PHY_NO].d16 = aaaa.d16;
        s_obj[PHY_NO].d24 = aaaa.d24;
        s_obj[PHY_NO].d32 = aaaa.d32;
        break;
    }
    return 1;
}

/* @0x4c31bc */
int vlmSetItemPhysic::saveData_ACTIONLESS()
{
    switch (m_type260) {
    case THING_PINGBAN:
        m_s2280 = tr("\xc4\xbe\xb0\xe5\xc9\xe8\xd6\xc3");   /* 木板设置 */
        break;
    case THING_OBJ:
        m_s2280 = tr("\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xc9\xe8\xd6\xc3");   /* 运动对象设置 */
        break;
    case THING_HUAKUAI:
        m_s2280 = tr("\xbb\xac\xbf\xe9\xc9\xe8\xd6\xc3");   /* 滑块设置 */
        break;
    case THING_XIEMIAN:
        m_s2280 = tr("\xd0\xb1\xc3\xe6\xc9\xe8\xd6\xc3");   /* 斜面设置 */
        break;
    }
    if (!saveData_JBSX() || !saveData_VALUE() || !saveData_CWY() || !saveData_CSD() || !saveData_QTWL())
        return 0;
    return savePic() != 0;
}

/* @0x4c34fc */
bool vlmSetItemPhysic::saveData()
{
    switch (m_type260) {
    case 1: case 2: case 3: case 4:
        return saveData_ACTIONLESS();
    case 5:
        return saveData_dianhe();
    case 6:
        return saveData_yinli();
    case 7:
        return saveData_dianchang();
    case 8:
        return saveData_cichang();
    case 9:
        return saveData_zunijiezhi();
    case 10:
        return saveData_xuanguatanhuang();
    case 11:
        return saveData_lianjietanhuang();
    case 12:
        return saveData_xuanguaxisheng();
    case 13:
        return saveData_lianjiexisheng();
    case 14:
        return saveData_xuanguaganggan();
    case 15:
        return saveData_lianjieganggan();
    case 16:
        return saveData_zhixianguidao();
    case 17:
        return saveData_yuanhuguidao();
    case 18:
        return saveData_dingzi();
    case 19:
        return saveData_hualun();
    case 20:
        return saveData_fuzhudian();
    }
    return true;
}
