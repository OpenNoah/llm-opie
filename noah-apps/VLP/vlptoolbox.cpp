/* vlptoolbox.cpp -- VLPToolBox, the floating 器件箱 (vendor TU
 * 0x56E8C0..0x570380). See vlptoolbox.h for the layout. VLE's
 * vletoolbox.cpp with VLP's five menus; functions are in the vendor's
 * address order (here initUI and the constructor come before the menu
 * handlers).
 *
 * Verification: checked against the disassembly only (first pass). */

#include "vlptoolbox.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif
#include <qpopupmenu.h>
#include <qpainter.h>
#include <qiconset.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

QPixmap vlpLoadPixmap(const QString& name);

/* The TU's static initialiser (0x56F698, after the constructor) builds
 * these. s_nk2pubPath is the copy every NK2 TU gets and is unused here.
 * Rects as stored (x1, y1)-(x2, y2):
 *   s_titleRect  (0,0)-(11,15)    the drag strip
 *   s_btnRect[0] (10,1)-(27,15)   hide
 *   s_btnRect[k] (0,19+24(k-1))-(27,41+24(k-1))  the four menus */
static QRect s_titleRect(0, 0, 12, 16);
static QRect s_btnRect[5] = {
    QRect(10, 1, 18, 15),
    QRect(0, 19, 28, 23),
    QRect(0, 43, 28, 23),
    QRect(0, 67, 28, 23),
    QRect(0, 91, 28, 23)
};

const UTENSIL_TYPE VLPToolBox::OBJECT_CREATE_VALUES[4][10] = {
    { UT_RULER, UT_BALANCE, UT_POISE_BOX, UT_SPRING_BALANCE, UT_GRADUATED_FLASK, UT_THERMOMETER, UT_MERCURY_BARO, UT_LIQUID_PIEZ, UT_STOPWATCH },
    { UT_LEVER, UT_PULLEY_GROUP, UT_GRAPNEL, UT_BEAKER, UT_OVERFLOW_CUP, UT_ALCOHOL_BURNER, UT_HOB_DAIS },
    { UT_WOOD, UT_STONE, UT_MOVING_OBJECT, UT_FIRE_BALLON, UT_PIGBOAT, UT_FOAM, UT_TABLE, UT_TINSEL },
    { UT_TEMP_CARD, UT_NOTE, UT_PICTURE }
};

/* .rodata 0x58E2E4, right after OBJECT_CREATE_VALUES: each menu's width
 * (VLM's six; there are four menus here). */
static const int s_popWidths[6] = { 106, 106, 106, 106, 82, 140 };

const char* VLPToolBox::POP_MENU_TEXTS[4][10] = {
    { "\xd6\xb1\xb3\xdf"  /* 直尺 */, "\xcc\xec\xc6\xbd"  /* 天平 */, "\xed\xc0\xc2\xeb\xcf\xe4"  /* 砝码箱 */, "\xb5\xaf\xbb\xc9\xb3\xd3"  /* 弹簧秤 */, "\xc1\xbf\xcd\xb2"  /* 量筒 */, "\xce\xc2\xb6\xc8\xbc\xc6"  /* 温度计 */, "\xcb\xae\xd2\xf8\xc6\xf8\xd1\xb9\xbc\xc6"  /* 水银气压计 */, "\xd2\xba\xcc\xe5\xd1\xb9\xc7\xbf\xbc\xc6"  /* 液体压强计 */, "\xcd\xa3\xb1\xed"  /* 停表 */, "" },
    { "\xb8\xdc\xb8\xcb"  /* 杠杆 */, "\xbb\xac\xc2\xd6\xd7\xe9"  /* 滑轮组 */, "\xb9\xb3\xc2\xeb"  /* 钩码 */, "\xc9\xd5\xb1\xad"  /* 烧杯 */, "\xd2\xe7\xcb\xae\xb1\xad"  /* 溢水杯 */, "\xbe\xc6\xbe\xab\xb5\xc6"  /* 酒精灯 */, "\xcc\xfa\xbc\xdc\xcc\xa8"  /* 铁架台 */, "" },
    { "\xc4\xbe\xbf\xe9"  /* 木块 */, "\xca\xaf\xbf\xe9"  /* 石块 */, "\xd4\xcb\xb6\xaf\xce\xef\xcc\xe5"  /* 运动物体 */, "\xc8\xc8\xc6\xf8\xc7\xf2"  /* 热气球 */, "\xc7\xb1\xcb\xae\xcd\xa7"  /* 潜水艇 */, "\xc5\xdd\xc4\xad\xcb\xdc\xc1\xcf"  /* 泡沫塑料 */, "\xd0\xa1\xd7\xc0\xd7\xd3"  /* 小桌子 */, "\xbd\xf0\xca\xf4\xb2\xad"  /* 金属箔 */, "" },
    { "\xce\xc2\xb6\xc8\xbf\xa8\xc6\xac"  /* 温度卡片 */, "\xd7\xa2\xca\xcd"  /* 注释 */, "\xcd\xbc\xc6\xac"  /* 图片 */, "" }
};

const char* VLPToolBox::POP_MENU_ICONS[4][10] = {
    { "1_1", "1_2", "poisebox", "1_3", "1_4", "1_5", "1_6", "1_7", "1_8", "" },
    { "2_1", "2_2", "2_3", "2_4", "2_5", "2_6", "2_7", "" },
    { "3_1", "3_2", "3_3", "3_4", "3_5", "foam", "table", "tinsel", "" },
    { "4_1", "4_2", "4_3", "" }
};

void VLPToolBox::mousePressEvent(QMouseEvent* e)
{
    QWidget::mousePressEvent(e);
    if (e) {
        QPoint p = e->pos();
        if (s_titleRect.contains(p, TRUE)) {
            m_state = 3;
            m_press = p;
        } else {
            for (int i = 0; i < 5; i++) {
                if (s_btnRect[i].contains(p, TRUE)) {
                    m_rect = s_btnRect[i];
                    m_state = 1;
                    m_index = i;
                    update(m_rect);
                    if (m_index == 0)
                        return;
                    procButtonClicked(m_index);
                    return;
                }
            }
        }
    }
}

VLPToolBox::~VLPToolBox()
{
    for (int i = 0; i < 4; i++) {
        if (m_menu[i]) {
            delete m_menu[i];
            m_menu[i] = 0;
        }
    }
}

VLPToolBox::VLPToolBox(QWidget* parent, const char* name)
    : QWidget(parent, name, WStyle_Customize), m_state(0)
{
    initUI();
}

/* Vendor quirk (as VLE): a release only acts for m_index < 1, i.e. the
 * hide button (the menu buttons already acted on the press). */
void VLPToolBox::mouseReleaseEvent(QMouseEvent* e)
{
    QWidget::mouseReleaseEvent(e);
    if (e) {
        if (m_state == 3) {
            m_state = 0;
            if (y() < 0)
                move(x(), 0);
        } else if (m_state == 1) {
            m_state = 2;
            if (m_index < 1) {
                update(m_rect);
                procButtonClicked(m_index);
            }
        }
    }
}

void VLPToolBox::procButtonClicked(int i)
{
    if (i == 0) {
        hide();
        return;
    }
    procPopButtonClicked(i - 1);
    m_state = 2;
    update(m_rect);
}

void VLPToolBox::mouseMoveEvent(QMouseEvent* e)
{
    QWidget::mouseMoveEvent(e);
    if (e && m_state == 3)
        move(x() + e->x() - m_press.x(), e->y() + y() - m_press.y());
}

void VLPToolBox::showEvent(QShowEvent* e)
{
    QWidget::showEvent(e);
    emit showOrHide();
}

/* Repaints only the pressed button: from m_pixClk while it is down
 * (state 1), else from m_pix, which also resets state 2 to 0. */
void VLPToolBox::paintEvent(QPaintEvent* e)
{
    QWidget::paintEvent(e);
    if (e && m_state != 0 && m_state != 3) {
        QRect r = e->rect();
        QPixmap pix(r.size());
        pix.fill(this, r.x(), r.y());
        QPainter p(&pix);
        p.translate(-r.x(), -r.y());
        QPixmap* src = &m_pixClk;
        if (m_state != 1) {
            m_state = 0;
            src = &m_pix;
        }
        p.drawPixmap(m_rect.x(), m_rect.y(), *src,
                     m_rect.x(), m_rect.y(), m_rect.width(), m_rect.height());
        p.end();
        bitBlt(this, r.x(), r.y(), &pix, 0, 0, -1, -1, CopyROP, false);
    }
}

/* Menu i (0..3) belongs to button i+1. It pops up right of the
 * button, or left of the box when it would pass x = 320. */
int VLPToolBox::procPopButtonClicked(long i)
{
    if ((unsigned long)i < 4) {
        if (!m_menu[i]) {
            m_menu[i] = new QPopupMenu(parentWidget(), 0);
            m_menu[i]->setFont(font());
            m_menu[i]->setFixedWidth(s_popWidths[i]);
            char buf[20] = "";
            QPixmap pix;
            for (long j = 0; strcmp(POP_MENU_TEXTS[i][j], "") != 0; j++) {
                sprintf(buf, "popup/%s", POP_MENU_ICONS[i][j]);
                pix = vlpLoadPixmap(QString(buf));
                m_menu[i]->insertItem(QIconSet(pix), tr(POP_MENU_TEXTS[i][j]), j);
            }
        }
        const QRect& rc = s_btnRect[i + 1];
        QPoint pt(rc.right() + 2 + x(), rc.bottom() + y());
        int w = m_menu[i]->width();
        int r;
#ifdef NOAH_HOST_RESIZE
        /* follow the window (the vendor's are for its device place) */
        pt += noahWindowShift(this);
        if (pt.x() + w > noahWindowRight(this))
#else
        if ((unsigned)(pt.x() + w) > 320)
#endif
            pt.setX(pt.x() - width() - w);
        r = m_menu[i]->exec(pt, 0);
        if (r >= 0) {
            setValue(OBJECT_CREATE_VALUES[i][r]);
            return 1;
        }
    }
    return 0;
}

void VLPToolBox::initUI()
{
    m_index = -1;
    setFocusPolicy(NoFocus);
    setFixedSize(29, 113);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    for (int i = 0; i < 4; i++)
        m_menu[i] = 0;
    m_pix = vlpLoadPixmap(QString("toolbox"));
    m_pixClk = vlpLoadPixmap(QString("toolbox_clk"));
    setBackgroundPixmap(m_pix);
}

void VLPToolBox::hideEvent(QHideEvent* e)
{
    QWidget::hideEvent(e);
    emit showOrHide();
}

void VLPToolBox::setValue(UTENSIL_TYPE t)
{
    emit setKey(t);
}
