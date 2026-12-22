/* vlmtoolbox.cpp -- VLMToolBox, the floating 器件箱 (vendor unit
 * 0x5be1f0..0x5bfd18; VLE's vletoolbox.cpp adapted to six menus). See
 * vlmtoolbox.h for the layout. */

#include "vlmtoolbox.h"
#include "vldeps.h"          /* vlmLoadPixmap */
#include <qpopupmenu.h>
#include <qpainter.h>
#include <qiconset.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>          /* getenv */

/* The unit's static initialiser (0x5bf2b0, between mousePressEvent and
 * initUI)
 * builds these. s_nk2PicDir is the copy every NK2 TU gets and is
 * unused here. Rects as stored (x1, y1)-(x2, y2):
 *   s_titleRect  (0,0)-(11,15)    the drag strip
 *   s_btnRect[0] (10,1)-(27,15)   hide
 *   s_btnRect[k] (0,19+24(k-1))-(29,41+24(k-1))  the six menus (VLE's are 2 px
 *                narrower; these reach past the 29-px widget) */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/"; /* 0x6de9e0 */
static QRect s_titleRect(0, 0, 12, 16);                                            /* 0x6de9e4 */
static QRect s_btnRect[7] = {                                                      /* 0x6de9f4 */
    QRect(10, 1, 18, 15),
    QRect(0, 19, 30, 23),
    QRect(0, 43, 30, 23),
    QRect(0, 67, 30, 23),
    QRect(0, 91, 30, 23),
    QRect(0, 115, 30, 23),
    QRect(0, 139, 30, 23)
};

const int VLMToolBox::OBJECT_CREATE_VALUES[6][8] = {
    { 1, 1, 1, 1, -1 },
    { 2, 6, 3, 5, 7, -1 },
    { 12, 13, 16, 17, 18, 19, -1 },
    { 14, 15, -1 },
    { 20, 21, -1 },
    { 51, 62, 1000, 300, -1 }
};

/* rodata 0x660884, right after OBJECT_CREATE_VALUES: each menu's width
 * (VLE's first six). */
static const int s_popWidths[6] = { 106, 106, 106, 106, 82, 140 };

const char* VLMToolBox::POP_MENU_TEXTS[6][8] = {
    { "\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3",         /* 运动对象 */
      "\xbb\xac\xbf\xe9",                         /* 滑块 */
      "\xc6\xbd\xb0\xe5",                         /* 平板 */
      "\xd0\xb1\xc3\xe6",                         /* 斜面 */
      "" },
    { "\xb5\xe3\xb5\xe7\xba\xc9",                 /* 点电荷 */
      "\xcd\xf2\xd3\xd0\xd2\xfd\xc1\xa6",         /* 万有引力 */
      "\xd4\xc8\xc7\xbf\xb5\xe7\xb3\xa1",         /* 匀强电场 */
      "\xd4\xc8\xc7\xbf\xb4\xc5\xb3\xa1",         /* 匀强磁场 */
      "\xd7\xe8\xc4\xe1\xbd\xe9\xd6\xca",         /* 阻尼介质 */
      "" },
    { "\xd0\xfc\xb9\xd2\xb5\xaf\xbb\xc9",         /* 悬挂弹簧 */
      "\xc1\xac\xbd\xd3\xb5\xaf\xbb\xc9",         /* 连接弹簧 */
      "\xd0\xfc\xb9\xd2\xcf\xb8\xc9\xfe",         /* 悬挂细绳 */
      "\xc1\xac\xbd\xd3\xcf\xb8\xc9\xfe",         /* 连接细绳 */
      "\xd0\xfc\xb9\xd2\xb8\xd5\xb8\xcb",         /* 悬挂刚杆 */
      "\xc1\xac\xbd\xd3\xb8\xd5\xb8\xcb",         /* 连接刚杆 */
      "" },
    { "\xd6\xb1\xcf\xdf\xb9\xec\xb5\xc0",         /* 直线轨道 */
      "\xd4\xb2\xbb\xa1\xb9\xec\xb5\xc0",         /* 圆弧轨道 */
      "" },
    { "\xb6\xa4\xd7\xd3",                         /* 钉子 */
      "\xbb\xac\xc2\xd6",                         /* 滑轮 */
      "" },
    { "\xb8\xa8\xd6\xfa\xb5\xe3",                 /* 辅助点 */
      "\xb6\xaf\xcc\xac\xd7\xa2\xca\xcd\xa3\xa8\xb0\xb4\xc5\xa5\xa3\xa9", /* 动态注释（按钮） */
      "\xb6\xe0\xd0\xd0\xd7\xa2\xca\xcd",         /* 多行注释 */
      "" }
};

void VLMToolBox::setValue(int k, int a, int b)
{
    emit setKey(k, a, b);
}

void VLMToolBox::hideEvent(QHideEvent* e)
{
    QWidget::hideEvent(e);
    emit showOrHide();
}

void VLMToolBox::showEvent(QShowEvent* e)
{
    QWidget::showEvent(e);
    emit showOrHide();
}

VLMToolBox::~VLMToolBox()
{
    for (int i = 0; i < 6; i++) {
        if (m_menu[i]) {
            delete m_menu[i];
            m_menu[i] = 0;
        }
    }
}

/* Repaints only the pressed button: from m_pixClk while it is down
 * (state 1), else from m_pix, which also resets state 2 to 0. */
void VLMToolBox::paintEvent(QPaintEvent* e)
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

void VLMToolBox::mouseMoveEvent(QMouseEvent* e)
{
    QWidget::mouseMoveEvent(e);
    if (e && m_state == 3)
        move(x() + e->x() - m_press.x(), e->y() + y() - m_press.y());
}

/* Menu i (0..5) belongs to button i+1. It pops up right of the
 * button, or left of the box when it would pass x = 320. */
int VLMToolBox::procPopButtonClicked(long i)
{
    if ((unsigned long)i < 6) {
        if (!m_menu[i]) {
            m_menu[i] = new QPopupMenu(parentWidget(), 0);
            m_menu[i]->setFont(font());
            m_menu[i]->setFixedWidth(s_popWidths[i]);
            char buf[20] = "";
            QPixmap pix;
            long j = 0;
            for (const char** t = POP_MENU_TEXTS[i]; strcmp(*t, "") != 0; t++) {
                sprintf(buf, "popup_%ld_%ld", i + 1, j + 1);
                pix = vlmLoadPixmap(QString(buf));
                m_menu[i]->insertItem(QIconSet(pix), tr(*t), j);
                j++;
            }
        }
        /* (s_btnRect + 1)[i] is button i+1; this form gives the vendor's
         * address arithmetic (i*16 + 16). The strcmp loop test gives its
         * unsigned byte test. */
        QPoint pt((s_btnRect + 1)[i].right() + 2 + x(),
                  (s_btnRect + 1)[i].bottom() + y());
        int w = m_menu[i]->width();
        int r;
        if ((unsigned)(pt.x() + w) <= 320) {
            r = m_menu[i]->exec(pt, 0);
        } else {
            pt.setX(pt.x() - width() - w);
            r = m_menu[i]->exec(pt, 0);
        }
        if (r >= 0) {
            r++;
            int sub = -1;
            if (i == 0)
                sub = r;
            setValue(OBJECT_CREATE_VALUES[i][r - 1], 0, sub);
            return 1;
        }
    }
    return 0;
}

void VLMToolBox::procButtonClicked(int i)
{
    if (i == 0) {
        hide();
        return;
    }
    procPopButtonClicked(i - 1);
    m_state = 2;
    update(m_rect);
}

/* Vendor quirk: a release only acts for m_index < 1, i.e. the hide
 * button (the menu buttons already acted on the press). */
void VLMToolBox::mouseReleaseEvent(QMouseEvent* e)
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

void VLMToolBox::mousePressEvent(QMouseEvent* e)
{
    QWidget::mousePressEvent(e);
    if (e) {
        QPoint p = e->pos();
        if (s_titleRect.contains(p, TRUE)) {
            m_state = 3;
            m_press = p;
        } else {
            for (int i = 0; i < 7; i++) {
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

void VLMToolBox::initUI()
{
    m_index = -1;
    setFocusPolicy(NoFocus);
    setFixedSize(29, 163);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    for (int i = 0; i < 6; i++)
        m_menu[i] = 0;
    m_pix = vlmLoadPixmap(QString("toolbox"));
    m_pixClk = vlmLoadPixmap(QString("toolbox_clk"));
    setBackgroundPixmap(m_pix);
}

VLMToolBox::VLMToolBox(QWidget* parent, const char* name)
    : QWidget(parent, name, WStyle_Customize), m_state(0)
{
    initUI();
}

