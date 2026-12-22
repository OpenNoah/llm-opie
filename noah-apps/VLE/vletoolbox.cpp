/* vletoolbox.cpp -- VLEToolBox, the floating 器件箱 (vendor TU
 * 0x55A880..0x55C3C8). See vletoolbox.h for the layout.
 *
 * Verification: checked against the disassembly only; never run. */

#include "vletoolbox.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif
#include "vldeps.h"          /* vleLoadPixmap */
#include <qpopupmenu.h>
#include <qpainter.h>
#include <qiconset.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>          /* getenv */

/* The TU's static initialiser (0x55BF4C, in the gap after the ctor)
 * builds these. s_nk2PicDir is the copy every NK2 TU gets and is
 * unused here. Rects as stored (x1, y1)-(x2, y2):
 *   s_titleRect  (0,0)-(11,15)    the drag strip
 *   s_btnRect[0] (10,1)-(27,15)   hide
 *   s_btnRect[k] (0,19+24(k-1))-(27,41+24(k-1))  the eight menus */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/"; /* 0x6483e0 */
static QRect s_titleRect(0, 0, 12, 16);                                            /* 0x6483e4 */
static QRect s_btnRect[9] = {                                                      /* 0x6483f4 */
    QRect(10, 1, 18, 15),
    QRect(0, 19, 28, 23),
    QRect(0, 43, 28, 23),
    QRect(0, 67, 28, 23),
    QRect(0, 91, 28, 23),
    QRect(0, 115, 28, 23),
    QRect(0, 139, 28, 23),
    QRect(0, 163, 28, 23),
    QRect(0, 187, 28, 23)
};

const E_CREATE_KEY VLEToolBox::OBJECT_CREATE_VALUES[8][9] = {
    { E_KEY_21, E_KEY_23, E_KEY_22, E_KEY_24, E_KEY_25, E_KEY_2 },
    { E_KEY_1, E_KEY_12, E_KEY_13, E_KEY_14 },
    { E_KEY_51, E_KEY_41, E_KEY_52, E_KEY_55, E_KEY_5, E_KEY_4, E_KEY_53, E_KEY_54 },
    { E_KEY_7, E_KEY_71 },
    { E_KEY_6, E_KEY_61, E_KEY_62 },
    { E_KEY_91, E_KEY_92, E_KEY_94, E_KEY_95, E_KEY_93 },
    { E_KEY_8, E_KEY_82, E_KEY_81, E_KEY_83, E_KEY_84, E_KEY_85 },
    { E_KEY_1000, E_KEY_2000, (E_CREATE_KEY)-1 }
};

/* rodata 0x5D2354, right after OBJECT_CREATE_VALUES: each menu's width. */
static const int s_popWidths[8] = { 106, 106, 106, 106, 82, 140, 106, 106 };

const char* VLEToolBox::POP_MENU_TEXTS[8][9] = {
    { "\xb8\xc9\xb5\xe7\xb3\xd8",                 /* 干电池 */
      "\xb8\xc9\xb5\xe7\xb3\xd8\xd7\xe9",         /* 干电池组 */
      "\xd0\xee\xb5\xe7\xb3\xd8",                 /* 蓄电池 */
      "\xd0\xee\xb5\xe7\xb3\xd8\xd7\xe9",         /* 蓄电池组 */
      "9V\xb5\xe7\xb3\xd8",                       /* 9V电池 */
      "\xce\xde\xcf\xde\xb5\xe7\xd4\xb4",         /* 无限电源 */
      "" },
    { "\xc6\xd5\xcd\xa8\xb5\xe7\xd7\xe8",         /* 普通电阻 */
      "\xbb\xac\xb6\xaf\xb1\xe4\xd7\xe8\xc6\xf7", /* 滑动变阻器 */
      "\xb5\xe7\xd7\xe8\xcb\xbf",                 /* 电阻丝 */
      "\xb1\xe4\xd7\xe8\xcf\xe4",                 /* 变阻箱 */
      "" },
    { "\xc6\xd5\xcd\xa8\xb0\xb2\xc5\xe0\xb1\xed", /* 普通安培表 */
      "\xc6\xd5\xcd\xa8\xb7\xfc\xcc\xd8\xb1\xed", /* 普通伏特表 */
      "\xc1\xe9\xc3\xf4\xb5\xe7\xc1\xf7\xbc\xc6", /* 灵敏电流计 */
      "\xce\xa2\xb0\xb2\xb1\xed",                 /* 微安表 */
      "\xca\xfd\xd7\xd6\xb0\xb2\xc5\xe0\xb1\xed", /* 数字安培表 */
      "\xca\xfd\xd7\xd6\xb7\xfc\xcc\xd8\xb1\xed", /* 数字伏特表 */
      "\xca\xfd\xd7\xd6\xc5\xb7\xc4\xb7\xb1\xed", /* 数字欧姆表 */
      "\xcd\xf2\xd3\xc3\xb1\xed",                 /* 万用表 */
      "" },
    { "\xb5\xa5\xb5\xb6\xb5\xa5\xd6\xc0\xbf\xaa\xb9\xd8", /* 单刀单掷开关 */
      "\xb5\xa5\xb5\xb6\xcb\xab\xd6\xc0\xbf\xaa\xb9\xd8", /* 单刀双掷开关 */
      "" },
    { "\xb5\xc6\xc5\xdd",                         /* 灯泡 */
      "\xd0\xc5\xba\xc5\xb5\xc6",                 /* 信号灯 */
      "\xb5\xe7\xc1\xe5",                         /* 电铃 */
      "" },
    { "\xcf\xdf\xc8\xa6\xd3\xeb\xb4\xc5\xcc\xfa", /* 线圈与磁铁 */
      "\xc7\xd0\xb8\xee\xb4\xc5\xc1\xa6\xcf\xdf", /* 切割磁力线 */
      "\xd6\xb1\xc1\xf7\xb5\xe7\xb6\xaf\xbb\xfa", /* 直流电动机 */
      "\xd6\xb1\xc1\xf7\xb7\xa2\xb5\xe7\xbb\xfa", /* 直流发电机 */
      "\xbd\xbb\xc1\xf7\xb7\xa2\xb5\xe7\xbb\xfa", /* 交流发电机 */
      "" },
    { "\xb1\xa3\xcf\xd5\xcb\xbf",                 /* 保险丝 */
      "\xb6\xfe\xbc\xab\xb9\xdc",                 /* 二极管 */
      "\xb5\xe7\xb4\xc5\xbc\xcc\xb5\xe7\xc6\xf7", /* 电磁继电器 */
      "\xd2\xfd\xb3\xf6\xb5\xbc\xcf\xdf",         /* 引出导线 */
      "\xcb\xae\xce\xbb\xbc\xc6",                 /* 水位计 */
      "\xce\xc2\xb6\xc8\xbc\xc6",                 /* 温度计 */
      "" },
    { "\xd7\xa2\xca\xcd",                         /* 注释 */
      "\xba\xda\xba\xd0\xd7\xd3",                 /* 黑盒子 */
      "\xb5\xbc\xcf\xdf",                         /* 导线 */
      "" }
};

void VLEToolBox::setValue(E_CREATE_KEY k)
{
    emit setKey(k);
}

void VLEToolBox::hideEvent(QHideEvent* e)
{
    QWidget::hideEvent(e);
    emit showOrHide();
}

void VLEToolBox::showEvent(QShowEvent* e)
{
    QWidget::showEvent(e);
    emit showOrHide();
}

VLEToolBox::~VLEToolBox()
{
    for (int i = 0; i < 8; i++) {
        if (m_menu[i]) {
            delete m_menu[i];
            m_menu[i] = 0;
        }
    }
}

/* Repaints only the pressed button: from m_pixClk while it is down
 * (state 1), else from m_pix, which also resets state 2 to 0. */
void VLEToolBox::paintEvent(QPaintEvent* e)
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

void VLEToolBox::mouseMoveEvent(QMouseEvent* e)
{
    QWidget::mouseMoveEvent(e);
    if (e && m_state == 3)
        move(x() + e->x() - m_press.x(), e->y() + y() - m_press.y());
}

/* Menu i (0..7) belongs to button i+1. It pops up right of the
 * button, or left of the box when it would pass x = 320. */
int VLEToolBox::procPopButtonClicked(long i)
{
    if ((unsigned long)i < 8) {
        if (!m_menu[i]) {
            m_menu[i] = new QPopupMenu(parentWidget(), 0);
            m_menu[i]->setFont(font());
            m_menu[i]->setFixedWidth(s_popWidths[i]);
            char buf[20] = "";
            QPixmap pix;
            for (long j = 0; strcmp(POP_MENU_TEXTS[i][j], "") != 0; j++) {
                sprintf(buf, "popup_%ld_%ld", i + 1, j + 1);
                pix = vleLoadPixmap(QString(buf));
                m_menu[i]->insertItem(QIconSet(pix), tr(POP_MENU_TEXTS[i][j]), j);
            }
        }
        /* (s_btnRect + 1)[i] is button i+1; this form gives the vendor's
         * address arithmetic (i*16 + 16). The strcmp loop test gives its
         * unsigned byte test. */
        QPoint pt((s_btnRect + 1)[i].right() + 2 + x(),
                  (s_btnRect + 1)[i].bottom() + y());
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

void VLEToolBox::procButtonClicked(int i)
{
    if (i == 0) {
        hide();
        return;
    }
    procPopButtonClicked(i - 1);
    int x = m_rect.x(), y = m_rect.y(), w = m_rect.width(), h = m_rect.height();
    m_state = 2;
    update(x, y, w, h);
}

/* Vendor quirk: a release only acts for m_index < 1, i.e. the hide
 * button (the menu buttons already acted on the press). */
void VLEToolBox::mouseReleaseEvent(QMouseEvent* e)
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

void VLEToolBox::mousePressEvent(QMouseEvent* e)
{
    QWidget::mousePressEvent(e);
    if (e) {
        QPoint p = e->pos();
        if (s_titleRect.contains(p, TRUE)) {
            m_state = 3;
            m_press = p;
        } else {
            for (int i = 0; i < 9; i++) {
                if (s_btnRect[i].contains(p, TRUE)) {
                    m_rect = s_btnRect[i];
                    int x = m_rect.x(), y = m_rect.y(), w = m_rect.width(), h = m_rect.height();
                    m_state = 1;
                    m_index = i;
                    update(x, y, w, h);
                    if (m_index == 0)
                        return;
                    procButtonClicked(m_index);
                    return;
                }
            }
        }
    }
}

void VLEToolBox::initUI()
{
    m_index = -1;
    setFocusPolicy(NoFocus);
    setFixedSize(29, 209);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    for (int i = 0; i < 8; i++)
        m_menu[i] = 0;
    m_pix = vleLoadPixmap(QString("toolbox"));
    m_pixClk = vleLoadPixmap(QString("toolbox_clk"));
    setBackgroundPixmap(m_pix);
}

VLEToolBox::VLEToolBox(QWidget* parent, const char* name)
    : QWidget(parent, name, WStyle_Customize), m_state(0)
{
    initUI();
}

