/* vleXiangLabel. Reconstructed from the vendor VLE (TU
 * 0x46CAC0..0x46E378); see vlexianglabel.h and np1501 notes 16 §64.
 * Checked against the disassembly only. */

#include "vlexianglabel.h"
#include "vldeps.h"        /* vleLoadPixmap */
#include "vlpainter.h"
#include "vlmath.h"        /* vlsqrt */
#include <qpen.h>
#include <stdlib.h>        /* getenv */

extern QString PICS_PATH;  /* vlfile.cpp */

/* vlecanvasview.cpp: 200 two-terminal parts of 312 bytes; +232 is the
 * resistance box value. */
#include "vlcanvasdata.h"

/* The TU's static initialiser: the nk2public picture directory, unused
 * here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

double vleXiangLabel::getZuZhi()
{
    return m_digit[5] * 1000 + m_digit[4] * 100 + m_digit[3] * 10 + m_digit[2]
           + m_digit[1] * 0.1 + m_digit[0] * 0.01;
}

vleXiangLabel::~vleXiangLabel()
{
}

void vleXiangLabel::vlDrawBianZuXiang()
{
    m_pix = vleLoadPixmap(PICS_PATH + "obj/Formbzx.bmp");
    VLPainter p(&m_pix);
    p.setPen(QPen(red, 2, SolidLine));
    p.setBrush(red);
    for (int i = 0; i < 6; i++) {
        p.moveTo(m_tip[m_digit[i]].x() + m_center[i].x(),
                 m_tip[m_digit[i]].y() + m_center[i].y());
        p.lineTo(m_hub.x() + m_center[i].x(), m_hub.y() + m_center[i].y());
    }
    p.end();
    setPixmap(m_pix);
}

void vleXiangLabel::mouseReleaseEvent(QMouseEvent* e)
{
    int x = e->x();
    int y = e->y();
    int i;
    for (i = 0; i < 6; i++) {
        int dx = x - m_hub.x() - m_center[i].x();
        int dy = y - m_hub.y() - m_center[i].y();
        if (vlsqrt(dx * dx + dy * dy) <= m_radius)
            break;
    }
    if (i == 6) {
        QLabel::mouseReleaseEvent(e);
        return;
    }
    if (m_digit[i] == 9)
        m_digit[i] = 0;
    else
        m_digit[i]++;
    vlDrawBianZuXiang();
    emit sentZuZhi(getZuZhi());
}

vleXiangLabel::vleXiangLabel(QWidget* parent, char* name)
    : QLabel(parent, name, 0)
{
    setWFlags(WRepaintNoErase);
    m_pix = vleLoadPixmap(PICS_PATH + "obj/Formbzx.bmp");
    setFixedSize(m_pix.width(), m_pix.height());
    m_hub.setX(53);
    m_hub.setY(29);
    m_tip[0].setX(53);
    m_tip[0].setY(9);
    m_tip[1].setX(65);
    m_tip[1].setY(13);
    m_tip[2].setX(71);
    m_tip[2].setY(22);
    m_tip[3].setX(71);
    m_tip[3].setY(36);
    m_tip[4].setX(65);
    m_tip[4].setY(44);
    m_tip[5].setX(53);
    m_tip[5].setY(48);
    m_tip[6].setX(41);
    m_tip[6].setY(44);
    m_tip[7].setX(35);
    m_tip[7].setY(35);
    m_tip[8].setX(35);
    m_tip[8].setY(22);
    m_radius = 20;
    m_tip[9].setX(43);
    m_tip[9].setY(14);
    int w = m_pix.width() / 3;
    int h = m_pix.height() / 2;
    m_center[0].setX(0);
    m_center[0].setY(0);
    m_center[1].setX(w);
    m_center[1].setY(0);
    m_center[2].setX(w * 2);
    m_center[2].setY(0);
    m_center[3].setX(0);
    m_center[3].setY(h);
    m_center[4].setX(w);
    m_center[4].setY(h);
    m_value = fact_two_obj[just_obj_no].d232;
    double v = m_value + 0.005;
    m_digit[5] = (int)v / 1000;
    v -= m_digit[5] * 1000;
    m_digit[4] = (int)(v / 100.0);
    v -= m_digit[4] * 100;
    m_center[5].setX(w * 2);
    m_center[5].setY(h);
    m_digit[3] = (int)(v / 10.0);
    v -= m_digit[3] * 10;
    m_digit[2] = (int)v;
    v -= m_digit[2];
    m_digit[1] = (int)(v / 0.1);
    m_digit[0] = (int)((v - m_digit[1] * 0.1) / 0.01);
    vlDrawBianZuXiang();
}

#include "vlexianglabel.moc"
