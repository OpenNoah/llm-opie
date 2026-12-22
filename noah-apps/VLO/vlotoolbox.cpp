/* vlotoolbox.cpp -- VLOToolBox, the floating 器件箱 (vendor TU
 * 0x550630..0x552160). See vlotoolbox.h for the layout. VLE's
 * vletoolbox.cpp with VLO's five menus; functions are in the vendor's
 * address order (here initUI and the constructor come before the menu
 * handlers).
 *
 * Verification: checked against the disassembly only (first pass). */

#include "vlotoolbox.h"
#include <qpopupmenu.h>
#include <qpainter.h>
#include <qiconset.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

QPixmap vloLoadPixmap(const QString& name);

/* The TU's static initialiser (0x55140C, after the constructor) builds
 * these. s_nk2pubPath is the copy every NK2 TU gets and is unused here.
 * Rects as stored (x1, y1)-(x2, y2):
 *   s_titleRect  (0,0)-(11,15)    the drag strip
 *   s_btnRect[0] (10,1)-(27,15)   hide
 *   s_btnRect[k] (0,19+24(k-1))-(27,41+24(k-1))  the five menus */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";
static QRect s_titleRect(0, 0, 12, 16);
static QRect s_btnRect[6] = {
    QRect(10, 1, 18, 15),
    QRect(0, 19, 28, 23),
    QRect(0, 43, 28, 23),
    QRect(0, 67, 28, 23),
    QRect(0, 91, 28, 23),
    QRect(0, 115, 28, 23)
};

const UTENSIL_TYPE VLOToolBox::OBJECT_CREATE_VALUES[5][6] = {
    { UT_SQU_MEDIUM, UT_TRI_MEDIUM },
    { UT_REAL_CONVEX, UT_REAL_CONCAVE, UT_IDEAL_CONVEX, UT_IDEAL_CONCAVE },
    { UT_CONVEX_MIRROR, UT_CONCAVE_MIRROR, UT_PLANE_MIRROR },
    { UT_DOT_LAMP_HOUSE, UT_RAY, UT_LIGHT_BEAM, UT_LIGHT_OBJECT },
    { UT_WHITE_SCREEN, UT_NOTE, UT_BUTTON, UT_LINE_SEGMENT, UT_PROTRACTOR }
};

/* .rodata 0x56B31C, right after OBJECT_CREATE_VALUES: each menu's width. */
static const int s_popWidths[5] = { 106, 106, 106, 106, 82 };

const char* VLOToolBox::POP_MENU_TEXTS[5][6] = {
    { "\xb7\xbd\xd0\xce\xbd\xe9\xd6\xca" /* GBK "方形介质" */, "\xc8\xfd\xbd\xc7\xbd\xe9\xd6\xca" /* GBK "三角介质" */, "" },
    { "\xd5\xe6\xca\xb5\xcd\xb9\xcd\xb8\xbe\xb5" /* GBK "真实凸透镜" */, "\xd5\xe6\xca\xb5\xb0\xbc\xcd\xb8\xbe\xb5" /* GBK "真实凹透镜" */, "\xc0\xed\xcf\xeb\xcd\xb9\xcd\xb8\xbe\xb5" /* GBK "理想凸透镜" */, "\xc0\xed\xcf\xeb\xb0\xbc\xcd\xb8\xbe\xb5" /* GBK "理想凹透镜" */, "" },
    { "\xcd\xb9\xc3\xe6\xbe\xb5" /* GBK "凸面镜" */, "\xb0\xbc\xc3\xe6\xbe\xb5" /* GBK "凹面镜" */, "\xc6\xbd\xc3\xe6\xbe\xb5" /* GBK "平面镜" */, "" },
    { "\xb5\xe3\xb9\xe2\xd4\xb4" /* GBK "点光源" */, "\xb9\xe2\xcf\xdf" /* GBK "光线" */, "\xc6\xbd\xd0\xd0\xb9\xe2\xca\xf8" /* GBK "平行光束" */, "\xb7\xa2\xb9\xe2\xce\xef\xcc\xe5" /* GBK "发光物体" */, "" },
    { "\xb0\xd7\xc6\xc1" /* GBK "白屏" */, "\xd7\xa2\xca\xcd\xce\xc4\xb1\xbe" /* GBK "注释文本" */, "\xb6\xaf\xbb\xad\xb0\xb4\xc5\xa5" /* GBK "动画按钮" */, "\xc6\xd5\xcd\xa8\xcf\xdf\xb6\xce" /* GBK "普通线段" */, "\xc1\xbf\xbd\xc7\xc6\xf7" /* GBK "量角器" */, "" }
};

const char* VLOToolBox::POP_MENU_ICONS[5][6] = {
    { "18", "17", "" },
    { "16", "15", "14", "13", "" },
    { "12", "11", "10", "" },
    { "9", "7", "6", "8", "" },
    { "3", "4", "2", "5", "1", "" }
};

void VLOToolBox::setValue(UTENSIL_TYPE t)
{
    emit setKey(t);
}

void VLOToolBox::hideEvent(QHideEvent* e)
{
    QWidget::hideEvent(e);
    emit showOrHide();
}

void VLOToolBox::showEvent(QShowEvent* e)
{
    QWidget::showEvent(e);
    emit showOrHide();
}

VLOToolBox::~VLOToolBox()
{
    for (int i = 0; i < 5; i++) {
        if (m_menu[i]) {
            delete m_menu[i];
            m_menu[i] = 0;
        }
    }
}

/* Repaints only the pressed button: from m_pixClk while it is down
 * (state 1), else from m_pix, which also resets state 2 to 0. */
void VLOToolBox::paintEvent(QPaintEvent* e)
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

void VLOToolBox::mouseMoveEvent(QMouseEvent* e)
{
    QWidget::mouseMoveEvent(e);
    if (e && m_state == 3)
        move(x() + e->x() - m_press.x(), e->y() + y() - m_press.y());
}

void VLOToolBox::initUI()
{
    m_index = -1;
    setFocusPolicy(NoFocus);
    setFixedSize(29, 137);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    for (int i = 0; i < 5; i++)
        m_menu[i] = 0;
    m_pix = vloLoadPixmap(QString("toolbox"));
    m_pixClk = vloLoadPixmap(QString("toolbox_clk"));
    setBackgroundPixmap(m_pix);
}

VLOToolBox::VLOToolBox(QWidget* parent, const char* name)
    : QWidget(parent, name, WStyle_Customize), m_state(0)
{
    initUI();
}

/* Menu i (0..4) belongs to button i+1. It pops up right of the
 * button, or left of the box when it would pass x = 320. */
int VLOToolBox::procPopButtonClicked(long i)
{
    if ((unsigned long)i < 5) {
        if (!m_menu[i]) {
            m_menu[i] = new QPopupMenu(parentWidget(), 0);
            m_menu[i]->setFont(font());
            m_menu[i]->setFixedWidth(s_popWidths[i]);
            char buf[20] = "";
            QPixmap pix;
            long j = 0;
            for (const char** t = POP_MENU_TEXTS[i]; strcmp(*t, "") != 0; t++) {
                sprintf(buf, "popup/%s", POP_MENU_ICONS[i][j]);
                pix = vloLoadPixmap(QString(buf));
                m_menu[i]->insertItem(QIconSet(pix), tr(*t), j);
                j++;
            }
        }
        /* (s_btnRect + 1)[i] is button i+1 (VLE's form). */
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
            setValue(OBJECT_CREATE_VALUES[i][r]);
            return 1;
        }
    }
    return 0;
}

void VLOToolBox::procButtonClicked(int i)
{
    if (i == 0) {
        hide();
        return;
    }
    procPopButtonClicked(i - 1);
    m_state = 2;
    update(m_rect);
}

/* Vendor quirk (as VLE): a release only acts for m_index < 1, i.e. the
 * hide button (the menu buttons already acted on the press). */
void VLOToolBox::mouseReleaseEvent(QMouseEvent* e)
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

void VLOToolBox::mousePressEvent(QMouseEvent* e)
{
    QWidget::mousePressEvent(e);
    if (e) {
        QPoint p = e->pos();
        if (s_titleRect.contains(p, TRUE)) {
            m_state = 3;
            m_press = p;
        } else {
            for (int i = 0; i < 6; i++) {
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

#include "vlotoolbox.moc"
