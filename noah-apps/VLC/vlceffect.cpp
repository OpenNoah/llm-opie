/* vlceffect.cpp: the picture effects: pouring, dropping, bubbles, deposits, flames. */

#include "vlcpub.h"
#include <qiconset.h>
#include <math.h>
#include <qimage.h>
#include <qcolor.h>
#include <string.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qtimer.h>
#include "vlcbuble.h"
#include <qiconview.h>
#include <stdlib.h>
#include "vlcqingdao.h"
#include "vlcdefs.h"
#include "vlcdata.h"

#define PI 3.14159265358979323846
#define BOTTOM(i) (myrq[i]->y + myrq_bitmap[i]->height() / 2)

TBuble* myrq_buble[100];
TDeposit* myrq_deposit[100];

QWidget* ControlButton::s_pWidget;
QPixmap* ControlButton::s_pCanvas;
QImage ControlButton::s_imgCanvasBak;
int ControlButton::dot_x;
int ControlButton::dot_y;
int ControlButton::dot_d;
int ControlButton::yeti_y;
int ControlButton::dot_i;
double ControlButton::moveMol;
int QingDao::dot_x;
int QingDao::dot_y;
int QingDao::dot_d;
int QingDao::dot_i;

bool PtInRegion(const QPointArray& a, int x, int y);

/* ---- rising bubbles ---- */

TBuble::TBuble(QRect& rect, uint back, uint color)
{
    int i;
    m_liquidface = 0;
    m_times = 0;
    memset(m_line, 0, sizeof(m_line));
    memset(m_line1, 0, sizeof(m_line1));
    m_count = 0;
    m_rect = rect;
    m_run = true;
    m_b22129 = false;
    m_image.create(rect.size(), 32);
    m_image.setAlphaBuffer(false);
    m_image.fill(0xffffff);
    m_image1 = m_image.copy();
    m_image2 = m_image.copy();
    for (i = 0; i < m_image.height(); i++)
        m_line[i] = (uint*)m_image.scanLine(i);
    for (i = 0; i < m_image1.height(); i++)
        m_line1[i] = (uint*)m_image1.scanLine(i);
    m_backcolor = back;
    m_color = color;
    m_color1 = color;
    m_w22184 = 0;
    m_w22168[0] = 0;
}

TBuble::~TBuble()
{
}

void TBuble::ChangeLiquidface(int y)
{
    m_liquidface = y;
}

/* Nobody calls these three; the names are ours (VLP's VLPBuble has the same). */
void TBuble::ChangeColor(uint back, uint color)
{
    m_backcolor = back;
    m_color = color;
    m_color1 = color;
}

void TBuble::Stop()
{
    m_run = false;
}

void TBuble::Start()
{
    m_run = true;
}

void TDeposit::PrepareChange()
{
    m_stop = false;
    m_clear = false;
}

/* While an experiment runs c1 takes on c2 slowly, otherwise at once. */
void TDeposit::MixColor(int* c1, int* c2)
{
    COLOR_RGB a, b;
    double k1, k2;
    if (doing_key) {
        k1 = 0.98;
        k2 = 0.02;
    } else {
        k1 = 0;
        k2 = 1.0;
    }
    a.rgb = *c1;
    b.rgb = *c2;
    a.r = (uint)(k1 * a.r + k2 * b.r);
    a.g = (uint)(k1 * a.g + k2 * b.g);
    a.b = (uint)(k1 * a.b + k2 * b.b);
    *c1 = a.rgb;
}

void TDeposit::ClearParticle()
{
    for (int i = 0; i < m_count; i++) {
        m_particle[i].x = -10.0;
        m_particle[i].y = -10.0;
    }
    m_count = 0;
    m_clear = true;
}

/* ---- the buttons of the droppers and burettes ---- */

/* The liquid that the dropper's end is in; moveMol: what the dropper holds. */
int ControlButton::findXiQuObject()
{
    moveMol = 0;
#define IN_X(l, r) (dot_x > (l) && dot_x < (r))
#define IN_LIQUID (dot_y > BOTTOM(i) - myrq[i]->d48 && dot_y < BOTTOM(i))
#define SUM_YETI \
    for (int j = 0; j < myrq[adjust_no]->yp_count; j++) { \
        if (myrq[adjust_no]->yp[j] && myrq[adjust_no]->yp[j]->wutai == 2) \
            moveMol += myrq[adjust_no]->d1456[j]; \
    } \
    return i;
    for (int i = 0; i < myrq_count; i++) {
        switch (myrq[i]->w8) {
        case 101:
            if (myrq[i]->w12 == 0 && IN_X(myrq[i]->x - 7, myrq[i]->x + 7) && IN_LIQUID) {
                SUM_YETI
            }
            break;
        case 102:
            if (IN_X(myrq[i]->x - myrq_bitmap[i]->width() / 2 + 7, myrq[i]->x + myrq_bitmap[i]->width() / 2 - 2) && IN_LIQUID) {
                SUM_YETI
            }
            break;
        case 103:
            if (((IN_X(myrq[i]->x - 5, myrq[i]->x + 5) && myrq[i]->w12 == 100) ||
                 (IN_X(myrq[i]->x - 7, myrq[i]->x + 7) && myrq[i]->w12 == 250)) && IN_LIQUID) {
                SUM_YETI
            }
            break;
        case 104:
            if (IN_X(myrq[i]->x - 5, myrq[i]->x + 5) && IN_LIQUID) {
                SUM_YETI
            }
            break;
        case 105:
            if (IN_X(myrq[i]->x - 5, myrq[i]->x + 5) && IN_LIQUID) {
                SUM_YETI
            }
            break;
        case 107:
            if (IN_X(myrq[i]->x - 7, myrq[i]->x + 7) && IN_LIQUID) {
                SUM_YETI
            }
            break;
        case 201:
            if (IN_X(myrq[i]->x - 7, myrq[i]->x + 7) && IN_LIQUID) {
                SUM_YETI
            }
            break;
        case 202:
            if (IN_X(myrq[i]->x - 5, myrq[i]->x + 5) && IN_LIQUID) {
                SUM_YETI
            }
            break;
        }
    }
    return -1;
}

/* ---- pouring and dripping ---- */

/* Where the liquid of container no leaves it. */
void QingDao::setDotXY(int no)
{
    dot_x = myrq[no]->x - myrq_bitmap[no]->width() / 2;
    dot_y = myrq[no]->y + myrq_bitmap[no]->height() / 2;
    switch (myrq[no]->w8) {
    case 101:
    case 121:
        break;
    case 102:
    case 106:
        dot_x += 1;
        dot_y -= 1;
        break;
    case 103:
        if (myrq[no]->w12 == 100) {
            dot_x += 12;
            dot_y -= 14;
        } else {
            dot_x += 16;
            dot_y -= 20;
        }
        break;
    case 104:
        dot_x += 9;
        dot_y -= 15;
        break;
    case 105:
        dot_x += 9;
        dot_y -= 14;
        break;
    case 201:
    case 202:
        dot_x += 2;
        dot_y -= 7;
        break;
    case 207:
        dot_x = myrq[no]->x - 2;
        break;
    case 209:
        dot_x = myrq[no]->x - 1;
        break;
    case 311:
        dot_x = myrq[no]->x + myrq[no]->w68;
        dot_y = myrq[no]->y + myrq[no]->w72;
        break;
    default:
        dot_x = myrq[no]->x;
        break;
    }
}

/* 吸取: the dropper fills up to 5 ml. */
void ControlButton::doXiQu()
{
    moveMol = 0;
    int i = findXiQuObject();
    if (i >= 0)
        deal_send_yeti(i, adjust_no, 5.0 - moveMol);
}

/* The height h of the liquid in container i, and where its surface y is at x. Note: 209 and 210 take the
 * picture height of no, not of i (as in the vendor program). */
void QingDao::getYetiHeightY(int no, int i, int x, double& h, int& y)
{
    double v;
    if (myrq[i]->d17976 > myrq[i]->d40)
        v = myrq[i]->d40;
    else
        v = myrq[i]->d17976;
    y = 0;
    h = 0;
    switch (myrq[i]->w8) {
    case 101:
        h = v / myrq[i]->d40 * myrq_bitmap[i]->height();
        y = (int)(BOTTOM(i) - h);
        if (h < 3.0)
            y -= 3;
        break;
    case 102:
    case 107:
    case 121:
    case 201:
    case 202:
        h = v / myrq[i]->d40 * myrq_bitmap[i]->height();
        y = (int)(BOTTOM(i) - h);
        break;
    case 103:
    case 104:
    case 105:
        h = myrq_bitmap[i]->height() - pow((myrq[i]->d40 - v) / myrq[i]->d40, 1.0 / 3.0) * myrq_bitmap[i]->height();
        y = (int)(BOTTOM(i) - h);
        break;
    case 209:
        {
            double v1;
            if (v > 50.0)
                v1 = 0;
            else
                v1 = 50.0 - v;
            h = (pow((myrq[i]->d40 - v1) / myrq[i]->d40, 1.0 / 3.0) * 25.0 + 30.0) * (myrq_bitmap[no]->height() / 57.0);
            y = (int)(BOTTOM(i) - h);
            int w = (int)(myrq_bitmap[i]->width() * 0.125);
            int h1 = (int)(myrq_bitmap[i]->height() * 0.46);
            int w1 = myrq_bitmap[i]->width() / 2;
            int k;
            if (x < myrq[i]->x - w / 2) {
                if (x > myrq[i]->x - w1)
                    k = h1 * (x - (myrq[i]->x - w1)) / (w1 - w / 2);
                else
                    k = 0;
            } else if (x > myrq[i]->x + w / 2) {
                if (x < myrq[i]->x + w1)
                    k = h1 * (myrq[i]->x + w1 - x) / (w1 - w / 2);
                else
                    k = 0;
            } else {
                k = h1;
            }
            if (myrq[i]->y - myrq_bitmap[i]->height() / 2 + k < y)
                y = myrq[i]->y - myrq_bitmap[i]->height() / 2 + k;
        }
        break;
    case 210:
        h = (v / 5.0 * 2.0 + 76.0) * (myrq_bitmap[no]->height() / 98.0);
        y = (int)(BOTTOM(i) - h);
        break;
    }
}

/* The jet under a funnel, from y to the surface below. */
void QingDao::drawLouDian(int no, VLPainter& p, int y)
{
    int y1 = 0;
    double h = 0;
    uint color;
    if (myrq[no]->d17976 > 1e-10 || (myrq[no]->w8 == 311 && myrq[no]->w80 == 1)) {
        if (myrq[no]->w8 == 311)
            color = myrq[no]->w156[0];
        else
            color = get_myrq_yeti_col(no, 1);
        getYetiHeightY(no, dot_i, dot_x, h, y1);
        if (y < y1) {
            p.setPen(QColor(color));
            p.drawLine(dot_x, y, dot_x, y1);
        }
    }
}

/* The jet out of the tilted container no. */
void QingDao::drawRq(int no, VLPainter& p)
{
    COLOR_RGB c;
    int y = 0;
    double h = 0;
    if (myrq[no]->d17976 > 1e-10) {
        c.rgb = get_myrq_yeti_col(no, 1);
        getYetiHeightY(no, dot_i, dot_x, h, y);
        if (myrq[dot_i]->w8 == 311) {
            if (myrq[dot_i]->w56 != 1)
                return;
            if (myrq[dot_i]->y + myrq[dot_i]->w72 < myrq[dot_i]->w88) {
                c.r = (uint)(c.r * 0.8);
                c.g = (uint)(c.g * 0.8);
                uchar b = (uint)(c.b * 0.8);
                c.b = b;
                p.setPen(QColor(c.rgb));
                p.moveTo(dot_x, dot_y);
                p.lineTo(myrq[dot_i]->x + myrq[dot_i]->w68, myrq[dot_i]->y + myrq[dot_i]->w72);
                p.setPen(Qt::DotLine);
                p.setPen(QColor((c.r + 510) / 3, (c.g + 510) / 3, (b + 510) / 3));
                p.moveTo(dot_x + myrq[no]->w18008 / 2 + 1, dot_y + myrq[no]->w18008 + 2);
                p.lineTo(myrq[dot_i]->x + myrq[dot_i]->w68 + 1, myrq[dot_i]->y + myrq[dot_i]->w72 + 2);
                myrq[no]->w18008++;
                if (myrq[no]->w18008 >= 8)
                    myrq[no]->w18008 = 0;
                p.setPen(Qt::SolidLine);
            } else {
                double h1 = myrq[dot_i]->y + myrq[dot_i]->w72 - myrq[dot_i]->w88;
                c.r = (uint)(c.r * 0.8);
                c.g = (uint)(c.g * 0.8);
                uchar b = (uint)(c.b * 0.8);
                c.b = b;
                p.setPen(QColor(c.rgb));
                p.moveTo(dot_x, dot_y);
                p.lineTo((int)(myrq[dot_i]->x + myrq[dot_i]->w68 + h1 * tan(-20.0 / 180.0 * PI)),
                         (int)(myrq[dot_i]->y + myrq[dot_i]->w72 - h1));
                p.setPen(Qt::DotLine);
                p.setPen(QColor((c.r + 510) / 3, (c.g + 510) / 3, (b + 510) / 3));
                p.moveTo(dot_x + myrq[no]->w18008 / 2 + 1, dot_y + myrq[no]->w18008 + 2);
                p.lineTo((int)(myrq[dot_i]->x + myrq[dot_i]->w68 + 1 + h1 * tan(-20.0 / 180.0 * PI)),
                         (int)(myrq[dot_i]->y + myrq[dot_i]->w72 + 2 - h1));
                myrq[no]->w18008++;
                if (myrq[no]->w18008 >= 8)
                    myrq[no]->w18008 = 0;
                p.setPen(Qt::SolidLine);
            }
        } else {
            p.setPen(QColor(c.rgb));
            p.moveTo(dot_x, dot_y);
            p.lineTo(dot_x, y);
            p.setPen(Qt::DotLine);
            p.setPen(QColor((c.r + 510) / 3, (c.g + 510) / 3, (c.b + 510) / 3));
            p.moveTo(dot_x - 2, dot_y + myrq[no]->w18008);
            p.lineTo(dot_x - 2, y);
            p.moveTo(dot_x + 1, dot_y + myrq[no]->w18008 + 4);
            p.lineTo(dot_x + 1, y);
            myrq[no]->w18008++;
            if (myrq[no]->w18008 >= 8)
                myrq[no]->w18008 = 0;
            p.setPen(Qt::SolidLine);
        }
    }
}

/* The point is deeper in container k than in those before. */
#define IN_Y(t, b) (y > (t) && y < (b))
#define TAKE \
    if (y - top > d) { \
        i = k; \
        d = y - top; \
    }

/* The container i under (x, y), d below its top; the one with the highest d wins. all: tilted ones too, but
 * only those that a dropper goes into. */
void QingDao::findDotObject(int no, int x, int y, int& i, int& d, bool all)
{
    i = -1;
    d = 0;
    for (int k = 0; k < myrq_count; k++) {
        if (!all && (myrq[k]->w24 == 1 || myrq[k]->w24 == 2))
            continue;
        int w = myrq_bitmap[k]->width();
        int h = myrq_bitmap[k]->height();
        int top = myrq[k]->y - h / 2 - 50;
        int bottom = myrq[k]->y + h / 2 - 3;
        switch (myrq[k]->w8) {
        case 101:
            if (myrq[k]->w12 == 0) {
                if (x > myrq[k]->x - w * 7 / 18 && x < myrq[k]->x + w * 7 / 18 && IN_Y(top, bottom)) {
                    TAKE
                }
            } else if (!all && myrq[k]->w12 == 45) {
                if (x > myrq[k]->x + 24 && x < myrq[k]->x + 36 && IN_Y(top, myrq[k]->y - h / 2 + 13)) {
                    TAKE
                }
            }
            break;
        case 102:
            if (x > myrq[k]->x - w / 2 + 7 && x < myrq[k]->x + w / 2 - 2 && IN_Y(top, bottom)) {
                TAKE
            }
            break;
        case 103:
            if (myrq[k]->w12 == 100) {
                if (x > myrq[k]->x - w * 5 / 43 && x < myrq[k]->x + w * 5 / 43 && IN_Y(top, bottom)) {
                    TAKE
                }
            } else if (myrq[k]->w12 == 250) {
                if (x > myrq[k]->x - w * 7 / 58 && x < myrq[k]->x + w * 7 / 58 && IN_Y(top, bottom)) {
                    TAKE
                }
            }
            break;
        case 104:
            if (x > myrq[k]->x - w * 5 / 44 && x < myrq[k]->x + w * 5 / 44 && IN_Y(top, bottom)) {
                TAKE
            }
            break;
        case 105:
            if (x > myrq[k]->x - w * 5 / 43 && x < myrq[k]->x + w * 5 / 43 && IN_Y(top, bottom)) {
                TAKE
            }
            break;
        case 107:
            if (x > myrq[k]->x - w * 7 / 36 && x < myrq[k]->x + w * 7 / 36 && IN_Y(top, bottom)) {
                TAKE
            }
            break;
        case 121:
            if (!all && x > myrq[k]->x - w / 2 && x < myrq[k]->x + w / 2 && IN_Y(top, bottom)) {
                TAKE
            }
            break;
        case 201:
            if (x > myrq[k]->x - w * 7 / 30 && x < myrq[k]->x + w * 7 / 30 && IN_Y(top, bottom)) {
                TAKE
            }
            break;
        case 202:
            if (x > myrq[k]->x - w / 6 && x < myrq[k]->x + w / 6 && IN_Y(top, bottom)) {
                TAKE
            }
            break;
        case 209:
            if (!all && x > myrq[k]->x - w / 2 && x < myrq[k]->x + w / 2 && IN_Y(top, myrq[k]->y - h / 2 + 5)) {
                if (y - (myrq[k]->y - h / 2) + 50 > d) {
                    d = y - (myrq[k]->y - h / 2);
                    i = k;
                }
            }
            break;
        case 210:
            if (!all && x > myrq[k]->x - 10 && x < myrq[k]->x + 10 && IN_Y(top, bottom)) {
                TAKE
            }
            break;
        case 311:
            if (!all && myrq[k]->w12 == 2) {
                int key = myrq[k]->w56;
                if (key != 1)
                    break;
                /* on the glass rod: from (w60, w64) to (w68, w72) */
                double d1 = sqrt((double)(x - (myrq[k]->x + myrq[k]->w60)) * (double)(x - (myrq[k]->x + myrq[k]->w60)) +
                                 (double)(y - (myrq[k]->y + myrq[k]->w64)) * (double)(y - (myrq[k]->y + myrq[k]->w64)));
                double d2 = sqrt((double)(x - (myrq[k]->x + myrq[k]->w68)) * (double)(x - (myrq[k]->x + myrq[k]->w68)) +
                                 (double)(y - (myrq[k]->y + myrq[k]->w72)) * (double)(y - (myrq[k]->y + myrq[k]->w72)));
                double d3 = sqrt((double)(myrq[k]->w60 - myrq[k]->w68) * (double)(myrq[k]->w60 - myrq[k]->w68) +
                                 (double)(myrq[k]->w64 - myrq[k]->w72) * (double)(myrq[k]->w64 - myrq[k]->w72));
                if (fabs(d1 + d2 - d3) <= 2.0 && myrq[no]->d17976 >= 1e-10) {
                    d = 1000;
                    i = k;
                    myrq[k]->w80 = key;
                    myrq[k]->w116 = y;
                    myrq[k]->w112 = x;
                }
            }
            break;
        }
    }
}

/* What the tilted container no pours into. */
void QingDao::getDot2(int no)
{
    setDotXY(no);
    findDotObject(no, dot_x, dot_y, dot_i, dot_d, false);
}

/* The tilted containers pour. */
void QingDao::dealDao()
{
    for (int i = 0; i < myrq_count; i++) {
        if (myrq[i]->w24 == 2) {
            getDot2(i);
            if (dot_i != -1) {
                deal_send_yeti(i, dot_i, step_t * 0.25 / 0.01);
                if (myrq[i]->d17976 < 1e-10)
                    deal_send_guti(i, dot_i, step_t * 0.25 / 0.01);
            }
        }
    }
}

void ControlButton::findDianDiObject()
{
    QingDao::findDotObject(adjust_no, dot_x, dot_y, dot_i, dot_d, true);
}

/* A drop at (x, y), shown at once. */
void ControlButton::drawDot(int x, int y, int color)
{
    if (s_pCanvas) {
        *s_pCanvas = s_imgCanvasBak;
        VLPainter* p = new VLPainter(s_pCanvas);
        if (p) {
            p->setBrush(QColor(color));
            p->setPen(QColor(color / 2));
            p->drawEllipse(x, y, 3, 5);
        }
        p->end();
        delete p;
        s_pWidget->repaint(0, 0, s_pWidget->width(), s_pWidget->height(), false);
    }
}

/* A drop falls to the surface. */
void ControlButton::drawDianDi()
{
    int no = adjust_no;
    if (myrq[no]->d17976 > 1e-10) {
        int color = get_myrq_yeti_col(no, 1);
        double h;
        QingDao::getYetiHeightY(no, dot_i, dot_x, h, yeti_y);
        double t = 0;
        while (1) {
            double s = t * (t * 0.5) * 0.2;
            drawDot(dot_x - 1, (int)(s + dot_y - 3.0), color);
            if (s > yeti_y - dot_y)
                break;
            t += 0.12;
        }
    }
}

/* 点滴: a drop of moveMol ml. */
void ControlButton::doDianDi()
{
    findDianDiObject();
    if (dot_i != -1) {
        drawDianDi();
        deal_send_yeti(adjust_no, dot_i, moveMol);
    }
}

/* The separating funnel (分液漏斗): open, closed, one drop. */
void ControlButton::dealFen()
{
    moveMol = 1.0;
    if (adjust_in == 1) {
        myrq[adjust_no]->w104 = 0;
    } else if (adjust_in == 2) {
        myrq[adjust_no]->w104 = 1;
    } else if (adjust_in == 3) {
        myrq[adjust_no]->w104 = 1;
        dot_x = myrq[adjust_no]->x;
        dot_y = BOTTOM(adjust_no);
        doDianDi();
    }
}

/* The burette for alkalis (碱式滴定管). */
void ControlButton::dealJian()
{
    moveMol = 0.25;
    if (adjust_in == 1) {
        myrq[adjust_no]->w104 = 0;
    } else if (adjust_in == 2) {
        myrq[adjust_no]->w104 = 1;
    } else if (adjust_in == 3) {
        myrq[adjust_no]->w104 = 1;
        dot_x = myrq[adjust_no]->x;
        dot_y = BOTTOM(adjust_no);
        doDianDi();
    }
}

/* The burette for acids (酸式滴定管). */
void ControlButton::dealSuan()
{
    moveMol = 0.25;
    if (adjust_in == 1) {
        myrq[adjust_no]->w104 = 0;
    } else if (adjust_in == 2) {
        myrq[adjust_no]->w104 = 1;
    } else if (adjust_in == 3) {
        myrq[adjust_no]->w104 = 1;
        dot_x = myrq[adjust_no]->x - 2;
        dot_y = BOTTOM(adjust_no);
        doDianDi();
    }
}

/* The dropper (胶头滴管): fill, one drop. */
void ControlButton::dealJiao()
{
    dot_x = myrq[adjust_no]->x;
    dot_y = BOTTOM(adjust_no);
    if (adjust_in == 1) {
        doXiQu();
    } else if (adjust_in == 2) {
        moveMol = 0.5;
        doDianDi();
    }
}

/* A control button of the selected container was pressed. */
void ControlButton::deal(QWidget* widget, QPixmap& canvas)
{
    s_pWidget = widget;
    s_pCanvas = &canvas;
    s_imgCanvasBak = canvas;
    if (adjust_key == 204)
        dealJiao();
    else if (adjust_key == 207)
        dealSuan();
    else if (adjust_key == 208)
        dealJian();
    else if (adjust_key == 211)
        dealFen();
    canvas = s_imgCanvasBak;
}

/* n solids falling from (x, y); size: how much of each, which decides how many particles get its colour. */
void TDeposit::CreateParticle(uint* color, double* size, int n, int x, int y)
{
    static int num[100];
    uint colors[100];
    int i;
    if (m_count < 200) {
        int old = m_count;
        int count = 0;
        double total = 0;
        for (i = 0; i < n; i++) {
            count += size[i];
            total += size[i];
        }
        int end = old + count;
        if (end > 400)
            qWarning("CreateParticle11111, range over DEPOSIT_PARTICLE_MAX_NUM", count);
        for (i = 0; i < n; i++)
            num[i] = (int)(size[i] * 100.0 / total);
        int start = 0;
        int k = 0;
        for (i = 0; i < n; i++) {
            k += num[i];
            for (int j = start; j < k; j++)
                colors[j] = color[i];
            start = k;
        }
        for (i = old; i < end; i++) {
            m_particle[i].x = x;
            m_particle[i].y = y;
            m_particle[i].speed = (random(2) * 0.25 + 1.1) / 3.0;
            m_particle[i].angle = random(5) * (30.0 / 180.0) * -PI - 70.0 / 180.0 * PI;
            m_particle[i].turn = random(3) / -40.0 - 0.025;
            m_particle[i].life = 0.35;
            m_particle[i].fade = (random(2) + random(2) - random(2) + random(2)) / 320.0 + 0.01;
            m_particle[i].no = random(100);
            m_particle[i].color = colors[m_particle[i].no];
            m_particle[i].life0 = m_particle[i].life;
            m_particle[i].r = 6.0;
            m_count++;
            COLOR_RGB c;
            c.rgb = m_particle[i].color;
            c.b = (uint)(c.b * 0.8);
            c.g = (uint)(c.g * 0.8);
            c.r = (uint)(c.r * 0.8);
            m_particle[i].color = c.rgb;
        }
        m_active = true;
    }
}

void TDeposit::ChangeBackColor(uint color)
{
    m_backcolor = color;
    m_image.setAlphaBuffer(false);
    m_image.fill(m_backcolor);
    if (doing_key == 0)
        m_image1.fill(m_backcolor);
}

/* ---- lines ---- */

/* A line with soft edges (anti-aliased): pal goes from color to a brighter one, each point is shared by two
 * pixels and mixed with a white background. */
void Lines(VLPainter& p, double x1, double y1, double x2, double y2, uint color)
{
    if ((x1 < 0 && x2 < 0) || (y1 < 0 && y2 < 0) || (x1 > 1200 && x2 > 1200) || (y1 > 1200 && y2 > 1200))
        return;
    QPen pen = p.pen();
    p.setPen(QColor(color));
    if (fabs(x1 - x2) < 0.5) {
        p.moveTo((int)x1, (int)y1);
        p.lineTo((int)x2, (int)y2);
        p.setPen(pen);
        return;
    }
    if (fabs(y1 - y2) < 0.5) {
        p.moveTo((int)x1, (int)y1);
        p.lineTo((int)x2, (int)y2);
        p.setPen(pen);
        return;
    }
    static COLOR_RGB pal[256];
    static COLOR_RGB c1, c2, res1, res2, from, to, back1, back2, col, light;
    col.rgb = color;
    if (col.r + 100 < 255)
        light.r = col.r + 100;
    else
        light.r = 255;
    if (col.g + 100 < 255)
        light.g = col.g + 100;
    else
        light.g = 255;
    if (col.b + 100 < 255)
        light.b = col.b + 100;
    else
        light.b = 255;
    to = light;
    from.rgb = color;
    int i;
    for (i = 0; i < 256; i++) {
        pal[i].r = (uint)((to.r - from.r) / 255.0 * i + from.r);
        pal[i].g = (uint)((to.g - from.g) / 255.0 * i + from.g);
        pal[i].b = (uint)((to.b - from.b) / 255.0 * i + from.b);
    }
    double k = fabs(y2 - y1) / fabs(x2 - x1);
    if (k <= 1.0) {
        double slope = (y2 - y1) / fabs(x2 - x1);
        {
            double fx = x1 - (int)x1;
            double fy = y1 - (int)y1;
            double k1 = fx * fy;
            double k3 = (1.0 - fx) * (1.0 - fy);
            double k2 = fx * (1.0 - fy);
            double k4 = (1.0 - fx) * fy;
            COLOR_RGB e1 = pal[(int)(k1 * -255 + 255)];
            COLOR_RGB e2 = pal[(int)(k2 * -255 + 255)];
            COLOR_RGB e3 = pal[(int)(k3 * -255 + 255)];
            COLOR_RGB e4 = pal[(int)(k4 * -255 + 255)];
            COLOR_RGB b1, b2, b3, b4;
            b1.rgb = b2.rgb = b3.rgb = b4.rgb = 0xffffff;
            k1 += 0.1;
            k2 += 0.1;
            if (k1 > 1.0)
                k1 = 0.9;
            if (k2 > 1.0)
                k2 = 0.9;
            e1.r = (uint)(k1 * e1.r + (1.0 - k1) * b1.r);
            e1.g = (uint)(k1 * e1.g + (1.0 - k1) * b1.g);
            e1.b = (uint)(k1 * e1.b + (1.0 - k1) * b1.b);
            e2.r = (uint)(k2 * e2.r + (1.0 - k2) * b2.r);
            e2.g = (uint)(k2 * e2.g + (1.0 - k2) * b2.g);
            e2.b = (uint)(k2 * e2.b + (1.0 - k2) * b2.b);
            e3.r = (uint)(k2 * e3.r + (1.0 - k2) * b3.r);
            e3.g = (uint)(k2 * e3.g + (1.0 - k2) * b3.g);
            e3.b = (uint)(k2 * e3.b + (1.0 - k2) * b3.b);
            e4.r = (uint)(k2 * e4.r + (1.0 - k2) * b4.r);
            e4.g = (uint)(k2 * e4.g + (1.0 - k2) * b4.g);
            e4.b = (uint)(k2 * e4.b + (1.0 - k2) * b4.b);
            p.setPen(QColor(e1.rgb));
            p.drawPoint((int)(x1), (int)(y1 + 0.5));
            p.setPen(QColor(e2.rgb));
            p.drawPoint((int)(x1), (int)(y1));
            p.setPen(QColor(e3.rgb));
            p.drawPoint((int)(x1 + 0.5), (int)(y1 + 0.5));
            p.setPen(QColor(e4.rgb));
            p.drawPoint((int)(x1 + 0.5), (int)(y1));
        }
        {
            double fx = x2 - (int)x2;
            double fy = y2 - (int)y2;
            double k1 = fx * fy;
            double k3 = (1.0 - fx) * (1.0 - fy);
            double k2 = fx * (1.0 - fy);
            double k4 = (1.0 - fx) * fy;
            COLOR_RGB e1 = pal[(int)(k1 * -255 + 255)];
            COLOR_RGB e2 = pal[(int)(k2 * -255 + 255)];
            COLOR_RGB e3 = pal[(int)(k3 * -255 + 255)];
            COLOR_RGB e4 = pal[(int)(k4 * -255 + 255)];
            COLOR_RGB b1, b2, b3, b4;
            b1.rgb = b2.rgb = b3.rgb = b4.rgb = 0xffffff;
            k1 += 0.1;
            k2 += 0.1;
            if (k1 > 1.0)
                k1 = 0.9;
            if (k2 > 1.0)
                k2 = 0.9;
            e1.r = (uint)(k1 * e1.r + (1.0 - k1) * b1.r);
            e1.g = (uint)(k1 * e1.g + (1.0 - k1) * b1.g);
            e1.b = (uint)(k1 * e1.b + (1.0 - k1) * b1.b);
            e2.r = (uint)(k2 * e2.r + (1.0 - k2) * b2.r);
            e2.g = (uint)(k2 * e2.g + (1.0 - k2) * b2.g);
            e2.b = (uint)(k2 * e2.b + (1.0 - k2) * b2.b);
            e3.r = (uint)(k2 * e3.r + (1.0 - k2) * b3.r);
            e3.g = (uint)(k2 * e3.g + (1.0 - k2) * b3.g);
            e3.b = (uint)(k2 * e3.b + (1.0 - k2) * b3.b);
            e4.r = (uint)(k2 * e4.r + (1.0 - k2) * b4.r);
            e4.g = (uint)(k2 * e4.g + (1.0 - k2) * b4.g);
            e4.b = (uint)(k2 * e4.b + (1.0 - k2) * b4.b);
            p.setPen(QColor(e1.rgb));
            p.drawPoint((int)(x2), (int)(y2 + 0.5));
            p.setPen(QColor(e2.rgb));
            p.drawPoint((int)(x2), (int)(y2));
            p.setPen(QColor(e3.rgb));
            p.drawPoint((int)(x2 + 0.5), (int)(y2 + 0.5));
            p.setPen(QColor(e4.rgb));
            p.drawPoint((int)(x2 + 0.5), (int)(y2));
        }
        for (i = 1; i < fabs(x2 - x1); i++) {
            static double x, y;
            static int yi1, yi;
            static double f, f1, w1, w2;
            static int i1, i2;
            if (x1 < x2)
                x = x1 + i;
            else
                x = x1 - i;
            back1.rgb = 0xffffff;
            back2.rgb = 0xffffff;
            y = y1 + slope * i;
            yi1 = (int)(y + 1.0);
            yi = (int)y;
            f = y - yi;
            f1 = 1.0 - f;
            i1 = (int)(f * -255 + 255);
            i2 = (int)(f * 255);
            c1 = pal[i1];
            c2 = pal[i2];
            w1 = f + 0.1;
            w2 = f1 + 0.1;
            if (w1 > 1.0)
                w1 = 0.9;
            if (w2 > 1.0)
                w2 = 0.9;
            res1.r = (uint)(c1.r * w1 + back1.r * (1.0 - w1));
            res1.g = (uint)(c1.g * w1 + back1.g * (1.0 - w1));
            res1.b = (uint)(c1.b * w1 + back1.b * (1.0 - w1));
            res2.r = (uint)(c2.r * w2 + back2.r * (1.0 - w2));
            res2.g = (uint)(c2.g * w2 + back2.g * (1.0 - w2));
            res2.b = (uint)(c2.b * w2 + back2.b * (1.0 - w2));
            p.setPen(QColor(res1.rgb));
            p.drawPoint((int)x, yi1);
            p.setPen(QColor(res2.rgb));
            p.drawPoint((int)x, yi);
        }
    }
    if (k > 1.0) {
        double slope = fabs(y2 - y1) / (x2 - x1);
        {
            double fx = x1 - (int)x1;
            double fy = y1 - (int)y1;
            double k1 = fx * fy;
            double k3 = (1.0 - fx) * (1.0 - fy);
            double k2 = fx * (1.0 - fy);
            double k4 = (1.0 - fx) * fy;
            COLOR_RGB e1 = pal[(int)(k1 * -255 + 255)];
            COLOR_RGB e2 = pal[(int)(k2 * -255 + 255)];
            COLOR_RGB e3 = pal[(int)(k3 * -255 + 255)];
            COLOR_RGB e4 = pal[(int)(k4 * -255 + 255)];
            COLOR_RGB b1, b2, b3, b4;
            b1.rgb = b2.rgb = b3.rgb = b4.rgb = 0xffffff;
            k1 += 0.1;
            k2 += 0.1;
            if (k1 > 1.0)
                k1 = 0.9;
            if (k2 > 1.0)
                k2 = 0.9;
            e1.r = (uint)(k1 * e1.r + (1.0 - k1) * b1.r);
            e1.g = (uint)(k1 * e1.g + (1.0 - k1) * b1.g);
            e1.b = (uint)(k1 * e1.b + (1.0 - k1) * b1.b);
            e2.r = (uint)(k2 * e2.r + (1.0 - k2) * b2.r);
            e2.g = (uint)(k2 * e2.g + (1.0 - k2) * b2.g);
            e2.b = (uint)(k2 * e2.b + (1.0 - k2) * b2.b);
            e3.r = (uint)(k2 * e3.r + (1.0 - k2) * b3.r);
            e3.g = (uint)(k2 * e3.g + (1.0 - k2) * b3.g);
            e3.b = (uint)(k2 * e3.b + (1.0 - k2) * b3.b);
            e4.r = (uint)(k2 * e4.r + (1.0 - k2) * b4.r);
            e4.g = (uint)(k2 * e4.g + (1.0 - k2) * b4.g);
            e4.b = (uint)(k2 * e4.b + (1.0 - k2) * b4.b);
            p.setPen(QColor(e1.rgb));
            p.drawPoint((int)(x1), (int)(y1 + 0.5));
            p.setPen(QColor(e2.rgb));
            p.drawPoint((int)(x1), (int)(y1));
            p.setPen(QColor(e3.rgb));
            p.drawPoint((int)(x1 + 0.5), (int)(y1 + 0.5));
            p.setPen(QColor(e4.rgb));
            p.drawPoint((int)(x1 + 0.5), (int)(y1));
        }
        {
            double fx = x2 - (int)x2;
            double fy = y2 - (int)y2;
            double k1 = fx * fy;
            double k3 = (1.0 - fx) * (1.0 - fy);
            double k2 = fx * (1.0 - fy);
            double k4 = (1.0 - fx) * fy;
            COLOR_RGB e1 = pal[(int)(k1 * -255 + 255)];
            COLOR_RGB e2 = pal[(int)(k2 * -255 + 255)];
            COLOR_RGB e3 = pal[(int)(k3 * -255 + 255)];
            COLOR_RGB e4 = pal[(int)(k4 * -255 + 255)];
            COLOR_RGB b1, b2, b3, b4;
            b1.rgb = b2.rgb = b3.rgb = b4.rgb = 0xffffff;
            k1 += 0.1;
            k2 += 0.1;
            if (k1 > 1.0)
                k1 = 0.9;
            if (k2 > 1.0)
                k2 = 0.9;
            e1.r = (uint)(k1 * e1.r + (1.0 - k1) * b1.r);
            e1.g = (uint)(k1 * e1.g + (1.0 - k1) * b1.g);
            e1.b = (uint)(k1 * e1.b + (1.0 - k1) * b1.b);
            e2.r = (uint)(k2 * e2.r + (1.0 - k2) * b2.r);
            e2.g = (uint)(k2 * e2.g + (1.0 - k2) * b2.g);
            e2.b = (uint)(k2 * e2.b + (1.0 - k2) * b2.b);
            e3.r = (uint)(k2 * e3.r + (1.0 - k2) * b3.r);
            e3.g = (uint)(k2 * e3.g + (1.0 - k2) * b3.g);
            e3.b = (uint)(k2 * e3.b + (1.0 - k2) * b3.b);
            e4.r = (uint)(k2 * e4.r + (1.0 - k2) * b4.r);
            e4.g = (uint)(k2 * e4.g + (1.0 - k2) * b4.g);
            e4.b = (uint)(k2 * e4.b + (1.0 - k2) * b4.b);
            p.setPen(QColor(e1.rgb));
            p.drawPoint((int)(x2), (int)(y2 + 0.5));
            p.setPen(QColor(e2.rgb));
            p.drawPoint((int)(x2), (int)(y2));
            p.setPen(QColor(e3.rgb));
            p.drawPoint((int)(x2 + 0.5), (int)(y2 + 0.5));
            p.setPen(QColor(e4.rgb));
            p.drawPoint((int)(x2 + 0.5), (int)(y2));
        }
        for (i = 1; i <= fabs(y2 - y1); i++) {
            static double x, y;
            static int xi1, xi;
            static double f, f1, w1, w2;
            static int i1, i2;
            static int oldx, oldy, oldx1, oldy1;
            if (y1 < y2)
                y = y1 + i;
            else
                y = y1 - i;
            back1.rgb = 0xffffff;
            back2.rgb = 0xffffff;
            x = x1 + i / slope;
            xi1 = (int)(x - 1.0);
            xi = (int)x;
            f = x - xi;
            f1 = 1.0 - f;
            i1 = (int)(f * -255 + 255);
            i2 = (int)(f * 255);
            c1 = pal[i1];
            c2 = pal[i2];
            w1 = f + 0.1;
            w2 = f1 + 0.1;
            if (w1 > 1.0)
                w1 = 0.9;
            if (w2 > 1.0)
                w2 = 0.9;
            res1.r = (uint)(c1.r * w1 + back1.r * (1.0 - w1));
            res1.g = (uint)(c1.g * w1 + back1.g * (1.0 - w1));
            res1.b = (uint)(c1.b * w1 + back1.b * (1.0 - w1));
            res2.r = (uint)(c2.r * w2 + back2.r * (1.0 - w2));
            res2.g = (uint)(c2.g * w2 + back2.g * (1.0 - w2));
            res2.b = (uint)(c2.b * w2 + back2.b * (1.0 - w2));
            p.setPen(QColor(res1.rgb));
            p.drawPoint(xi, (int)y);
            p.setPen(QColor(res2.rgb));
            p.drawPoint(xi1, (int)y);
            oldx = xi;
            oldy = (int)y;
            oldx1 = xi1;
            oldy1 = (int)y;
        }
    }
    p.setPen(QColor(color));
    p.Rectangle(-3, -3, -1, -1);
    p.setPen(pen);
}

/* A tube of width w from (x1, y1) to (x2, y2). */
void Pipe(int w, VLPainter& p, double x1, double y1, double x2, double y2, uint color)
{
    QPen pen = p.pen();
    if (w > 1) {
        p.setPen(QColor(color));
        if (y1 == y2) {
            p.moveTo((int)x1, (int)y1);
            p.lineTo((int)x2, (int)y2);
            p.moveTo((int)x1, (int)(y1 + w));
            p.lineTo((int)x2, (int)(y2 + w));
            p.moveTo((int)x1, (int)y1);
            p.lineTo((int)x1, (int)(y1 + w));
            p.moveTo((int)x2, (int)y2);
            p.lineTo((int)x2, (int)(y2 + w));
            p.setPen(pen);
            return;
        } else if (x1 == x2) {
            p.moveTo((int)x1, (int)y1);
            p.lineTo((int)x2, (int)y2);
            p.moveTo((int)(x1 + w), (int)y1);
            p.lineTo((int)(x2 + w), (int)y2);
            p.moveTo((int)x1, (int)y1);
            p.lineTo((int)(x1 + w), (int)y1);
            p.moveTo((int)x2, (int)y2);
            p.lineTo((int)(x2 + w), (int)y2);
            p.setPen(pen);
            return;
        } else {
            double x3, y3, x4, y4;
            double a = atan(1.0 / (fabs(y1 - y2) / fabs(x1 - x2)));
            if (y1 > y2 && x1 < x2) {
                x3 = x1 - w * cos(a);
                y3 = y1 - w * sin(a);
                x4 = x2 - w * cos(a);
                y4 = y2 - w * sin(a);
            }
            if (y1 > y2 && x1 > x2) {
                x3 = x1 - w * cos(a);
                y3 = y1 + w * sin(a) + 0.5;
                x4 = x2 - w * cos(a);
                y4 = y2 + w * sin(a) + 0.5;
            }
            if (y1 < y2 && x1 < x2) {
                x3 = x1 + w * cos(a) + 0.5;
                y3 = y1 - w * sin(a);
                x4 = x2 + w * cos(a) + 0.5;
                y4 = y2 - w * sin(a);
            }
            if (y1 < y2 && x1 > x2) {
                x3 = x1 - w * cos(a);
                y3 = y1 - w * sin(a);
                x4 = x2 - w * cos(a);
                y4 = y2 - w * sin(a);
            }
            Lines(p, x1, y1, x2, y2, color);
            Lines(p, x3, y3, x4, y4, color);
            p.setPen(QColor(color));
            p.moveTo((int)x1, (int)y1);
            p.lineTo((int)x3, (int)y3);
            p.moveTo((int)x4, (int)y4);
            p.lineTo((int)x2, (int)y2);
        }
    } else {
        Lines(p, x1, y1, x2, y2, color);
    }
    p.setPen(pen);
}

/* Nobody calls it; name ours. Gives every pixel that is not transparent the opacity k (0..1). */
void setImageAlpha(QImage* image, double k)
{
    if (!image)
        return;
    if (k > 1.0)
        k = 1.0;
    else if (k < 0)
        k = 0;
    *image = image->convertDepth(32);
    image->setAlphaBuffer(true);
    uchar a = (uint)(k * 255.0);
    int w = image->width();
    int h = image->height();
    for (int i = 0; i < h; i++) {
        uchar* p = image->scanLine(i);
        for (int j = 0; j < w; j++) {
            if (p[3])
                p[3] = a;
            p += 4;
        }
    }
}

void TDeposit::MoveParticle()
{
    int i;
    if (m_stop)
        return;
    for (i = 0; i < m_count; i++) {
        if (m_particle[i].life <= 0) {
            for (int j = i; j < m_count - 1; j++)
                m_particle[j] = m_particle[j + 1];
            m_count--;
        }
    }
    int w = m_image.width();
    for (i = 0; i < m_count; i++) {
        m_particle[i].x += cos(m_particle[i].angle) * m_particle[i].speed;
        m_particle[i].y -= sin(m_particle[i].angle) * m_particle[i].speed;
        m_particle[i].angle += m_particle[i].turn;
        m_particle[i].life -= m_particle[i].fade;
        m_particle[i].y += random(5) / 13.0;
        if (m_particle[i].x - 1.0 < 0)
            m_particle[i].angle = PI - m_particle[i].angle;
        if (m_particle[i].y > m_image.height() - 1)
            m_particle[i].angle += PI / 2;
        if (m_particle[i].x + 1.0 > w)
            m_particle[i].angle = PI - m_particle[i].angle;
        if (m_particle[i].y < 1.0)
            m_particle[i].angle += PI / 2;
        m_particle[i].r += 0.2;
    }
}

void TBuble::Draw_Particle(VLPainter& p)
{
    int w = m_image.width();
    int h = m_image.height();
    for (int i = 0; i < m_count; i++) {
        if (m_particle[i].life <= 0)
            continue;
        {
            p.setPen(QColor(m_particle[i].color));
            if (m_particle[i].x - 1.0 < w && m_particle[i].y - 1.0 < h &&
                m_particle[i].x + 1.0 > 0 && m_particle[i].y + 1.0 > 0) {
                if (m_particle[i].size < 4) {
                    m_c.rgb = m_particle[i].color;
                    if (m_c.r + 30 > 255)
                        m_c.r = 255;
                    else
                        m_c.r += 30;
                    if (m_c.g + 30 > 255)
                        m_c.g = 255;
                    else
                        m_c.g += 30;
                    if (m_c.b + 30 > 255)
                        m_c.b = 255;
                    else
                        m_c.b += 30;
                    p.setPen(QColor(m_c.rgb));
                }
                if (m_particle[i].size == 1.0) {
                    p.setPen(QColor(m_c.rgb));
                    p.drawPoint((int)m_particle[i].x, (int)m_particle[i].y);
                } else {
                    p.setBrush(QBrush(Qt::white));
                    p.Ellipse((int)(m_particle[i].x - m_particle[i].size / 2.0),
                              (int)(m_particle[i].y - m_particle[i].size / 2.0),
                              (int)(m_particle[i].x + m_particle[i].size + 1.0),
                              (int)(m_particle[i].y + m_particle[i].size));
                }
            }
        }
    }
}

/* Every third call adds num bubbles, at a random place above y or at the end of a tube (fromx, fromy). */
void TBuble::CreateParticle(int x, int w, int y, int num, int speed, int size, int fromx, int fromy, int type)
{
    m_fromx = fromx;
    m_fromy = fromy;
    if (num < 0)
        num = 1;
    m_times++;
    if (m_count > 200 || m_count + num > 200) {
        qWarning("CreateParticle000, range over BUBLE_PARTICLE_MAX_NUM");
        return;
    }
    if (m_run && m_times % 3 == 0) {
        int end = m_count + num;
        if (size > 4)
            size = 4;
        for (int i = m_count; i < end; i++) {
            if (m_fromx || m_fromy) {
                m_particle[i].fromtube = true;
                m_particle[i].x = m_fromx + random(2) - random(2);
                m_particle[i].y = m_fromy + random(2) - random(2);
            } else {
                m_particle[i].fromtube = false;
                m_particle[i].x = x + random(m_rect.right() - m_rect.left() - x - 10);
                m_particle[i].y = m_rect.bottom() - m_rect.top() - y;
            }
            if (type == 1)
                m_particle[i].fromtube = false;
            m_particle[i].angle = random(3) * (10.0 / 180.0) * PI + 80.0 / 180.0 * PI;
            m_particle[i].turn = random(3) * (2.0 / 180.0) * PI + 358.0 / 180.0 * PI;
            m_particle[i].life = 1.0;
            m_particle[i].color = m_color;
            m_particle[i].life0 = 1.0;
            if (size > 0) {
                if (size < 4)
                    size = 2;
                m_particle[i].size = random(size) + 1;
                if (m_particle[i].size == 2)
                    m_particle[i].speed = speed / 2;
                if (m_particle[i].size > 2)
                    m_particle[i].speed = speed / m_particle[i].size;
                if (m_particle[i].size == 1)
                    m_particle[i].speed = speed;
                if (m_particle[i].speed == 0)
                    m_particle[i].speed = 1.0;
            } else {
                m_particle[i].size = 1;
                m_particle[i].speed = random(speed - 5) + 1;
            }
            m_count++;
        }
    }
}

/* ---- settling solids ---- */

TDeposit::TDeposit(QRect& rect)
{
    m_w38600 = 1;
    m_count = 0;
    m_rect = rect;
    m_backcolor = 0xffffff;
    m_oldcolor = 0xffffff;
    m_stop = false;
    m_clear = false;
    m_active = false;
    m_image.create(rect.size(), 32);
    m_image.setAlphaBuffer(false);
    m_image.fill(m_backcolor);
    m_image1 = m_image.copy();
}

TDeposit::~TDeposit()
{
}

void TDeposit::ChangeRect(QRect& rect)
{
    if (m_rect != rect) {
        m_rect = rect;
        if (doing_key == 0) {
            m_image.create(rect.size(), 32);
            m_image.setAlphaBuffer(false);
            m_image.fill(m_backcolor);
            m_image1 = m_image.copy();
        } else {
            m_image = m_image.smoothScale(rect.width(), rect.height());
            m_image1 = m_image1.smoothScale(rect.width(), rect.height());
        }
    }
}

/* Nobody calls it; name ours. Moves the liquid's surface down by dy unless it comes to the bottom. */
bool TBuble::MoveLiquidface(int dy)
{
    int y = m_liquidface + dy;
    if (y > m_rect.bottom() - m_rect.top() - 15)
        return false;
    m_liquidface = y;
    return true;
}

void TBuble::MoveParticle()
{
    int i;
    for (i = 0; i < m_count; i++) {
        if (m_particle[i].life <= 0) {
            for (int j = i; j < m_count - 1; j++)
                m_particle[j] = m_particle[j + 1];
            m_count--;
        }
    }
    for (i = 0; i < m_count; i++) {
        m_particle[i].x += cos(m_particle[i].angle) * m_particle[i].speed;
        if (!m_particle[i].fromtube) {
            m_particle[i].y -= m_particle[i].speed;
        } else if (m_particle[i].y > m_fromy - 1 && m_particle[i].y < m_fromy + 12) {
            m_particle[i].y += m_particle[i].speed;
        } else {
            m_particle[i].fromtube = false;
            m_particle[i].y -= m_particle[i].speed;
        }
        m_particle[i].angle += m_particle[i].turn * random(2);
        if (m_particle[i].y - 2.0 <= m_liquidface)
            m_particle[i].life = -1.0;
        if (m_particle[i].x - m_particle[i].size / 2 < 0)
            m_particle[i].angle = PI - m_particle[i].angle;
        if (m_particle[i].x + m_particle[i].size > m_rect.right() - m_rect.left())
            m_particle[i].angle = PI - m_particle[i].angle;
    }
}

/* ---- curve windows ---- */

/* The empty curve window no: grid, axes and their numbers. */
void make_fun_graph_bitmap(QImage& img, int no)
{
    QPixmap pix(160, 120);
    pix.fill(QColor(fun_graph[no].bk_color));
    VLPainter p(&pix);
    p.setPenWidth(1);
    COLOR_RGB c, c1, c2;
    c1.rgb = fun_graph[no].bk_color;
    c2.rgb = fun_graph[no].w52;
    c = c1;
    c.r = c1.r / 4 * 3 + c2.r / 4;
    c.g = c1.g / 4 * 3 + c2.g / 4;
    c.b = c1.b / 4 * 3 + c2.b / 4;
    p.setPen(QColor(c.rgb));
    int i;
    for (i = 1; ; i++) {
        if (120.0 - fun_graph[no].origin_y - i * 20 >= 0 && 120.0 - fun_graph[no].origin_y - i * 20 <= 120.0) {
            p.moveTo(0, (int)(120.0 - fun_graph[no].origin_y - i * 20));
            p.lineTo(160, (int)(120.0 - fun_graph[no].origin_y - i * 20));
        }
        if (120.0 - fun_graph[no].origin_y - i * 20 < 0)
            break;
    }
    for (i = 1; ; i++) {
        if (120.0 - fun_graph[no].origin_y + i * 20 >= 0 && 120.0 - fun_graph[no].origin_y + i * 20 <= 120.0) {
            p.moveTo(0, (int)(120.0 - fun_graph[no].origin_y + i * 20));
            p.lineTo(160, (int)(120.0 - fun_graph[no].origin_y + i * 20));
        }
        if (120.0 - fun_graph[no].origin_y + i * 20 > 120.0)
            break;
    }
    for (i = 1; ; i++) {
        if (fun_graph[no].origin_x - i * 20 >= 0 && fun_graph[no].origin_x - i * 20 <= 160.0) {
            p.moveTo((int)(fun_graph[no].origin_x - i * 20), 0);
            p.lineTo((int)(fun_graph[no].origin_x - i * 20), 120);
        }
        if (fun_graph[no].origin_x - i * 20 < 0)
            break;
    }
    for (i = 1; ; i++) {
        if (fun_graph[no].origin_x + i * 20 >= 0 && fun_graph[no].origin_x + i * 20 <= 160.0) {
            p.moveTo((int)(fun_graph[no].origin_x + i * 20), 0);
            p.lineTo((int)(fun_graph[no].origin_x + i * 20), 120);
        }
        if (fun_graph[no].origin_x + i * 20 > 160.0)
            break;
    }
    p.setPen(QColor(fun_graph[no].w52));
    if (120.0 - fun_graph[no].origin_y >= 0 && 120.0 - fun_graph[no].origin_y <= 120.0) {
        p.moveTo(0, (int)(120.0 - fun_graph[no].origin_y));
        p.lineTo(160, (int)(120.0 - fun_graph[no].origin_y));
    }
    if (fun_graph[no].origin_x >= 0 && fun_graph[no].origin_x <= 160.0) {
        p.moveTo((int)fun_graph[no].origin_x, 0);
        p.lineTo((int)fun_graph[no].origin_x, 120);
    }
    QString str;
    p.setFontSize(12);
    QFontMetrics fm(p.font());
    int h = fm.height();
    p.setPen(QColor(fun_graph[no].w52));
    p.setBrush(Qt::NoBrush);
    p.drawText((int)(fun_graph[no].origin_x + 2.0), (int)(120.0 - fun_graph[no].origin_y + h), "0");
    char buf[20];
    double v = 0;
    for (i = 1; ; i++) {
        if (fun_graph[no].origin_x + i * 20 > 160.0)
            break;
        if (fun_graph[no].origin_x + i * 20 < 160.0 && fun_graph[no].origin_x + i * 20 > 0) {
            v += fun_graph[no].d16;
            gcvt(v, 3, buf);
            p.drawText((int)(fun_graph[no].origin_x + i * 20 - 2.0), (int)(120.0 - fun_graph[no].origin_y + h), buf);
        }
    }
    v = 0;
    for (i = 1; ; i++) {
        if (fun_graph[no].origin_x - i * 20 < 0)
            break;
        v -= fun_graph[no].d16;
        gcvt(v, 3, buf);
        p.drawText((int)(fun_graph[no].origin_x - i * 20 - 2.0), (int)(120.0 - fun_graph[no].origin_y + h), buf);
    }
    v = 0;
    for (i = 1; ; i++) {
        if (120.0 - fun_graph[no].origin_y - i * 20 < 0)
            break;
        if (120.0 - fun_graph[no].origin_y - i * 20 < 120.0 && 120.0 - fun_graph[no].origin_y - i * 20 > 0) {
            v += fun_graph[no].d24;
            gcvt(v, 3, buf);
            p.drawText((int)(fun_graph[no].origin_x + 3.0), (int)(120.0 - fun_graph[no].origin_y - i * 20 - 8.0 + h), buf);
        }
    }
    v = 0;
    for (i = 1; ; i++) {
        if (120.0 - fun_graph[no].origin_y + i * 20 > 120.0)
            break;
        if (120.0 - fun_graph[no].origin_y + i * 20 < 120.0 && 120.0 - fun_graph[no].origin_y + i * 20 > 0) {
            v -= fun_graph[no].d24;
            gcvt(v, 3, buf);
            p.drawText((int)(fun_graph[no].origin_x + 3.0), (int)(120.0 - fun_graph[no].origin_y + i * 20 - 8.0 + h), buf);
        }
    }
    p.end();
    img = pix;
    img.setAlphaBuffer(false);
}

/* Makes the pixels of colour c transparent. */
void vlcMakeImageTransparent(QImage& image, const QColor& c)
{
    int w = image.width();
    int h = image.height();
    int r = c.red();
    int g = c.green();
    int b = c.blue();
    image.setAlphaBuffer(true);
    image = image.convertDepth(32);
    for (int i = 0; i < h; i++) {
        uchar* p = image.scanLine(i);
        for (int j = 0; j < w; j++) {
            if (p[0] == b && p[1] == g && p[2] == r)
                p[3] = 0;
            p += 4;
        }
    }
}

/* ---- blending of pictures ---- */

/* Paints src over dst, or-ing the points. */
void paintCopyImage(QImage& dst, QImage& src)
{
    src = src.convertDepth(32);
    dst = dst.convertDepth(32);
    dst.setAlphaBuffer(true);
    int w = dst.width();
    if (src.width() < w)
        w = src.width();
    int h = dst.height();
    if (src.height() < h)
        h = src.height();
    for (int i = 0; i < h; i++) {
        uchar* d = dst.scanLine(i);
        uchar* s = src.scanLine(i);
        for (int j = 0; j < w; j++) {
            d[0] |= s[0];
            d[1] |= s[1];
            d[2] |= s[2];
            d[3] |= s[3];
            d += 4;
            s += 4;
        }
    }
}

/* Nobody calls it here; the name is VLO's and VLP's, whose function differs in the rounding. Turns src by angle
 * degrees into dst, which gets the size needed. */
void rotateImage(QImage& src, QImage& dst, double angle)
{
    src = src.convertDepth(32);
    double a = angle * -PI / 180.0;
    double s = sin(a);
    double c = cos(a);
    double w = src.width();
    double h = src.height();
    double r = (w - 1.0) * 0.5;
    double l = (w - 1.0) * -0.5;
    double b = (h - 1.0) * 0.5;
    double t = (h - 1.0) * -0.5;
    double x1 = l * c + t * s;
    double y1 = l * -s + t * c;
    double x2 = r * c + t * s;
    double y2 = r * -s + t * c;
    double x3 = r * c + b * s;
    double y3 = r * -s + b * c;
    double x4 = l * c + b * s;
    double y4 = l * -s + b * c;
    int nw = (int)(QMAX(fabs(x2 - x4), fabs(x1 - x3)) + 0.5);
    int nh = (int)(QMAX(fabs(y2 - y4), fabs(y1 - y3)) + 0.5);
    int ox = (int)(nw * 0.5) - (int)(w * 0.5);
    int oy = (int)(nh * 0.5) - (int)(h * 0.5);
    dst.create(nw, nh, 32);
    dst.fill(0xffffff);
    double hw = (nw - 1.0) * 0.5;
    double hh = (nh - 1.0) * 0.5;
    double c2 = cos(a);
    double s2 = sin(a);
    double x0 = hw + (-hw * c2 - hh * s2);
    double y0 = hh + (hw * s2 - hh * c2);
    for (int j = 0; j < nh; j++) {
        uint* p = (uint*)dst.scanLine(j);
        for (int i = 0; i < nw; i++) {
            int x = (int)(x0 + (c * i + s * j) + 0.5) - ox;
            if (x >= 0 && x < src.width()) {
                int y = (int)(y0 + (c * j + s * -i) + 0.5) - oy;
                if (y >= 0 && y < src.height())
                    *p = ((uint*)src.scanLine(y))[x];
            }
            p++;
        }
    }
}

/* Tints an image: k of it is left; white points become transparent. */
void TouMing_color(QImage& image, uint color, double k)
{
    image = image.convertDepth(32);
    image.setAlphaBuffer(true);
    int w = image.width();
    int h = image.height();
    int b = qBlue(color);
    int g = qGreen(color);
    int r = qRed(color);
    for (int i = 0; i < h; i++) {
        uchar* p = image.scanLine(i);
        for (int j = 0; j < w; j++) {
            if (p[0] == 255 && p[1] == 255 && p[2] == 255) {
                p[3] = 0;
            } else {
                p[0] = (uchar)(p[0] * k + b * (1.0 - k));
                p[1] = (uchar)(p[1] * k + g * (1.0 - k));
                p[2] = (uchar)(p[2] * k + r * (1.0 - k));
            }
            p += 4;
        }
    }
}

/* Makes dst transparent, k of it is left; its white points take the point of src behind, which starts at (x, y). */
void TouMing_all(int x, int y, QImage& src, QImage& dst, double k)
{
    src = src.convertDepth(32);
    dst = dst.convertDepth(32);
    dst.setAlphaBuffer(true);
    int w = dst.width();
    if (src.width() - x < w)
        w = src.width() - x;
    int h = dst.height();
    if (src.height() - y < h)
        h = src.height() - y;
    uchar a = (uchar)(k * 255.0);
    for (int i = 0; i < h; i++) {
        uchar* d = dst.scanLine(i);
        uchar* s = src.scanLine(i + y);
        s += x * 4;
        for (int j = 0; j < w; j++) {
            if (d[0] == 255 && d[1] == 255 && d[2] == 255) {
                d[0] = s[0];
                d[1] = s[1];
                d[2] = s[2];
                d[3] = s[3];
            } else {
                d[3] = a;
            }
            d += 4;
            s += 4;
        }
    }
}

/* Mixes dst into the part of src behind it at (x, y), k of dst is left; its white points show src, and it stays
 * as it is where src has the colour back. */
void TouMing(int x, int y, QImage& src, QImage& dst, double k, int back)
{
    src = src.convertDepth(32);
    dst = dst.convertDepth(32);
    dst.setAlphaBuffer(true);
    int w = dst.width();
    if (src.width() - x < w)
        w = src.width() - x;
    int h = dst.height();
    if (src.height() - y < h)
        h = src.height() - y;
    int r = qRed(back);
    int g = qGreen(back);
    int b = qBlue(back);
    for (int i = 0; i < h; i++) {
        uchar* d = dst.scanLine(i);
        uchar* s = src.scanLine(i + y);
        s += x * 4;
        for (int j = 0; j < w; j++) {
            if (d[0] == 255 && d[1] == 255 && d[2] == 255) {
                d[0] = s[0];
                d[1] = s[1];
                d[2] = s[2];
                d[3] = s[3];
            } else if (s[0] != b || s[1] != g || s[2] != r) {
                d[0] = (uchar)(k * (d[0] - s[0]) + s[0]);
                d[1] = (uchar)(k * (d[1] - s[1]) + s[1]);
                d[2] = (uchar)(k * (d[2] - s[2]) + s[2]);
            }
            d += 4;
            s += 4;
        }
    }
}

/* Draws the particles into m_image, then every changed point of m_image1 goes towards the mean of its eight
 * neighbours. Note: m_color is never filled, and `no` may be larger than it (as in the vendor program). */
void TDeposit::Draw_Particle(VLPainter& painter)
{
    static COLOR_RGB c, c1, c2, c3, c4, c5, c6, c7, c8, d, s;
    static uint back, old;
    if (!m_active)
        return;
    if (!m_stop || !m_clear) {
        QPixmap pix;
        pix = m_image;
        VLPainter p(&pix);
        int w = m_image.width();
        int h = m_image.height();
        for (int i = 0; i < m_count; i++) {
            if (!(m_particle[i].life <= 0)) {
                if (m_particle[i].x - 7.0 < w && m_particle[i].y - 4.0 < h &&
                    m_particle[i].x + 7.0 > 0 && m_particle[i].y - 4.0 > 0) {
                    p.setBrush(QColor(m_particle[i].color));
                    p.setPen(QColor(m_particle[i].color));
                    p.drawEllipse((int)(m_particle[i].x + 0.0 - m_particle[i].r),
                                  (int)(m_particle[i].y + 0.0 - m_particle[i].r / 2.0),
                                  (int)(m_particle[i].r + m_particle[i].r), (int)m_particle[i].r);
                    p.setBrush(QColor(m_color[m_particle[i].no]));
                    p.drawRect((int)(m_particle[i].x + 0.0), (int)(m_particle[i].y + 0.0), 1, 2);
                }
            }
        }
        p.end();
        m_image = pix;
        back = m_backcolor;
        old = m_oldcolor;
        uint* down = 0;
        for (int i = 1; i < h; i++) {
            uint* up = (uint*)m_image.scanLine(i - 1);
            uint* cur = (uint*)m_image.scanLine(i);
            if (i < h - 1)
                down = (uint*)m_image.scanLine(i + 1);
            uint* dst = (uint*)m_image1.scanLine(i);
            for (int j = 1; j < w - 1; j++) {
                d.rgb = dst[j];
                s.rgb = cur[j];
                if ((s.rgb & 0xffffff) != (back & 0xffffff)) {
                    c1.rgb = cur[j + 1];
                    c2.rgb = cur[j - 1];
                    c3.rgb = up[j];
                    if (i + 1 >= h) {
                        c4.rgb = cur[j];
                        c5.rgb = up[j - 1];
                        c6.rgb = cur[j - 1];
                        c7.rgb = up[j + 1];
                        c8.rgb = cur[j + 1];
                    } else {
                        c4.rgb = down[j];
                        c5.rgb = up[j - 1];
                        c6.rgb = down[j - 1];
                        c7.rgb = up[j + 1];
                        c8.rgb = down[j + 1];
                    }
                    c.r = (c1.r + c2.r + c3.r + c4.r + c5.r + c6.r + c7.r + c8.r) >> 3;
                    c.g = (c1.g + c2.g + c3.g + c4.g + c5.g + c6.g + c7.g + c8.g) >> 3;
                    c.b = (c1.b + c2.b + c3.b + c4.b + c5.b + c6.b + c7.b + c8.b) >> 3;
                    c.a = 0;
                    MixColor((int*)&d.rgb, (int*)&c.rgb);
                    dst[j] = d.rgb;
                } else if (m_oldcolor != m_backcolor) {
                    if ((d.rgb & 0xffffff) == (old & 0xffffff) && (back & 0xffffff) != (old & 0xffffff)) {
                        d.b = qBlue(back);
                        d.g = qGreen(back);
                        d.r = qRed(back);
                        dst[j] = d.rgb;
                    }
                }
            }
        }
        m_oldcolor = m_backcolor;
    }
    painter.drawImage(m_rect.x(), m_rect.y(), m_image1);
}

/* Nobody calls these two; the names are ours. The background the bubbles are drawn on: the part of img behind
 * the rectangle; a null image keeps the old one. */
void TBuble::SetBackImage(int rx, int ry, int x, int y, const QImage& img)
{
    if (img != QImage((const char**)0))
        m_image2 = img.copy(x - rx, y - ry, m_image2.width(), m_image2.height());
    m_bBackImage = true;
    for (int i = 0; i < m_image2.height(); i++)
        m_line2[i] = (uint*)m_image2.scanLine(i);
}

void TBuble::ChangeRect(const QRect& rect, int rx, int ry, int x, int y, const QImage& img)
{
    m_rect = rect;
    if (!m_bBackImage)
        return;
    if (img != QImage((const char**)0))
        m_image2 = img.copy(x - rx, y - ry, m_image2.width(), m_image2.height());
    for (int i = 0; i < m_image2.height(); i++)
        m_line2[i] = (uint*)m_image2.scanLine(i);
}

/* The solids dissolve: k of their colour is left. */
void TDeposit::Disappear_Particle(VLPainter&, double k)
{
    if (k < 1e-10) {
        m_active = false;
        m_image1.fill(m_backcolor);
        return;
    }
    COLOR_RGB back, c;
    double k1 = 1.0 - k;
    int w = m_image.width();
    int h = m_image.height();
    for (int i = 1; i < h - 1; i++) {
        uint* line = (uint*)m_image1.scanLine(i);
        for (int j = 1; j < w - 1; j++) {
            c.rgb = line[j];
            back.rgb = m_backcolor;
            int r = (int)(qRed(c.rgb) * k + 0.5 + (qRed(back.rgb) * k1 + 0.5));
            int g = (int)(qGreen(c.rgb) * k + 0.5 + (qGreen(back.rgb) * k1 + 0.5));
            int b = (int)(qBlue(c.rgb) * k + 0.5 + (qBlue(back.rgb) * k1 + 0.5));
            if (r > 255)
                r = 255;
            if (g > 255)
                g = 255;
            if (b > 255)
                b = 255;
            c.r = r;
            c.g = g;
            c.b = b;
            line[j] = c.rgb;
        }
    }
}

/* ---- the lamp's flame ---- */

/* Softens the outline a[0..94] of a flame (0..n-1 the left side, the rest the right one) with two lines outside of
 * it, in c1 and c2. */
void drawFlameLine(VLPainter* p, const QPointArray& a, int n, int c1, int c2)
{
    int i;
    p->setPen(QColor(c1));
    p->moveTo(a[0].x() - 1, a[0].y());
    for (i = 1; i < n; i++)
        p->lineTo(a[i].x() - 1, a[i].y());
    p->moveTo(a[n].x(), a[45].y());
    for (i = n; i < 95; i++)
        p->lineTo(a[i].x(), a[i].y());
    p->setPen(QColor(c2));
    p->moveTo(a[0].x() - 2, a[0].y());
    for (i = 1; i < n; i++)
        p->lineTo(a[i].x() - 2, a[i].y());
    p->moveTo(a[n].x() + 1, a[45].y());
    for (i = n; i < 95; i++)
        p->lineTo(a[i].x() + 1, a[i].y());
}

#define DOT_X(l, r) (dot_x > (l) && dot_x < (r))
#define DOT_Y(t, b) (dot_y > (t) && dot_y < (b))
#define TAKE_DOT(t) \
    if (dot_y - (t) + 50 > dot_d) { \
        dot_d = dot_y - (t) + 50; \
        dot_i = i; \
    }
#define POINT(a, n, dx, dy) a[n].setX(myrq[i]->x + (dx)); a[n].setY(myrq[i]->y + (dy))

/* What the funnel no drips into, or, with blb, what the end of the glass rod no is in. */
void QingDao::getDot1(int no, bool blb)
{
    QPointArray a(6);
    QPointArray a1(6);
    QPointArray a2(8);
    QPointArray a3(3);
    dot_i = -1;
    dot_d = 0;
    for (int i = 0; i < myrq_count; i++) {
        if (myrq[i]->w24 == 1 || myrq[i]->w24 == 2)
            continue;
        int top = myrq[i]->y - myrq_bitmap[i]->height() / 2;
        int bottom = myrq[i]->y + myrq_bitmap[i]->height() / 2;
        int left = myrq[i]->x - myrq_bitmap[i]->width() / 2;
        int right = myrq[i]->x + myrq_bitmap[i]->width() / 2;
        switch (myrq[i]->w8) {
        case 101:
            if (myrq[i]->w12 == 0 && DOT_X(myrq[i]->x - 7, myrq[i]->x + 7) && DOT_Y(top - 50, bottom - 3)) {
                TAKE_DOT(top)
            }
            break;
        case 102:
            if (DOT_X(left + 3, right - 1) && DOT_Y(top - 50, bottom - 3)) {
                TAKE_DOT(top)
            }
            break;
        case 103:
            if (!blb && myrq[no]->w8 != 311) {
                if (((DOT_X(myrq[i]->x - 5, myrq[i]->x + 5) && myrq[i]->w12 == 100) ||
                     (DOT_X(myrq[i]->x - 7, myrq[i]->x + 7) && myrq[i]->w12 == 250)) && DOT_Y(top - 50, bottom - 3)) {
                    TAKE_DOT(top)
                }
            } else {
                POINT(a, 0, -5, -26);
                POINT(a, 1, -5, -14);
                POINT(a, 2, -19, 18);
                POINT(a, 3, 19, 18);
                POINT(a, 4, 5, -14);
                POINT(a, 5, 5, -26);
                POINT(a1, 0, -7, -33);
                POINT(a1, 1, -7, -20);
                POINT(a1, 2, -27, 29);
                POINT(a1, 3, 27, 29);
                POINT(a1, 4, 7, -20);
                POINT(a1, 5, 7, -33);
                if ((((PtInRegion(a, dot_x, dot_y) || DOT_X(myrq[i]->x - 5, myrq[i]->x + 5)) && myrq[i]->w12 == 100) ||
                     ((PtInRegion(a1, dot_x, dot_y) || DOT_X(myrq[i]->x - 7, myrq[i]->x + 7)) && myrq[i]->w12 == 250)) &&
                    DOT_Y(top - 50, bottom - 3)) {
                    TAKE_DOT(top)
                }
            }
            break;
        case 104:
            if (DOT_X(myrq[i]->x - 7, myrq[i]->x + 7) && DOT_Y(top - 50, bottom - 3)) {
                TAKE_DOT(top)
            }
            break;
        case 105:
            if (DOT_X(myrq[i]->x - 7, myrq[i]->x + 7) && DOT_Y(top - 50, bottom - 3)) {
                TAKE_DOT(top)
            }
            break;
        case 107:
            if (!blb && myrq[no]->w8 != 311) {
                if (DOT_X(myrq[i]->x - 7, myrq[i]->x + 7) && DOT_Y(top - 50, bottom - 3)) {
                    TAKE_DOT(top)
                }
            } else {
                POINT(a2, 0, -8, -27);
                POINT(a2, 1, -8, -17);
                POINT(a2, 2, -17, -14);
                POINT(a2, 3, -17, 24);
                POINT(a2, 4, 17, 24);
                POINT(a2, 5, 17, -14);
                POINT(a2, 6, 8, -17);
                POINT(a2, 7, 8, -27);
                if (PtInRegion(a2, dot_x, dot_y) ||
                    (DOT_X(myrq[i]->x - 7, myrq[i]->x + 7) && DOT_Y(top - 50, bottom - 3))) {
                    TAKE_DOT(top)
                }
            }
            break;
        case 121:
            if (DOT_X(left, right) && DOT_Y(top - 50, bottom - 3)) {
                TAKE_DOT(top)
            }
            break;
        case 201:
            if (!blb && myrq[no]->w8 != 311) {
                if (DOT_X(myrq[i]->x - 7, myrq[i]->x + 7) && DOT_Y(top - 50, bottom - 3)) {
                    TAKE_DOT(top)
                }
            } else {
                POINT(a2, 0, -7, -25);
                POINT(a2, 1, -7, -16);
                POINT(a2, 2, -14, -13);
                POINT(a2, 3, -14, 22);
                POINT(a2, 4, 14, 22);
                POINT(a2, 5, 14, -13);
                POINT(a2, 6, 7, -16);
                POINT(a2, 7, 7, -25);
                if (PtInRegion(a2, dot_x, dot_y) ||
                    (DOT_X(myrq[i]->x - 7, myrq[i]->x + 7) && DOT_Y(top - 50, bottom - 3))) {
                    TAKE_DOT(top)
                }
            }
            break;
        case 202:
            if (!blb && myrq[no]->w8 != 311) {
                if (DOT_X(myrq[i]->x - 5, myrq[i]->x + 5) && DOT_Y(top - 50, bottom - 3)) {
                    TAKE_DOT(top)
                }
            } else {
                POINT(a2, 0, -7, -25);
                POINT(a2, 1, -7, -16);
                POINT(a2, 2, -14, -13);
                POINT(a2, 3, -14, 22);
                POINT(a2, 4, 14, 22);
                POINT(a2, 5, 14, -13);
                POINT(a2, 6, 7, -16);
                POINT(a2, 7, 7, -25);
                if (PtInRegion(a2, dot_x, dot_y) ||
                    (DOT_X(myrq[i]->x - 5, myrq[i]->x + 5) && DOT_Y(top - 50, bottom - 3))) {
                    TAKE_DOT(top)
                }
            }
            break;
        case 209:
            if (!blb && myrq[no]->w8 != 311) {
                if (DOT_X(myrq[i]->x - 18, myrq[i]->x + 18) && DOT_Y(top - 50, top + 5)) {
                    TAKE_DOT(top)
                }
            } else {
                a3[0] = QPoint(left, top);
                a3[1] = QPoint(myrq[i]->x, myrq[i]->y);
                a3[2] = QPoint(right, top);
                if (PtInRegion(a3, dot_x, dot_y) || (DOT_X(left, right) && DOT_Y(top - 50, top + 5))) {
                    TAKE_DOT(top)
                }
            }
            break;
        case 210:
            if (!blb && myrq[no]->w8 != 311) {
                if (DOT_X(myrq[i]->x - 10, myrq[i]->x + 10) && DOT_Y(top - 50, top + 5)) {
                    TAKE_DOT(top)
                }
            } else {
                if (DOT_X(myrq[i]->x - 12, myrq[i]->x + 12) && DOT_Y(top - 50, top + 21)) {
                    TAKE_DOT(top + 21)
                }
            }
            break;
        }
    }
}

/* The parts with an outlet: funnels, burettes, the glass rod. */
#define IS_LOU(i) (myrq[i]->w8 == 204 || myrq[i]->w8 == 207 || myrq[i]->w8 == 208 || myrq[i]->w8 == 209 || \
                   myrq[i]->w8 == 210 || myrq[i]->w8 == 211 || myrq[i]->w8 == 311)

/* The open funnels and burettes run out. */
void QingDao::dealLou()
{
    for (int i = 0; i < myrq_count; i++) {
        if (myrq[i]->w24 == 1 || myrq[i]->w24 == 2)
            continue;
        if (IS_LOU(i)) {
            if (myrq[i]->w104 == 1)
                continue;
            setDotXY(i);
            getDot1(i, false);
            if (dot_i == -1)
                continue;
            if (myrq[i]->w8 != 311) {
                deal_send_yeti(i, dot_i, step_t * 0.2 / 0.01);
            } else if (myrq[i]->w80 == 1) {
                double h;
                int y;
                myrq[i]->w56 = myrq[i]->w80;
                myrq[i]->w156[0] = get_myrq_yeti_col(i, 1);
                getYetiHeightY(i, dot_i, dot_x, h, y);
                myrq[i]->w88 = y;
                deal_send_yeti(i, dot_i, 100.0);
                if (myrq[i]->d17976 < 1e-10)
                    deal_send_guti(i, dot_i, 100.0);
            }
            if (myrq[i]->d17976 < 1e-10 && myrq[i]->w8 == 209 && myrq[i]->w108 == 0)
                deal_send_guti(i, dot_i, step_t * 0.25 / 0.01);
        }
    }
}

/* Which glass rods (玻璃棒) lead into a container. */
void QingDao::dealBlb()
{
    for (int i = 0; i < myrq_count; i++) {
        if (myrq[i]->w8 == 311) {
            myrq[i]->w56 = 0;
            myrq[i]->w80 = 0;
            dot_x = myrq[i]->x + myrq[i]->w68;
            dot_y = myrq[i]->y + myrq[i]->w72;
            getDot1(i, true);
            if (dot_i != -1)
                myrq[i]->w56 = 1;
        }
    }
}

void QingDao::deal()
{
    dealBlb();
    dealDao();
    dealLou();
}

void QingDao::draw(VLPainter& p)
{
    int i;
    for (i = 0; i < myrq_count; i++) {
        if (myrq[i]->w24 == 2) {
            getDot2(i);
            if (dot_i != -1)
                drawRq(i, p);
        }
    }
    for (i = 0; i < myrq_count; i++) {
        if (myrq[i]->w24 == 1 || myrq[i]->w24 == 2)
            continue;
        if (IS_LOU(i)) {
            if (myrq[i]->w104 == 1)
                continue;
            setDotXY(i);
            int y = dot_y;
            if (myrq[i]->w8 == 209)
                y = BOTTOM(i) - 20;
            else if (myrq[i]->w8 == 210)
                y = BOTTOM(i) - 60;
            else if (myrq[i]->w8 == 211)
                y = BOTTOM(i) - 63;
            getDot1(i, false);
            if (dot_i != -1)
                drawLouDian(i, p, y);
        }
    }
}

/* The flame of a spirit lamp in rect: outer part c3, middle c2, inner c1, mixed into the background back by k.
 * type: 0 blown from above (two tips), 1 standing, 2, 3 bent. The outlines are in hundredths of rect, 0..44 the
 * left side up, 45..94 the right side down, and flicker at each call. */
void drawFlame(const QRect& rect, int c1, int c2, int c3, int back, VLPainter* p, double k, int type)
{
    if (p == 0)
        return;
    static QPointArray flame1(95);
    static QPointArray flame1s(95);
    static QPointArray inner(95);
    static QPointArray inners(95);
    static QPointArray middle(95);
    static QPointArray middles(95);
    static QPointArray flame0(95);
    static QPointArray flame0s(95);
    static QPointArray flame2(95);
    static QPointArray flame2s(95);
    static QPointArray flame3(95);
    static QPointArray flame3s(95);
    static QPointArray unused(95);

    flame1[0] = QPoint(42, 99);
    flame1[1] = QPoint(40, 97);
    flame1[2] = QPoint(38, 95);
    flame1[3] = QPoint(36, 93);
    flame1[4] = QPoint(36, 92);
    flame1[5] = QPoint(35, 91);
    flame1[6] = QPoint(34, 90);
    flame1[7] = QPoint(33, 89);
    flame1[8] = QPoint(33, 88);
    flame1[9] = QPoint(32, 87);
    flame1[10] = QPoint(32, 83);
    flame1[11] = QPoint(31, 82);
    flame1[12] = QPoint(31, 81);
    flame1[13] = QPoint(30, 80);
    flame1[14] = QPoint(30, 78);
    flame1[15] = QPoint(29, 78);
    flame1[16] = QPoint(29, 65);
    flame1[17] = QPoint(30, 64);
    flame1[18] = QPoint(30, 58);
    flame1[19] = QPoint(31, 57);
    flame1[20] = QPoint(31, 52);
    flame1[21] = QPoint(32, 51);
    flame1[22] = QPoint(32, 45);
    flame1[23] = QPoint(33, 44);
    flame1[24] = QPoint(33, 41);
    flame1[25] = QPoint(34, 40);
    flame1[26] = QPoint(34, 37);
    flame1[27] = QPoint(35, 37);
    flame1[28] = QPoint(35, 34);
    flame1[29] = QPoint(36, 33);
    flame1[30] = QPoint(36, 32);
    flame1[31] = QPoint(37, 31);
    flame1[32] = QPoint(37, 29);
    flame1[33] = QPoint(38, 28);
    flame1[34] = QPoint(38, 26);
    flame1[35] = QPoint(39, 25);
    flame1[36] = QPoint(40, 24);
    flame1[37] = QPoint(40, 23);
    flame1[38] = QPoint(41, 22);
    flame1[39] = QPoint(41, 20);
    flame1[40] = QPoint(42, 20);
    flame1[41] = QPoint(42, 18);
    flame1[42] = QPoint(43, 17);
    flame1[43] = QPoint(43, 16);
    flame1[44] = QPoint(44, 15);
    flame1[45] = QPoint(45, 14);
    flame1[46] = QPoint(45, 14);
    flame1[47] = QPoint(46, 15);
    flame1[48] = QPoint(46, 17);
    flame1[49] = QPoint(47, 18);
    flame1[50] = QPoint(47, 19);
    flame1[51] = QPoint(48, 20);
    flame1[52] = QPoint(48, 23);
    flame1[53] = QPoint(49, 24);
    flame1[54] = QPoint(49, 26);
    flame1[55] = QPoint(50, 27);
    flame1[56] = QPoint(51, 27);
    flame1[57] = QPoint(51, 28);
    flame1[58] = QPoint(52, 29);
    flame1[59] = QPoint(52, 31);
    flame1[60] = QPoint(53, 31);
    flame1[61] = QPoint(53, 33);
    flame1[62] = QPoint(54, 34);
    flame1[63] = QPoint(54, 35);
    flame1[64] = QPoint(55, 36);
    flame1[65] = QPoint(55, 39);
    flame1[66] = QPoint(56, 40);
    flame1[67] = QPoint(56, 42);
    flame1[68] = QPoint(57, 43);
    flame1[69] = QPoint(57, 46);
    flame1[70] = QPoint(58, 47);
    flame1[71] = QPoint(58, 51);
    flame1[72] = QPoint(59, 52);
    flame1[73] = QPoint(59, 57);
    flame1[74] = QPoint(60, 58);
    flame1[75] = QPoint(60, 66);
    flame1[76] = QPoint(61, 66);
    flame1[77] = QPoint(61, 79);
    flame1[78] = QPoint(60, 80);
    flame1[79] = QPoint(60, 83);
    flame1[80] = QPoint(59, 83);
    flame1[81] = QPoint(59, 87);
    flame1[82] = QPoint(58, 87);
    flame1[83] = QPoint(58, 90);
    flame1[84] = QPoint(57, 90);
    flame1[85] = QPoint(57, 92);
    flame1[86] = QPoint(56, 92);
    flame1[87] = QPoint(56, 93);
    flame1[88] = QPoint(55, 94);
    flame1[89] = QPoint(55, 95);
    flame1[90] = QPoint(54, 96);
    flame1[91] = QPoint(53, 97);
    flame1[92] = QPoint(52, 98);
    flame1[93] = QPoint(51, 99);
    flame1[94] = QPoint(42, 99);

    flame0[0] = QPoint(35, 99);
    flame0[1] = QPoint(35, 98);
    flame0[2] = QPoint(34, 97);
    flame0[3] = QPoint(33, 96);
    flame0[4] = QPoint(33, 94);
    flame0[5] = QPoint(32, 94);
    flame0[6] = QPoint(32, 92);
    flame0[7] = QPoint(31, 92);
    flame0[8] = QPoint(31, 90);
    flame0[9] = QPoint(30, 90);
    flame0[10] = QPoint(30, 87);
    flame0[11] = QPoint(29, 87);
    flame0[12] = QPoint(29, 83);
    flame0[13] = QPoint(28, 83);
    flame0[14] = QPoint(28, 77);
    flame0[15] = QPoint(27, 77);
    flame0[16] = QPoint(27, 73);
    flame0[17] = QPoint(26, 73);
    flame0[18] = QPoint(26, 70);
    flame0[19] = QPoint(25, 70);
    flame0[20] = QPoint(25, 67);
    flame0[21] = QPoint(24, 67);
    flame0[22] = QPoint(24, 65);
    flame0[23] = QPoint(23, 65);
    flame0[24] = QPoint(23, 64);
    flame0[25] = QPoint(22, 64);
    flame0[26] = QPoint(22, 63);
    flame0[27] = QPoint(22, 62);
    flame0[28] = QPoint(21, 62);
    flame0[29] = QPoint(21, 61);
    flame0[30] = QPoint(20, 61);
    flame0[31] = QPoint(20, 59);
    flame0[32] = QPoint(19, 59);
    flame0[33] = QPoint(19, 57);
    flame0[34] = QPoint(18, 57);
    flame0[35] = QPoint(18, 56);
    flame0[36] = QPoint(17, 55);
    flame0[37] = QPoint(17, 53);
    flame0[38] = QPoint(16, 53);
    flame0[39] = QPoint(15, 52);
    flame0[40] = QPoint(14, 51);
    flame0[41] = QPoint(13, 51);
    flame0[42] = QPoint(13, 50);
    flame0[43] = QPoint(12, 50);
    flame0[44] = QPoint(11, 50);
    flame0[45] = QPoint(10, 49);
    flame0[46] = QPoint(79, 49);
    flame0[47] = QPoint(78, 50);
    flame0[48] = QPoint(77, 50);
    flame0[49] = QPoint(77, 51);
    flame0[50] = QPoint(76, 52);
    flame0[51] = QPoint(76, 53);
    flame0[52] = QPoint(75, 53);
    flame0[53] = QPoint(75, 54);
    flame0[54] = QPoint(74, 55);
    flame0[55] = QPoint(74, 56);
    flame0[56] = QPoint(73, 57);
    flame0[57] = QPoint(73, 58);
    flame0[58] = QPoint(72, 59);
    flame0[59] = QPoint(71, 59);
    flame0[60] = QPoint(71, 60);
    flame0[61] = QPoint(70, 60);
    flame0[62] = QPoint(70, 62);
    flame0[63] = QPoint(69, 62);
    flame0[64] = QPoint(69, 63);
    flame0[65] = QPoint(68, 64);
    flame0[66] = QPoint(67, 65);
    flame0[67] = QPoint(67, 66);
    flame0[68] = QPoint(66, 66);
    flame0[69] = QPoint(66, 68);
    flame0[70] = QPoint(65, 68);
    flame0[71] = QPoint(65, 71);
    flame0[72] = QPoint(64, 71);
    flame0[73] = QPoint(64, 75);
    flame0[74] = QPoint(63, 75);
    flame0[75] = QPoint(63, 77);
    flame0[76] = QPoint(62, 77);
    flame0[77] = QPoint(62, 81);
    flame0[78] = QPoint(61, 81);
    flame0[79] = QPoint(61, 87);
    flame0[80] = QPoint(60, 87);
    flame0[81] = QPoint(60, 92);
    flame0[82] = QPoint(59, 92);
    flame0[83] = QPoint(59, 94);
    flame0[84] = QPoint(58, 95);
    flame0[85] = QPoint(58, 96);
    flame0[86] = QPoint(58, 97);
    flame0[87] = QPoint(57, 97);
    flame0[88] = QPoint(57, 98);
    flame0[89] = QPoint(57, 99);
    flame0[90] = QPoint(57, 99);
    flame0[91] = QPoint(57, 99);
    flame0[92] = QPoint(57, 99);
    flame0[93] = QPoint(57, 99);
    flame0[94] = QPoint(35, 99);

    flame2[0] = QPoint(35, 99);
    flame2[1] = QPoint(35, 98);
    flame2[2] = QPoint(34, 97);
    flame2[3] = QPoint(33, 96);
    flame2[4] = QPoint(33, 94);
    flame2[5] = QPoint(32, 94);
    flame2[6] = QPoint(32, 92);
    flame2[7] = QPoint(31, 92);
    flame2[8] = QPoint(31, 90);
    flame2[9] = QPoint(30, 90);
    flame2[10] = QPoint(30, 87);
    flame2[11] = QPoint(29, 87);
    flame2[12] = QPoint(29, 83);
    flame2[13] = QPoint(28, 83);
    flame2[14] = QPoint(28, 77);
    flame2[15] = QPoint(27, 77);
    flame2[16] = QPoint(27, 73);
    flame2[17] = QPoint(26, 73);
    flame2[18] = QPoint(26, 70);
    flame2[19] = QPoint(25, 70);
    flame2[20] = QPoint(25, 67);
    flame2[21] = QPoint(24, 67);
    flame2[22] = QPoint(24, 65);
    flame2[23] = QPoint(23, 65);
    flame2[24] = QPoint(23, 64);
    flame2[25] = QPoint(22, 64);
    flame2[26] = QPoint(22, 63);
    flame2[27] = QPoint(22, 62);
    flame2[28] = QPoint(21, 62);
    flame2[29] = QPoint(21, 61);
    flame2[30] = QPoint(20, 61);
    flame2[31] = QPoint(20, 59);
    flame2[32] = QPoint(19, 59);
    flame2[33] = QPoint(19, 57);
    flame2[34] = QPoint(18, 57);
    flame2[35] = QPoint(18, 56);
    flame2[36] = QPoint(17, 55);
    flame2[37] = QPoint(17, 53);
    flame2[38] = QPoint(16, 53);
    flame2[39] = QPoint(15, 52);
    flame2[40] = QPoint(14, 51);
    flame2[41] = QPoint(13, 51);
    flame2[42] = QPoint(13, 50);
    flame2[43] = QPoint(12, 50);
    flame2[44] = QPoint(11, 50);
    flame2[45] = QPoint(10, 49);
    flame2[46] = QPoint(79, 52);
    flame2[47] = QPoint(78, 52);
    flame2[48] = QPoint(77, 52);
    flame2[49] = QPoint(77, 52);
    flame2[50] = QPoint(76, 52);
    flame2[51] = QPoint(76, 53);
    flame2[52] = QPoint(75, 53);
    flame2[53] = QPoint(75, 54);
    flame2[54] = QPoint(74, 55);
    flame2[55] = QPoint(74, 56);
    flame2[56] = QPoint(73, 57);
    flame2[57] = QPoint(73, 58);
    flame2[58] = QPoint(72, 59);
    flame2[59] = QPoint(71, 59);
    flame2[60] = QPoint(71, 60);
    flame2[61] = QPoint(70, 60);
    flame2[62] = QPoint(70, 62);
    flame2[63] = QPoint(69, 62);
    flame2[64] = QPoint(69, 63);
    flame2[65] = QPoint(68, 64);
    flame2[66] = QPoint(67, 65);
    flame2[67] = QPoint(67, 66);
    flame2[68] = QPoint(66, 66);
    flame2[69] = QPoint(66, 68);
    flame2[70] = QPoint(65, 68);
    flame2[71] = QPoint(65, 71);
    flame2[72] = QPoint(64, 71);
    flame2[73] = QPoint(64, 75);
    flame2[74] = QPoint(63, 75);
    flame2[75] = QPoint(63, 77);
    flame2[76] = QPoint(62, 77);
    flame2[77] = QPoint(62, 81);
    flame2[78] = QPoint(61, 81);
    flame2[79] = QPoint(61, 87);
    flame2[80] = QPoint(60, 87);
    flame2[81] = QPoint(60, 92);
    flame2[82] = QPoint(59, 92);
    flame2[83] = QPoint(59, 94);
    flame2[84] = QPoint(58, 95);
    flame2[85] = QPoint(58, 96);
    flame2[86] = QPoint(58, 97);
    flame2[87] = QPoint(57, 97);
    flame2[88] = QPoint(57, 98);
    flame2[89] = QPoint(57, 99);
    flame2[90] = QPoint(57, 99);
    flame2[91] = QPoint(57, 99);
    flame2[92] = QPoint(57, 99);
    flame2[93] = QPoint(57, 99);
    flame2[94] = QPoint(35, 99);

    flame3[0] = QPoint(35, 99);
    flame3[1] = QPoint(35, 98);
    flame3[2] = QPoint(34, 97);
    flame3[3] = QPoint(33, 96);
    flame3[4] = QPoint(33, 94);
    flame3[5] = QPoint(32, 94);
    flame3[6] = QPoint(32, 92);
    flame3[7] = QPoint(31, 92);
    flame3[8] = QPoint(31, 90);
    flame3[9] = QPoint(30, 90);
    flame3[10] = QPoint(30, 87);
    flame3[11] = QPoint(29, 87);
    flame3[12] = QPoint(29, 83);
    flame3[13] = QPoint(28, 83);
    flame3[14] = QPoint(28, 77);
    flame3[15] = QPoint(27, 77);
    flame3[16] = QPoint(27, 73);
    flame3[17] = QPoint(26, 73);
    flame3[18] = QPoint(26, 70);
    flame3[19] = QPoint(25, 70);
    flame3[20] = QPoint(25, 67);
    flame3[21] = QPoint(25, 54);
    flame3[22] = QPoint(26, 53);
    flame3[23] = QPoint(27, 49);
    flame3[24] = QPoint(28, 46);
    flame3[25] = QPoint(29, 43);
    flame3[26] = QPoint(30, 54);
    flame3[27] = QPoint(31, 52);
    flame3[28] = QPoint(32, 54);
    flame3[29] = QPoint(36, 58);
    flame3[30] = QPoint(38, 59);
    flame3[31] = QPoint(41, 60);
    flame3[32] = QPoint(48, 60);
    flame3[33] = QPoint(49, 59);
    flame3[34] = QPoint(50, 59);
    flame3[35] = QPoint(53, 58);
    flame3[36] = QPoint(74, 36);
    flame3[37] = QPoint(77, 34);
    flame3[38] = QPoint(78, 33);
    flame3[39] = QPoint(81, 30);
    flame3[40] = QPoint(81, 37);
    flame3[41] = QPoint(81, 37);
    flame3[42] = QPoint(81, 37);
    flame3[43] = QPoint(81, 37);
    flame3[44] = QPoint(81, 37);
    flame3[45] = QPoint(81, 37);
    flame3[46] = QPoint(75, 52);
    flame3[47] = QPoint(75, 52);
    flame3[48] = QPoint(75, 52);
    flame3[49] = QPoint(75, 52);
    flame3[50] = QPoint(75, 52);
    flame3[51] = QPoint(75, 53);
    flame3[52] = QPoint(75, 53);
    flame3[53] = QPoint(75, 54);
    flame3[54] = QPoint(74, 55);
    flame3[55] = QPoint(74, 56);
    flame3[56] = QPoint(73, 57);
    flame3[57] = QPoint(73, 58);
    flame3[58] = QPoint(72, 59);
    flame3[59] = QPoint(71, 59);
    flame3[60] = QPoint(71, 60);
    flame3[61] = QPoint(70, 60);
    flame3[62] = QPoint(70, 62);
    flame3[63] = QPoint(69, 62);
    flame3[64] = QPoint(69, 63);
    flame3[65] = QPoint(68, 64);
    flame3[66] = QPoint(67, 65);
    flame3[67] = QPoint(67, 66);
    flame3[68] = QPoint(66, 66);
    flame3[69] = QPoint(66, 68);
    flame3[70] = QPoint(65, 68);
    flame3[71] = QPoint(65, 71);
    flame3[72] = QPoint(64, 71);
    flame3[73] = QPoint(64, 75);
    flame3[74] = QPoint(63, 75);
    flame3[75] = QPoint(63, 77);
    flame3[76] = QPoint(62, 77);
    flame3[77] = QPoint(62, 81);
    flame3[78] = QPoint(61, 81);
    flame3[79] = QPoint(61, 87);
    flame3[80] = QPoint(60, 87);
    flame3[81] = QPoint(60, 92);
    flame3[82] = QPoint(59, 92);
    flame3[83] = QPoint(59, 94);
    flame3[84] = QPoint(58, 95);
    flame3[85] = QPoint(58, 96);
    flame3[86] = QPoint(58, 97);
    flame3[87] = QPoint(57, 97);
    flame3[88] = QPoint(57, 98);
    flame3[89] = QPoint(57, 99);
    flame3[90] = QPoint(57, 99);
    flame3[91] = QPoint(57, 99);
    flame3[92] = QPoint(57, 99);
    flame3[93] = QPoint(57, 99);
    flame3[94] = QPoint(35, 99);

    int top = rect.top();
    int left = rect.left();
    int h = rect.height();
    int w = rect.width();
    double kx = w / 100.0;
    double ky = h / 100.0;
    int i;
    for (i = 0; i < 95; i++) {
        flame1[i].setX((int)(left + kx * flame1[i].x()));
        flame1[i].setY((int)(top + ky * flame1[i].y()));
        inner[i].setX(left + (flame1[i].x() - left) / 5 + w * 2 / 5);
        inner[i].setY(top + (flame1[i].y() - top) / 4 + h * 3 / 4);
        middle[i].setX(left + (flame1[i].x() - left) / 2 + w / 4);
        middle[i].setY(top + (flame1[i].y() - top) / 2 + h / 2 + 5);
        flame0[i].setX((int)(left + kx * flame0[i].x()));
        flame0[i].setY((int)(top + ky * flame0[i].y()));
        flame2[i].setX((int)(left + kx * flame2[i].x()));
        flame2[i].setY((int)(top + ky * flame2[i].y()));
        flame3[i].setX((int)(left + kx * flame3[i].x()));
        flame3[i].setY((int)(top + ky * flame3[i].y()));
    }
    static double flicker;
    static int range;
    if (k > 0.8)
        range = 3;
    else
        range = 2;
    flicker = random(range) / 10.0;
    double k1 = k - flicker;
    COLOR_RGB s1, s2, s3, cb, col1, col2, col3;
    s1.rgb = c1;
    s2.rgb = c2;
    s3.rgb = c3;
    cb.rgb = back;
    col3 = s3;
    col3.r = (uint)(k1 * s3.r + (1.0 - k1) * cb.r);
    col3.g = (uint)(k1 * s3.g + (1.0 - k1) * cb.g);
    col3.b = (uint)(k1 * s3.b + (1.0 - k1) * cb.b);
    col2 = s2;
    col2.r = (uint)(k * s2.r + (1.0 - k) * col3.r);
    col2.g = (uint)(k * s2.g + (1.0 - k) * col3.g);
    col2.b = (uint)(k * s2.b + (1.0 - k) * col3.b);
    col1 = s1;
    col1.r = (uint)(k * s1.r + (1.0 - k) * col2.r);
    col1.g = (uint)(k * s1.g + (1.0 - k) * col2.g);
    col1.b = (uint)(k * s1.b + (1.0 - k) * col2.b);
    for (i = 0; i < 95; i++) {
        flame0s[i] = flame0[i];
        flame2s[i] = flame2[i];
        flame3s[i] = flame3[i];
        flame1s[i] = flame1[i];
        inners[i] = inner[i];
        middles[i] = middle[i];
    }
    static int dy, dx;
    dy = random(4);
    dx = random(1);
    for (i = 16; i < 21; i++) {
        flame2s[i].setY(flame2[i].y() + dy);
        flame2s[i].setX(flame2[i].x() + dx);
        flame3s[i].setY(flame3[i].y() + dy);
        flame3s[i].setX(flame3[i].x() + dx);
    }
    for (i = 68; i < 80; i++) {
        flame2s[i].setY(flame2[i].y() + dy);
        flame2s[i].setX(flame2[i].x() + dx);
    }
    for (i = 40; i < 80; i++) {
        flame3s[i].setY(flame3[i].y() + dy);
        flame3s[i].setX(flame3[i].x() + dx);
    }
    for (i = 16; i < 45; i++) {
        flame0s[i].setY(flame0[i].y() + dy);
        flame0s[i].setX(flame0[i].x() + dx);
    }
    for (i = 47; i < 77; i++) {
        flame0s[i].setY(flame0[i].y() + dy);
        flame0s[i].setX(flame0[i].x() + dx);
    }
    for (i = 16; i < 77; i++) {
        flame1s[i].setY(flame1s[i].y() + dy);
        inners[i].setY(inners[i].y() + dy);
        middles[i].setY(middles[i].y() + dy);
        flame1s[i].setX(flame1s[i].x() + dx);
        inners[i].setX(inners[i].x() + dx);
        middles[i].setX(middles[i].x() + dx);
    }
    p->setBrush(QBrush(QColor(col3.rgb), Qt::SolidPattern));
    p->setPen(Qt::NoPen);
    if (type == 0)
        p->drawPolygon(flame0s);
    if (type == 1)
        p->drawPolygon(flame1s);
    if (type == 2)
        p->drawPolygon(flame2s);
    if (type == 3)
        p->drawPolygon(flame3s);
    p->setBrush(QBrush(QColor(col2.rgb), Qt::SolidPattern));
    p->drawPolygon(middles);
    p->setBrush(QBrush(QColor(col1.rgb), Qt::SolidPattern));
    p->drawPolygon(inners);
    int l1 = qRgb((int)(col3.r * 0.5 + cb.r * 0.5), (int)(col3.g * 0.5 + cb.g * 0.5), (int)(col3.b * 0.5 + cb.b * 0.5));
    int l2 = qRgb((int)(col3.r * 0.2 + cb.r * 0.8), (int)(col3.g * 0.2 + cb.g * 0.8), (int)(col3.b * 0.2 + cb.b * 0.8));
    if (type == 0)
        drawFlameLine(p, flame0s, 45, l1, l2);
    if (type == 1)
        drawFlameLine(p, flame1s, 45, l1, l2);
    if (type == 2)
        drawFlameLine(p, flame2s, 45, l1, l2);
    if (type == 3)
        drawFlameLine(p, flame3s, 22, l1, l2);
    l1 = qRgb((int)(col3.r * 0.5 + col2.r * 0.5), (int)(col3.g * 0.5 + col2.g * 0.5), (int)(col3.b * 0.5 + col2.b * 0.5));
    l2 = qRgb((int)(col2.r * 0.2 + col3.r * 0.8), (int)(col2.g * 0.2 + col3.g * 0.8), (int)(col2.b * 0.2 + col3.b * 0.8));
    drawFlameLine(p, middles, 45, l1, l2);
    l1 = qRgb((int)(col2.r * 0.5 + col1.r * 0.5), (int)(col2.g * 0.5 + col1.g * 0.5), (int)(col2.b * 0.5 + col1.b * 0.5));
    l2 = qRgb((int)(col1.r * 0.2 + col2.r * 0.8), (int)(col1.g * 0.2 + col2.g * 0.8), (int)(col1.b * 0.2 + col2.b * 0.8));
    drawFlameLine(p, inners, 45, l1, l2);
}
