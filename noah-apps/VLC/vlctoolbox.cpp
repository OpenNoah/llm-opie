/* vlctoolbox.cpp: VLCToolBox, the floating 器件箱 with six menus. Some items open a second
 * menu that shows pictures only. See vlctoolbox.h. */

#include "vlctoolbox.h"
#include "vldeps.h"          /* vlcLoadPixmap */
#include <qpopupmenu.h>
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif
#include <qpainter.h>
#include <qiconset.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>          /* getenv */

/* s_titleRect is the drag strip, s_btnRect[0] the hide button, s_btnRect[1..6] the menus.
 * s_nk2PicDir is the copy every NK2 unit gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";
static QRect s_titleRect(0, 0, 12, 16);
static QRect s_btnRect[7] = {
    QRect(10, 1, 18, 15),
    QRect(0, 19, 28, 23),
    QRect(0, 43, 28, 23),
    QRect(0, 67, 28, 23),
    QRect(0, 91, 28, 23),
    QRect(0, 115, 28, 23),
    QRect(0, 139, 28, 23)
};

const int VLCToolBox::OBJECT_KEY[6][18] = {
    { 102, 102, 102, 103, 103, 104, 105, 101, 101, 101, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 301, 301, 302, 1001, 1001, 1001, 1001, 1001, 1001, 1001, 106, 108, 311, 311, 316, 303, 204, 0 },
    { 107, 107, 202, 202, 201, 201, 121, 212, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 209, 210, 211, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 207, 208, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1000, 3000, 2000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

const int VLCToolBox::OBJECT_MODE[6][18] = {
    { 100, 200, 500, 100, 250, 100, 100, 0, 45, 97, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 1, 0, 1, 2, 1, 2, 3, 4, 5, 100, 50, 1, 2, 1, 100, 5, 0 },
    { 100, -100, 100, 1000, 100, 1000, 50, 1000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 50, 50, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 50, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* how many entries the second menu of an item has, 0: no second menu */
const int VLCToolBox::SUB_MENU_ITEM_NUM[6][11] = {
    { 3, 2, 0, 0, 3, 0, 0, 0, 0, 0, 0 },
    { 2, 0, 7, 0, 0, 2, 0, 0, 0, 0, 0 },
    { 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

static const int s_popWidths[6] = { 106, 106, 106, 106, 82, 140 };

const char* VLCToolBox::POP_MENU_TEXTS[6][11] = {
    { "\xc9\xd5\xb1\xad",   /* 烧杯 */
      "\xd7\xb6\xd0\xce\xc6\xbf",   /* 锥形瓶 */
      "\xd4\xb2\xb5\xd7\xc9\xd5\xc6\xbf",   /* 圆底烧瓶 */
      "\xc6\xbd\xb5\xd7\xc9\xd5\xc6\xbf",   /* 平底烧瓶 */
      "\xca\xd4\xb9\xdc",   /* 试管 */
      "" },
    { "\xcc\xfa\xbc\xdc\xcc\xa8",   /* 铁架台 */
      "\xbe\xc6\xbe\xab\xb5\xc6",   /* 酒精灯 */
      "\xb5\xbc\xb9\xdc",   /* 导管 */
      "\xd3\xb2\xd6\xca\xb2\xa3\xc1\xa7\xb9\xdc",   /* 硬质玻璃管 */
      "U\xd0\xcd\xb8\xc9\xd4\xef\xb9\xdc",   /* U型干燥管 */
      "\xb2\xa3\xc1\xa7\xb0\xf4",   /* 玻璃棒 */
      "\xc4\xbe\xbf\xe9",   /* 木块 */
      "\xce\xc2\xb6\xc8\xbc\xc6",   /* 温度计 */
      "\xbd\xba\xcd\xb7\xb5\xce\xb9\xdc",   /* 胶头滴管 */
      "" },
    { "\xbc\xaf\xc6\xf8\xc6\xbf",   /* 集气瓶 */
      "\xcf\xb8\xbf\xda\xc6\xbf",   /* 细口瓶 */
      "\xb9\xe3\xbf\xda\xc6\xbf",   /* 广口瓶 */
      "\xd5\xf4\xb7\xa2\xc3\xf3",   /* 蒸发皿 */
      "\xcb\xae\xb2\xdb",   /* 水槽 */
      "" },
    { "\xc2\xa9\xb6\xb7",   /* 漏斗 */
      "\xb3\xa4\xbe\xb1\xc2\xa9\xb6\xb7",   /* 长颈漏斗 */
      "\xb7\xd6\xd2\xba\xc2\xa9\xb6\xb7",   /* 分液漏斗 */
      "" },
    { "\xcb\xe1\xca\xbd\xb5\xce\xb6\xa8\xb9\xdc",   /* 酸式滴定管 */
      "\xbc\xee\xca\xbd\xb5\xce\xb6\xa8\xb9\xdc",   /* 碱式滴定管 */
      "" },
    { "\xd7\xa2\xca\xcd\xb1\xe0\xbc\xad",   /* 注释编辑 */
      "\xc7\xfa\xcf\xdf\xb6\xd4\xcf\xf3",   /* 曲线对象 */
      "\xb0\xb4\xc5\xa5\xb6\xd4\xcf\xf3",   /* 按钮对象 */
      "" }
};

void VLCToolBox::setValue(E_CREATE_KEY key, OBJECT_MODEL_NO model)
{
    emit setKey(key, model);
}

void VLCToolBox::hideEvent(QHideEvent* e)
{
    QWidget::hideEvent(e);
    emit showOrHide();
}

void VLCToolBox::showEvent(QShowEvent* e)
{
    QWidget::showEvent(e);
    emit showOrHide();
}

VLCToolBox::~VLCToolBox()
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
void VLCToolBox::paintEvent(QPaintEvent* e)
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

void VLCToolBox::mouseMoveEvent(QMouseEvent* e)
{
    QWidget::mouseMoveEvent(e);
    if (e && m_state == 3)
        move(e->x() + x() - m_press.x(), e->y() + y() - m_press.y());
}

/* Menu i (0..5) belongs to button i+1. The items are numbered through: one with a second menu
 * takes as many numbers as that menu has entries. The menu pops up right of the button, or left
 * of the box when it would pass x = 320. */
int VLCToolBox::procPopButtonClicked(long i)
{
    if ((unsigned long)i < 6) {
        if (!m_menu[i]) {
            m_menu[i] = new QPopupMenu(parentWidget(), 0);
            m_menu[i]->setFont(font());
            m_menu[i]->setFixedWidth(s_popWidths[i]);
            char buf[20] = "";
            QPixmap pix;
            QPixmap subPix;
            int id = 0;
            for (long j = 0; strcmp(POP_MENU_TEXTS[i][j], "") != 0; j++) {
                sprintf(buf, "popup_%ld_%ld", i + 1, j + 1);
                pix = vlcLoadPixmap(QString(buf));
                int num = SUB_MENU_ITEM_NUM[i][j];
                if (num != 0) {
                    QPopupMenu* sub = new QPopupMenu(parentWidget(), 0);
                    for (int k = 0; k < num; k++) {
                        sprintf(buf, "popup_%ld_%ld_%d", i + 1, j + 1, k + 1);
                        subPix = vlcLoadPixmap(QString(buf));
                        if (subPix.isNull())
                            subPix = pix;
                        sub->insertItem(QIconSet(subPix), QString(""), id);
                        id++;
                    }
                    m_menu[i]->insertItem(QIconSet(pix), tr(POP_MENU_TEXTS[i][j]), sub);
                } else {
                    m_menu[i]->insertItem(QIconSet(pix), tr(POP_MENU_TEXTS[i][j]), id);
                    id++;
                }
            }
        }
        QPoint pt(s_btnRect[i + 1].right() + 2 + x(),
                  s_btnRect[i + 1].bottom() + y());
        int w = m_menu[i]->width();
        int item;
#ifdef NOAH_HOST_RESIZE
        /* follow the window (the vendor's are for its device place) */
        pt += noahWindowShift(this);
        if (pt.x() + w > noahWindowRight(this))
#else
        if (pt.x() + w > 320)
#endif
            pt.setX(pt.x() - width() - w);
        item = m_menu[i]->exec(pt, 0);
        qDebug("iItem: %d", item);
        if (item >= 0) {
            setValue((E_CREATE_KEY)OBJECT_KEY[i][item], (OBJECT_MODEL_NO)OBJECT_MODE[i][item]);
            return 1;
        }
    }
    return 0;
}

void VLCToolBox::procButtonClicked(int i)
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
void VLCToolBox::mouseReleaseEvent(QMouseEvent* e)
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

void VLCToolBox::mousePressEvent(QMouseEvent* e)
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

void VLCToolBox::initUI()
{
    m_index = -1;
    setFocusPolicy(NoFocus);
    setFixedSize(29, 163);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    for (int i = 0; i < 6; i++)
        m_menu[i] = 0;
    m_pix = vlcLoadPixmap(QString("toolbox"));
    m_pixClk = vlcLoadPixmap(QString("toolbox_clk"));
    setBackgroundPixmap(m_pix);
}

VLCToolBox::VLCToolBox(QWidget* parent, const char* name)
    : QWidget(parent, name, WStyle_Customize), m_state(0)
{
    initUI();
}

