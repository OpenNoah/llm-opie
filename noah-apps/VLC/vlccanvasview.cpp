/* vlccanvasview.cpp: VLCCanvasView, the canvas of the chemistry lab. See vlccanvasview.h. The
 * source name is the vendor's (its debug lines). */

#include <qpe/qpeapplication.h>
#include "vlccanvasview.h"
#include "vlcmainwindow.h"
#include "vlcdata.h"
#include "vlallbl.h"
#include "vlcbuble.h"
#include "vlcqingdao.h"
#include "vlcypmanager.h"
#include "vlccaseattr.h"
#include "vlcnoteedit.h"
#include "vlcbuttonset.h"
#include "vlccurvesetup.h"
#include "vlcaddleechdom.h"
#include "vlcprogramwnd.h"
#include "vlnmfilebrowser.h"
#include "vlpainter.h"
#include "nk2messagebox.h"
#include "nk2waitdialog.h"
#include <qapplication.h>
#include <qpopupmenu.h>
#include <qtimer.h>
#include <qimage.h>
#include <qfileinfo.h>
#include <qpaintdevice.h>     /* bitBlt */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>             /* clock */

extern QString PICS_PATH, DATA_PATH;      /* vlfile.cpp */
extern VLCMainWindow* g_pMainWindow;
void readDataFromFile(const QString& path, QStringList& list);   /* vlstorage.cpp */
void saveDataToFile(const QString& path, QStringList& list);

static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";
#include <iostream>
#include <qpushbutton.h>

#include <qpe/noahrootfs.h>
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif
#ifdef NOAH_HOST_PORT
#include <time.h>
/* The steps of an experiment are measured in processor time, which on the
 * device, always busy, is about the time that passes; here it is not. */
static int stepClock()
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (int)(unsigned)(t.tv_sec * 1000000ULL + t.tv_nsec / 1000);
}
#define clock() stepClock()
#endif

static QString s_strDelete("\xc8\xb7\xb6\xa8\xc9\xbe\xb3\xfd\xcb\xf9\xd1\xa1\xb5\xc4\xb6\xd4\xcf\xf3\xc2\xf0\xa3\xbf");
static QString s_strMenu[11] = {
    "\xb5\xe3\xc8\xbc",           /* 0 点燃 */
    "\xcf\xa8\xc3\xf0",           /* 1 熄灭 */
    "\xc7\xe3\xb5\xb9",           /* 2 倾倒 */
    "\xc8\xfb\xd7\xd3",           /* 3 塞子 */
    "\xc2\xcb\xd6\xbd",           /* 4 滤纸 */
    "\xca\xaf\xc3\xde\xcd\xf8",         /* 5 石棉网 */
    "\xcc\xed\xbc\xd3\xd2\xa9\xc6\xb7",       /* 6 添加药品 */
    "\xcc\xfa\xbc\xd0",           /* 7 铁夹 */
    "\xcc\xfa\xc8\xa6",           /* 8 铁圈 */
    "\xc9\xbe\xb3\xfd",           /* 9 删除 */
    "\xca\xf4\xd0\xd4"            /* 10 属性 */
};

/* Places a stopper relative to the picture's centre: x1, y1, x2, y2 are fractions of the
 * picture's width and height. no 1 is the first stopper, anything else the second. */
void VLCCanvasView::setRqGaiZi(int rq, double x1, double y1, double x2, double y2, int no)
{
    int w = myrq_bitmap[rq]->width();
    int h = myrq_bitmap[rq]->height();
    if (no == 1) {
        myrq[rq]->w60 = (int)(w * x1);
        myrq[rq]->w64 = (int)(h * y1);
        myrq[rq]->w68 = (int)(w * x2);
        myrq[rq]->w72 = (int)(h * y2);
    } else {
        myrq[rq]->w84 = (int)(w * x1);
        myrq[rq]->w88 = (int)(h * y1);
        myrq[rq]->w92 = (int)(w * x2);
        myrq[rq]->w96 = (int)(h * y2);
    }
}

/* The moved object is drawn as a red frame over the picture taken before the move. */
void VLCCanvasView::drawMovingObject()
{
    if (m_original.isNull())
        return;
    VLPainter p(&m_screen);
    p.setPen(red);
    p.setBrush(NoBrush);
    if (adjust_key > 100 && adjust_key < 400) {
        if (adjust_in == 12) {
            p.drawRect(myrq[adjust_no]->x + myrq[adjust_no]->zhu_shi.x - 2,
                       myrq[adjust_no]->y + myrq[adjust_no]->zhu_shi.y,
                       myrq[adjust_no]->zhu_shi.w12 + 3, myrq[adjust_no]->zhu_shi.w16);
        } else if (adjust_key == 301 && adjust_in != 0) {
            m_draw.draw_tiejt2_byNo(adjust_no, &p);
        } else {
            p.drawRect(myrq[adjust_no]->x - myrq_bitmap[adjust_no]->width() / 2 - 2,
                       myrq[adjust_no]->y - myrq_bitmap[adjust_no]->height() / 2 - 2,
                       myrq_bitmap[adjust_no]->width() + 4, myrq_bitmap[adjust_no]->height() + 4);
        }
    } else if (adjust_key == 1001) {
        m_draw.draw_dg_byNo(adjust_no, &p);
    } else if (adjust_key == 2000) {
        p.drawRect(mybutton[adjust_no].x - mybutton[adjust_no].w / 2,
                   mybutton[adjust_no].y - mybutton[adjust_no].h / 2,
                   mybutton[adjust_no].w, mybutton[adjust_no].h);
    } else if (adjust_key == 1000) {
        p.drawRect(zhu_shi_s[adjust_no].x - 2, zhu_shi_s[adjust_no].y,
                   zhu_shi_s[adjust_no].w12 + 3, zhu_shi_s[adjust_no].w16);
    } else if (adjust_key == 3000) {
        p.drawRect(fun_graph[adjust_no].x - 80, fun_graph[adjust_no].y - 60, 160, 120);
    }
    p.end();
    repaint(0, 0, width(), height(), false);
    m_screen = m_original;
}

void VLCCanvasView::set_rq_buble_and_deposit()
{
    QRect rect;
    for (int i = 0; i < myrq_count; i++) {
        if (myrq[i]->w8 > 100 && myrq[i]->w8 < 200) {
            rect = QRect(0, 0, myrq_bitmap[i]->width(), myrq_bitmap[i]->height());
            myrq_buble[i] = new TBuble(rect, 0xffffff, 0);
            myrq_deposit[i] = new TDeposit(rect);
        }
    }
}

void VLCCanvasView::setKey(E_CREATE_KEY key, OBJECT_MODEL_NO model)
{
    qDebug("ick: %d, icm: %d", key, model);
    creat_key = key;
    creat_model = model;
}

void VLCCanvasView::pause()
{
    doing_key = 2;
    m_timer->stop();
}

void VLCCanvasView::keepOn()
{
    m_keepOn = 0;
    now_t = clock();
    doing_key = 1;
    m_timer->start(60);
}

/* Moves or resizes the selected container by the pointer's way. The part adjust_in is 0 for all
 * of it, 1 or 2 for the clamp or ring of an iron stand, 1 to 4 for a corner of a wooden block or
 * a picture, 12 for the label. */
void VLCCanvasView::adjustRongQi()
{
    int x = mouse_X;
    int y = mouse_Y;
    int w, h;
    if (adjust_in == 0) {
        m_moveX = x - m_offsetX - myrq[adjust_no]->x;
        m_moveY = y - m_offsetY - myrq[adjust_no]->y;
        myrq[adjust_no]->x = x - m_offsetX;
        myrq[adjust_no]->y = y - m_offsetY;
        make_cong_shu_position(myrq[adjust_no]->name, m_moveX, m_moveY);
        make_dg_cong_shu_rq_position(myrq[adjust_no]->name, m_moveX, m_moveY);
    } else if (adjust_key == 301) {
        if (adjust_in == 1) {
            h = myrq[adjust_no]->w116;
            myrq[adjust_no]->w116 = myrq_bitmap[adjust_no]->height() / 2 + myrq[adjust_no]->y - y - m_offsetY;
            if (myrq[adjust_no]->w116 < 15)
                myrq[adjust_no]->w116 = 15;
            if (myrq[adjust_no]->w116 > 100)
                myrq[adjust_no]->w116 = 100;
            m_moveX = 0;
            m_moveY = h - myrq[adjust_no]->w116;
            make_cong_shu_position(myrq[adjust_no]->name, m_moveX, m_moveY);
        } else if (adjust_in == 2) {
            h = myrq[adjust_no]->w124;
            myrq[adjust_no]->w124 = myrq_bitmap[adjust_no]->height() / 2 + myrq[adjust_no]->y - y - m_offsetY;
            if (myrq[adjust_no]->w124 < 15)
                myrq[adjust_no]->w124 = 15;
            if (myrq[adjust_no]->w124 > 100)
                myrq[adjust_no]->w124 = 100;
            m_moveX = 0;
            m_moveY = h - myrq[adjust_no]->w124;
            make_cong_shu_position(myrq[adjust_no]->name, m_moveX, m_moveY);
        }
    } else if (adjust_key == 316) {
        m_moveX = x - m_offsetX - myrq[adjust_no]->x;
        m_moveY = y - m_offsetY - myrq[adjust_no]->y;
        w = myrq_bitmap[adjust_no]->width();
        h = myrq_bitmap[adjust_no]->height();
        if (adjust_in == 1) {
            w = abs(w - m_moveX);
            if (w < 10)
                return;
            h = abs(h - m_moveY);
            if (h < 10)
                return;
            *myrq_bitmap[adjust_no] = bitmap_mukuai.copy(0, 0, w, h);
            myrq[adjust_no]->x = m_oldX + (m_oldW - w) / 2;
            myrq[adjust_no]->y = m_oldY + (m_oldH - h) / 2;
        } else if (adjust_in == 2) {
            w = abs(w + m_moveX);
            if (w < 10)
                return;
            h = abs(h - m_moveY);
            if (h < 10)
                return;
            *myrq_bitmap[adjust_no] = bitmap_mukuai.copy(0, 0, w, h);
            myrq[adjust_no]->x = m_oldX - (m_oldW - w) / 2;
            myrq[adjust_no]->y = m_oldY + (m_oldH - h) / 2;
        } else if (adjust_in == 3) {
            w = abs(w - m_moveX);
            if (w < 10)
                return;
            h = abs(h + m_moveY);
            if (h < 10)
                return;
            *myrq_bitmap[adjust_no] = bitmap_mukuai.copy(0, 0, w, h);
            myrq[adjust_no]->x = m_oldX + (m_oldW - w) / 2;
            myrq[adjust_no]->y = m_oldY - (m_oldH - h) / 2;
        } else if (adjust_in == 4) {
            w = abs(w + m_moveX);
            if (w < 10)
                return;
            h = abs(h + m_moveY);
            if (h < 10)
                return;
            *myrq_bitmap[adjust_no] = bitmap_mukuai.copy(0, 0, w, h);
            myrq[adjust_no]->x = m_oldX - (m_oldW - w) / 2;
            myrq[adjust_no]->y = m_oldY - (m_oldH - h) / 2;
        } else {
            return;
        }
        m_offsetX = x - myrq[adjust_no]->x;
        m_offsetY = y - myrq[adjust_no]->y;
        make_cong_shu_position(myrq[adjust_no]->name, m_moveX, m_moveY);
        make_dg_cong_shu_rq_position(myrq[adjust_no]->name, m_moveX, m_moveY);
    } else if (adjust_key == 318) {
        m_moveX = x - m_offsetX - myrq[adjust_no]->x;
        m_moveY = y - m_offsetY - myrq[adjust_no]->y;
        w = myrq_bitmap[adjust_no]->width();
        h = myrq_bitmap[adjust_no]->height();
        if (adjust_in == 1) {
            w = abs(w - m_moveX);
            if (w < 10)
                return;
            h = abs(h - m_moveY);
            if (h < 10)
                return;
            *myrq_bitmap[adjust_no] = myrq_bitmap1[adjust_no]->smoothScale(w, h);
            myrq[adjust_no]->x = m_oldX + (m_oldW - w) / 2;
            myrq[adjust_no]->y = m_oldY + (m_oldH - h) / 2;
        } else if (adjust_in == 2) {
            w = abs(w + m_moveX);
            if (w < 10)
                return;
            h = abs(h - m_moveY);
            if (h < 10)
                return;
            *myrq_bitmap[adjust_no] = myrq_bitmap1[adjust_no]->smoothScale(w, h);
            myrq[adjust_no]->x = m_oldX - (m_oldW - w) / 2;
            myrq[adjust_no]->y = m_oldY + (m_oldH - h) / 2;
        } else if (adjust_in == 3) {
            w = abs(w - m_moveX);
            if (w < 10)
                return;
            h = abs(h + m_moveY);
            if (h < 10)
                return;
            *myrq_bitmap[adjust_no] = myrq_bitmap1[adjust_no]->smoothScale(w, h);
            myrq[adjust_no]->x = m_oldX + (m_oldW - w) / 2;
            myrq[adjust_no]->y = m_oldY - (m_oldH - h) / 2;
        } else if (adjust_in == 4) {
            w = abs(w + m_moveX);
            if (w < 10)
                return;
            h = abs(h + m_moveY);
            if (h < 10)
                return;
            *myrq_bitmap[adjust_no] = myrq_bitmap1[adjust_no]->smoothScale(w, h);
            myrq[adjust_no]->x = m_oldX - (m_oldW - w) / 2;
            myrq[adjust_no]->y = m_oldY - (m_oldH - h) / 2;
        } else {
            return;
        }
        m_offsetX = x - myrq[adjust_no]->x;
        m_offsetY = y - myrq[adjust_no]->y;
        make_cong_shu_position(myrq[adjust_no]->name, m_moveX, m_moveY);
        make_dg_cong_shu_rq_position(myrq[adjust_no]->name, m_moveX, m_moveY);
    } else if (adjust_in == 12) {
        myrq[adjust_no]->zhu_shi.x = x - m_offsetX;
        myrq[adjust_no]->zhu_shi.y = y - m_offsetY;
    }
}

/* Moves or resizes the selected object by the pointer's way. */
void VLCCanvasView::adjustObject()
{
    int x = mouse_X;
    int y = mouse_Y;
    if (adjust_key > 100 && adjust_key < 400) {
        adjustRongQi();
    } else if (adjust_key == 1001) {
        if (adjust_in == 0) {
            m_moveX = x - m_offsetX - mydg[adjust_no]->x1;
            m_moveY = y - m_offsetY - mydg[adjust_no]->y1;
            mydg[adjust_no]->x1 = x - m_offsetX;
            mydg[adjust_no]->y1 = y - m_offsetY;
            mydg[adjust_no]->x2 += m_moveX;
            mydg[adjust_no]->y2 += m_moveY;
        } else if (adjust_in == 1) {
            m_moveX = x - m_offsetX - mydg[adjust_no]->x1;
            m_moveY = y - m_offsetY - mydg[adjust_no]->y1;
            if (mydg[adjust_no]->shape == 3) {
                mydg[adjust_no]->x1 = x - m_offsetX;
                m_moveY = 0;
            } else if (mydg[adjust_no]->shape == 4) {
                mydg[adjust_no]->y1 = y - m_offsetY;
                m_moveX = 0;
            } else {
                mydg[adjust_no]->x1 = x - m_offsetX;
                mydg[adjust_no]->y1 = y - m_offsetY;
            }
        } else if (adjust_in == 2) {
            /* the two ways are swapped here (end 1 has them right); make_dg_cong_shu_position
             * does not use them */
            m_moveX = x - m_offsetX - mydg[adjust_no]->x2;
            m_moveY = y - m_offsetY - mydg[adjust_no]->y2;
            if (mydg[adjust_no]->shape == 3) {
                mydg[adjust_no]->x2 = x - m_offsetX;
                m_moveX = 0;
            } else if (mydg[adjust_no]->shape == 4) {
                mydg[adjust_no]->y2 = y - m_offsetY;
                m_moveY = 0;
            } else {
                mydg[adjust_no]->x2 = x - m_offsetX;
                mydg[adjust_no]->y2 = y - m_offsetY;
            }
        } else {
            if (mydg[adjust_no]->shape == 3)
                mydg[adjust_no]->y2 = mydg[adjust_no]->y1;
            else if (mydg[adjust_no]->shape == 4)
                mydg[adjust_no]->x2 = mydg[adjust_no]->x1;
        }
        for (int i = 0; i < mydg_count; i++) {
            mydg[i]->done1 = 0;
            mydg[i]->done2 = 0;
        }
        make_dg_cong_shu_position(mydg[adjust_no]->name, m_moveX, m_moveY);
    } else if (adjust_key == 2000) {
        if (adjust_in == 0) {
            m_moveX = x - m_offsetX - mybutton[adjust_no].x;
            m_moveY = y - m_offsetY - mybutton[adjust_no].y;
            mybutton[adjust_no].x = x - m_offsetX;
            mybutton[adjust_no].y = y - m_offsetY;
        } else {
            m_moveX = x - m_offsetX - mybutton[adjust_no].x;
            m_moveY = y - m_offsetY - mybutton[adjust_no].y;
            if (adjust_in == 1) {
                if (mybutton[adjust_no].w - m_moveX < 10 || mybutton[adjust_no].h - m_moveY < 10)
                    return;
                mybutton[adjust_no].w = abs(mybutton[adjust_no].w - m_moveX);
                mybutton[adjust_no].h = abs(mybutton[adjust_no].h - m_moveY);
                mybutton[adjust_no].x = m_oldX + (m_oldW - mybutton[adjust_no].w) / 2;
                mybutton[adjust_no].y = m_oldY + (m_oldH - mybutton[adjust_no].h) / 2;
            } else if (adjust_in == 2) {
                if (mybutton[adjust_no].w + m_moveX < 10 || mybutton[adjust_no].h - m_moveY < 10)
                    return;
                mybutton[adjust_no].w = abs(mybutton[adjust_no].w + m_moveX);
                mybutton[adjust_no].h = abs(mybutton[adjust_no].h - m_moveY);
                mybutton[adjust_no].x = m_oldX - (m_oldW - mybutton[adjust_no].w) / 2;
                mybutton[adjust_no].y = m_oldY + (m_oldH - mybutton[adjust_no].h) / 2;
            } else if (adjust_in == 3) {
                if (mybutton[adjust_no].w - m_moveX < 10 || mybutton[adjust_no].h + m_moveY < 10)
                    return;
                mybutton[adjust_no].w = abs(mybutton[adjust_no].w - m_moveX);
                mybutton[adjust_no].h = abs(mybutton[adjust_no].h + m_moveY);
                mybutton[adjust_no].x = m_oldX + (m_oldW - mybutton[adjust_no].w) / 2;
                mybutton[adjust_no].y = m_oldY - (m_oldH - mybutton[adjust_no].h) / 2;
            } else if (adjust_in == 4) {
                if (mybutton[adjust_no].w + m_moveX < 10 || mybutton[adjust_no].h + m_moveY < 10)
                    return;
                mybutton[adjust_no].w = abs(mybutton[adjust_no].w + m_moveX);
                mybutton[adjust_no].h = abs(mybutton[adjust_no].h + m_moveY);
                mybutton[adjust_no].x = m_oldX - (m_oldW - mybutton[adjust_no].w) / 2;
                mybutton[adjust_no].y = m_oldY - (m_oldH - mybutton[adjust_no].h) / 2;
            } else {
                return;
            }
            m_offsetX = x - mybutton[adjust_no].x;
            m_offsetY = y - mybutton[adjust_no].y;
        }
    } else if (adjust_key == 1000) {
        m_moveX = x - m_offsetX - zhu_shi_s[adjust_no].x;
        m_moveY = y - m_offsetY - zhu_shi_s[adjust_no].y;
        zhu_shi_s[adjust_no].x = x - m_offsetX;
        zhu_shi_s[adjust_no].y = y - m_offsetY;
    } else if (adjust_key == 3000) {
        m_moveX = x - m_offsetX - fun_graph[adjust_no].x;
        m_moveY = y - m_offsetY - fun_graph[adjust_no].y;
        fun_graph[adjust_no].x = x - m_offsetX;
        fun_graph[adjust_no].y = y - m_offsetY;
    }
}

/* While the experiment runs, a dropper, burette or separating funnel shows control buttons:
 * finds the one at (x, y) and sets adjust_in to its number. */
int VLCCanvasView::findControlButton(int x, int y)
{
    if (doing_key != 1)
        return 0;
    if (adjust_key != 204 && !(adjust_key == 207 || adjust_key == 208) && adjust_key != 211)
        return 0;
    int count = adjust_key == 204 ? 2 : 3;
    QRect rect;
    for (int i = 0; i < count; i++) {
        rect = m_draw.getControlButtonRect(adjust_no, i);
        if (x >= rect.left() && x <= rect.right() && y >= rect.top() && y <= rect.bottom()) {
            adjust_in = i + 1;
            return 1;
        }
    }
    return 0;
}

/* Selects the object at (x, y): sets adjust_key, adjust_no, adjust_in and the press's place in
 * the object. Returns 0 and adjust_key -1 if there is none. The order is the ends of the tubes,
 * the tubes, the parts of the iron stands, the slanted glass rods, the buttons, the containers,
 * the wooden blocks, the iron stands, the labels, the notes, the curves, the pictures. */
int VLCCanvasView::findObject(int x, int y)
{
    if (findControlButton(x, y)) {
        m_offsetX = x - myrq[adjust_no]->x;
        m_offsetY = y - myrq[adjust_no]->y;
        return 1;
    }
    adjust_key = 0;
    adjust_no = 0;
    adjust_in = 0;
    for (int i = 0; i < mydg_count; i++) {
        if (x > mydg[i]->x1 - 4 && x < mydg[i]->x1 + 4 && y > mydg[i]->y1 - 4 && y < mydg[i]->y1 + 4) {
            adjust_key = 1001;
            adjust_no = i;
            adjust_in = 1;
            m_offsetX = x - mydg[i]->x1;
            m_offsetY = y - mydg[i]->y1;
            return 1;
        }
        if (x > mydg[i]->x2 - 4 && x < mydg[i]->x2 + 4 && y > mydg[i]->y2 - 4 && y < mydg[i]->y2 + 4) {
            adjust_key = 1001;
            adjust_no = i;
            adjust_in = 2;
            m_offsetX = x - mydg[i]->x2;
            m_offsetY = y - mydg[i]->y2;
            return 1;
        }
    }
    int no = find_dao_guan(x, y);
    if (no != -1) {
        adjust_key = 1001;
        adjust_no = no;
        m_offsetX = x - mydg[no]->x1;
        m_offsetY = y - mydg[no]->y1;
        return 1;
    }
    for (int i = 0; i < myrq_count; i++) {
        if (myrq[i]->w8 == 301) {
            int x0 = myrq[i]->x - myrq_bitmap[i]->width() / 2;
            int y0 = myrq[i]->y + myrq_bitmap[i]->height() / 2;
            if (myrq[i]->w104 != 0) {
                int x1 = x0;
                if (myrq[i]->w12 == 1)
                    x1 = x0 + (myrq_bitmap[i]->width() - myrq_bitmap_black[i]->width()) / 2;
                int y1 = y0 - myrq[i]->w116;
                if (QRect(x1, y1, myrq_bitmap_black[i]->width(), myrq_bitmap_black[i]->height()).contains(x, y)) {
                    adjust_key = 301;
                    adjust_no = i;
                    adjust_in = 1;
                    m_offsetY = myrq_bitmap[i]->height() / 2 - y + myrq[i]->y - myrq[i]->w116;
                    return 1;
                }
            }
            if (myrq[i]->w108 != 0) {
                int y1 = y0 - myrq[i]->w124;
                if (QRect(x0, y1, myrq_bitmap_white[i]->width(), myrq_bitmap_white[i]->height()).contains(x, y)) {
                    adjust_key = 301;
                    adjust_no = i;
                    adjust_in = 2;
                    m_offsetY = myrq_bitmap[i]->height() / 2 - y + myrq[i]->y - myrq[i]->w124;
                    return 1;
                }
            }
        }
    }
    for (int i = 0; i < myrq_count; i++) {
        if (myrq[i]->w8 == 311 && myrq[i]->w12 == 2) {
            double l1 = sqrt((double)(x - (myrq[i]->x + myrq[i]->w60)) * (double)(x - (myrq[i]->x + myrq[i]->w60))
                             + (double)(y - (myrq[i]->y + myrq[i]->w64)) * (double)(y - (myrq[i]->y + myrq[i]->w64)));
            double l2 = sqrt((double)(x - (myrq[i]->x + myrq[i]->w68)) * (double)(x - (myrq[i]->x + myrq[i]->w68))
                             + (double)(y - (myrq[i]->y + myrq[i]->w72)) * (double)(y - (myrq[i]->y + myrq[i]->w72)));
            double l = sqrt((double)(myrq[i]->w60 - myrq[i]->w68) * (double)(myrq[i]->w60 - myrq[i]->w68)
                            + (double)(myrq[i]->w64 - myrq[i]->w72) * (double)(myrq[i]->w64 - myrq[i]->w72));
            if (fabs(l1 + l2 - l) <= 2) {
                adjust_key = myrq[i]->w8;
                adjust_no = i;
                m_offsetX = x - myrq[i]->x;
                m_offsetY = y - myrq[i]->y;
                return 1;
            }
        }
    }
    for (int i = 0; i < 100; i++) {
        if (mybutton[i].type == 0)
            break;
        if (x > mybutton[i].x - mybutton[i].w / 2 - 4 && x < mybutton[i].x + mybutton[i].w / 2 + 4
            && y > mybutton[i].y - mybutton[i].h / 2 - 4 && y < mybutton[i].y + mybutton[i].h / 2 + 4) {
            adjust_key = 2000;
            adjust_no = i;
            if (x > mybutton[i].x - mybutton[i].w / 2 - 4 && x < mybutton[i].x - mybutton[i].w / 2 + 4
                && y > mybutton[i].y - mybutton[i].h / 2 - 4 && y < mybutton[i].y - mybutton[i].h / 2 + 4)
                adjust_in = 1;
            if (x > mybutton[i].x + mybutton[i].w / 2 - 4 && x < mybutton[i].x + mybutton[i].w / 2 + 4
                && y > mybutton[i].y - mybutton[i].h / 2 - 4 && y < mybutton[i].y - mybutton[i].h / 2 + 4)
                adjust_in = 2;
            if (x > mybutton[i].x - mybutton[i].w / 2 - 4 && x < mybutton[i].x - mybutton[i].w / 2 + 4
                && y > mybutton[i].y + mybutton[i].h / 2 - 4 && y < mybutton[i].y + mybutton[i].h / 2 + 4)
                adjust_in = 3;
            if (x > mybutton[i].x + mybutton[i].w / 2 - 4 && x < mybutton[i].x + mybutton[i].w / 2 + 4
                && y > mybutton[i].y + mybutton[i].h / 2 - 4 && y < mybutton[i].y + mybutton[i].h / 2 + 4)
                adjust_in = 4;
            m_oldW = mybutton[i].w;
            m_oldH = mybutton[i].h;
            m_oldX = mybutton[i].x;
            m_oldY = mybutton[i].y;
            m_offsetX = x - mybutton[i].x;
            m_offsetY = y - mybutton[i].y;
            return 1;
        }
    }
    for (int i = 0; i < myrq_count; i++) {
        if (myrq[i]->w8 == 301 || myrq[i]->w8 == 316 || myrq[i]->w8 == 318)
            continue;
        if (myrq[i]->w8 == 311 && myrq[i]->w12 == 2)
            continue;
        if (myrq[i]->w8 == 204 || myrq[i]->w8 == 101 || myrq[i]->w8 == 207 || myrq[i]->w8 == 208
            || myrq[i]->w8 == 303 || myrq[i]->w8 == 311) {
            if (x > myrq[i]->x - myrq_bitmap[i]->width() / 2 - 3 && x < myrq[i]->x + 2 + myrq_bitmap[i]->width() / 2
                && y > myrq[i]->y - myrq_bitmap[i]->height() / 2 && y < myrq[i]->y + myrq_bitmap[i]->height() / 2) {
                adjust_key = myrq[i]->w8;
                adjust_no = i;
                adjust_in = 0;
                m_offsetX = x - myrq[i]->x;
                m_offsetY = y - myrq[i]->y;
                return 1;
            }
        } else {
            if (x > myrq[i]->x - myrq_bitmap[i]->width() / 2 && x < myrq[i]->x + myrq_bitmap[i]->width() / 2
                && y > myrq[i]->y - myrq_bitmap[i]->height() / 2 && y < myrq[i]->y + myrq_bitmap[i]->height() / 2) {
                adjust_key = myrq[i]->w8;
                adjust_no = i;
                adjust_in = 0;
                m_offsetX = x - myrq[i]->x;
                m_offsetY = y - myrq[i]->y;
                return 1;
            }
        }
    }
    for (int i = 0; i < myrq_count; i++) {
        if (x > myrq[i]->x - myrq_bitmap[i]->width() / 2 - 4 && x < myrq[i]->x + myrq_bitmap[i]->width() / 2 + 4
            && y > myrq[i]->y - myrq_bitmap[i]->height() / 2 - 4 && y < myrq[i]->y + myrq_bitmap[i]->height() / 2 + 4) {
            if (myrq[i]->w8 == 316) {
                adjust_key = myrq[i]->w8;
                adjust_no = i;
                if (x > myrq[i]->x - myrq_bitmap[i]->width() / 2 - 4 && x < myrq[i]->x - myrq_bitmap[i]->width() / 2 + 4
                    && y > myrq[i]->y - myrq_bitmap[i]->height() / 2 - 4 && y < myrq[i]->y - myrq_bitmap[i]->height() / 2 + 4)
                    adjust_in = 1;
                if (x > myrq[i]->x + myrq_bitmap[i]->width() / 2 - 4 && x < myrq[i]->x + myrq_bitmap[i]->width() / 2 + 4
                    && y > myrq[i]->y - myrq_bitmap[i]->height() / 2 - 4 && y < myrq[i]->y - myrq_bitmap[i]->height() / 2 + 4)
                    adjust_in = 2;
                if (x > myrq[i]->x - myrq_bitmap[i]->width() / 2 - 4 && x < myrq[i]->x - myrq_bitmap[i]->width() / 2 + 4
                    && y > myrq[i]->y + myrq_bitmap[i]->height() / 2 - 4 && y < myrq[i]->y + myrq_bitmap[i]->height() / 2 + 4)
                    adjust_in = 3;
                if (x > myrq[i]->x + myrq_bitmap[i]->width() / 2 - 4 && x < myrq[i]->x + myrq_bitmap[i]->width() / 2 + 4
                    && y > myrq[i]->y + myrq_bitmap[i]->height() / 2 - 4 && y < myrq[i]->y + myrq_bitmap[i]->height() / 2 + 4)
                    adjust_in = 4;
                m_oldW = myrq_bitmap[i]->width();
                m_oldH = myrq_bitmap[i]->height();
                m_oldX = myrq[i]->x;
                m_oldY = myrq[i]->y;
                m_offsetX = x - myrq[i]->x;
                m_offsetY = y - myrq[i]->y;
                return 1;
            }
        }
    }
    for (int i = 0; i < myrq_count; i++) {
        if (x > myrq[i]->x - myrq_bitmap[i]->width() / 2 && x < myrq[i]->x + myrq_bitmap[i]->width() / 2
            && y > myrq[i]->y - myrq_bitmap[i]->height() / 2 && y < myrq[i]->y + myrq_bitmap[i]->height() / 2) {
            if (myrq[i]->w8 == 301) {
                adjust_key = myrq[i]->w8;
                adjust_no = i;
                m_offsetX = x - myrq[i]->x;
                m_offsetY = y - myrq[i]->y;
                return 1;
            }
        }
    }
    for (int i = 0; i < myrq_count; i++) {
        if (x > myrq[i]->x + myrq[i]->zhu_shi.x && x < myrq[i]->x + myrq[i]->zhu_shi.x + myrq[i]->zhu_shi.w12
            && y > myrq[i]->y + myrq[i]->zhu_shi.y && y < myrq[i]->y + myrq[i]->zhu_shi.y + myrq[i]->zhu_shi.w16) {
            if (myrq[i]->w8 == 301 || myrq[i]->w8 == 316 || myrq[i]->w8 == 318)
                continue;
            if (myrq[i]->w8 == 311 && myrq[i]->w12 == 2)
                continue;
            adjust_key = myrq[i]->w8;
            adjust_no = i;
            adjust_in = 12;
            m_offsetX = x - myrq[i]->zhu_shi.x;
            m_offsetY = y - myrq[i]->zhu_shi.y;
            return 1;
        }
    }
    for (int i = 0; i < 100; i++) {
        if (zhu_shi_s[i].flag == 0)
            break;
        if (QRect(zhu_shi_s[i].x, zhu_shi_s[i].y, zhu_shi_s[i].w12, zhu_shi_s[i].w16).contains(x, y)) {
            adjust_key = 1000;
            adjust_no = i;
            m_offsetX = x - zhu_shi_s[i].x;
            m_offsetY = y - zhu_shi_s[i].y;
            return 1;
        }
    }
    for (int i = 0; i < 10; i++) {
        if (fun_graph[i].type == 0)
            break;
        if (QRect(fun_graph[i].x - 80, fun_graph[i].y - 60, 160, 120).contains(x, y)) {
            adjust_key = 3000;
            adjust_no = i;
            m_offsetX = x - fun_graph[i].x;
            m_offsetY = y - fun_graph[i].y;
            return 1;
        }
    }
    for (int i = 0; i < myrq_count; i++) {
        if (x > myrq[i]->x - myrq_bitmap[i]->width() / 2 - 4 && x < myrq[i]->x + myrq_bitmap[i]->width() / 2 + 4
            && y > myrq[i]->y - myrq_bitmap[i]->height() / 2 - 4 && y < myrq[i]->y + myrq_bitmap[i]->height() / 2 + 4) {
            if (myrq[i]->w8 == 318) {
                adjust_key = myrq[i]->w8;
                adjust_no = i;
                if (x > myrq[i]->x - myrq_bitmap[i]->width() / 2 - 4 && x < myrq[i]->x - myrq_bitmap[i]->width() / 2 + 4
                    && y > myrq[i]->y - myrq_bitmap[i]->height() / 2 - 4 && y < myrq[i]->y - myrq_bitmap[i]->height() / 2 + 4)
                    adjust_in = 1;
                if (x > myrq[i]->x + myrq_bitmap[i]->width() / 2 - 4 && x < myrq[i]->x + myrq_bitmap[i]->width() / 2 + 4
                    && y > myrq[i]->y - myrq_bitmap[i]->height() / 2 - 4 && y < myrq[i]->y - myrq_bitmap[i]->height() / 2 + 4)
                    adjust_in = 2;
                if (x > myrq[i]->x - myrq_bitmap[i]->width() / 2 - 4 && x < myrq[i]->x - myrq_bitmap[i]->width() / 2 + 4
                    && y > myrq[i]->y + myrq_bitmap[i]->height() / 2 - 4 && y < myrq[i]->y + myrq_bitmap[i]->height() / 2 + 4)
                    adjust_in = 3;
                if (x > myrq[i]->x + myrq_bitmap[i]->width() / 2 - 4 && x < myrq[i]->x + myrq_bitmap[i]->width() / 2 + 4
                    && y > myrq[i]->y + myrq_bitmap[i]->height() / 2 - 4 && y < myrq[i]->y + myrq_bitmap[i]->height() / 2 + 4)
                    adjust_in = 4;
                m_oldW = myrq_bitmap[i]->width();
                m_oldH = myrq_bitmap[i]->height();
                m_oldX = myrq[i]->x;
                m_oldY = myrq[i]->y;
                m_offsetX = x - myrq[i]->x;
                m_offsetY = y - myrq[i]->y;
                return 1;
            }
        }
    }
    adjust_key = -1;
    return 0;
}

QColor VLCCanvasView::backgroundColor() const
{
    return QColor(groundcolor);
}

void VLCCanvasView::paintEvent(QPaintEvent*)
{
    bitBlt(this, 0, 0, &m_screen);
}

/* key 0: draws the objects marked can_draw_... on the back picture; else the back picture and
 * the marked objects on the screen. */
void VLCCanvasView::redraw(long key)
{
    if (key == 0) {
        m_back.fill(backgroundColor());
        m_draw.redraw(m_back);
    } else {
        m_screen = m_back;
        m_draw.redraw(m_screen);
        repaint(0, 0, width(), height(), false);
    }
}

void VLCCanvasView::procTieQuan()
{
    qDebug("[%s:%d]%s", "vlccanvasview.cpp", 4298, "procTieQuan");
    if (myrq[adjust_no]->w108 == 1 || myrq[adjust_no]->w108 == 2)
        myrq[adjust_no]->w108 = 0;
    else
        myrq[adjust_no]->w108 = 1;
    make_cong_shu();
    make_dg_cong_shu();
    redraw(1);
}

void VLCCanvasView::procTieJia()
{
    qDebug("[%s:%d]%s", "vlccanvasview.cpp", 4284, "procTieJia");
    if (myrq[adjust_no]->w104 == 1)
        myrq[adjust_no]->w104 = 0;
    else
        myrq[adjust_no]->w104 = 1;
    make_cong_shu();
    make_dg_cong_shu();
    redraw(1);
}

void VLCCanvasView::procShiMianWang()
{
    qDebug("[%s:%d]%s", "vlccanvasview.cpp", 4256, "procShiMianWang");
    if (myrq[adjust_no]->w108 == 2)
        myrq[adjust_no]->w108 = 1;
    else
        myrq[adjust_no]->w108 = 2;
    make_cong_shu();
    make_dg_cong_shu();
    redraw(1);
}

void VLCCanvasView::procSaiZi()
{
    qDebug("[%s:%d]%s", "vlccanvasview.cpp", 4208, "procSaiZi");
    if (myrq[adjust_no]->w56 == 0) {
        myrq[adjust_no]->w56 = 1;
        myrq[adjust_no]->w80 = 1;
    } else {
        myrq[adjust_no]->w56 = 0;
        myrq[adjust_no]->w80 = 0;
    }
    make_cong_shu();
    make_dg_cong_shu();
    redraw(1);
}

void VLCCanvasView::procDianRan()
{
    qDebug("[%s:%d]%s", "vlccanvasview.cpp", 3944, "procDianRan");
    if (myrq[adjust_no]->w56 == 0)
        myrq[adjust_no]->w56 = 1;
    else
        myrq[adjust_no]->w56 = 0;
    g_bSetJiujd = true;
    redraw(1);
}

void VLCCanvasView::procXiMie()
{
    qDebug("[%s:%d]%s", "vlccanvasview.cpp", 3957, "procXiMie");
    procDianRan();
}

/* The second end of a new tube follows the pointer. */
void VLCCanvasView::adjustUnfinishedDaoGuan()
{
    int key = mouse_down_key;
    mouse_down_key = 1;
    mydg[mydg_count - 1]->x2 = mouse_X;
    mydg[mydg_count - 1]->y2 = mouse_Y;
    if (mydg[mydg_count - 1]->shape == 3)
        mydg[mydg_count - 1]->y2 = mydg[mydg_count - 1]->y1;
    if (mydg[mydg_count - 1]->shape == 4)
        mydg[mydg_count - 1]->x2 = mydg[mydg_count - 1]->x1;
    for (int i = 0; i < myrq_count; i++)
        can_draw_rq[i] = false;
    can_draw_dg[mydg_count - 1] = true;
    can_draw_rq_key = false;
    can_draw_dg_key = false;
    redraw(1);
    can_draw_dg[mydg_count - 1] = false;
    mouse_down_key = key;
}

void VLCCanvasView::mouseMoveEvent(QMouseEvent* e)
{
    QWidget::mouseMoveEvent(e);
    if (e == 0)
        return;
    mouse_X = e->x();
    mouse_Y = e->y();
    if (m_daoGuanDoing == 1 && creat_key == 1001) {
        adjustUnfinishedDaoGuan();
        if (doing_key == 0)
            m_modified = 1;
        return;
    }
    if (creat_key == 0 && adjust_key > 0 && mouse_down_key == 1) {
        if (m_pressTimer->isActive() && !(fabs(m_pressX - mouse_X) > 2 || fabs(m_pressY - mouse_Y) > 2))
            return;
        m_pressTimer->stop();
        if ((adjust_key == 204 || adjust_key == 207 || adjust_key == 208 || adjust_key == 211) && adjust_in != 0)
            return;
        adjustObject();
        if (doing_key == 0)
            m_modified = 1;
        drawMovingObject();
        g_bSetJiujd = true;
    }
}

/* The place of container no in t_myrq_fcs, or -1. */
inline int tmyrq_index_of(int no)
{
    for (int i = 0; i < t_myrq_fcs_count; i++)
        if (t_myrq_fcs[i]->name == myrq[no]->name)
            return i;
    return -1;
}

/* Runs program no of the experiment (0: the main program, else a button's). On an error it
 * pauses and offers the program editor. */
int VLCCanvasView::execScript(int no)
{
    if (runcx(no))
        return 1;
    if (errortype == 100) {
        emit stoped();
        NK2MessageBox::warning(this, QString(""), tr("\xc7\xeb\xcf\xc8\xb1\xa3\xb4\xe6\xb5\xb1\xc7\xb0\xb5\xc4\xca\xb5\xd1\xe9!"), QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    pause();
    if (!VLCProgramWnd::error(errorbh, errorhs, this)) {
        emit stoped();
        return 0;
    }
    keepOn();
    return 1;
}

/* Presses the button at (x, y) of a running experiment. */
int VLCCanvasView::findButtonObject(int x, int y)
{
    for (int i = 0; i < 100; i++) {
        if (mybutton[i].type == 0)
            break;
        if (x > mybutton[i].x - mybutton[i].w / 2 && x < mybutton[i].x + mybutton[i].w / 2
            && y > mybutton[i].y - mybutton[i].h / 2 && y < mybutton[i].y + mybutton[i].h / 2) {
            read_bl();
            if (!execScript(i + 1))
                return 1;
            write_bl_back();
            return 1;
        }
    }
    return 0;
}

/* The long-press menu of the selected object. */
void VLCCanvasView::initPopupMenu()
{
    if (m_popMenu == 0) {
        m_popMenu = new QPopupMenu(this);
        m_popMenu->setFont(font());
    }
    m_popMenu->clear();
    switch (adjust_key) {
    case 101:
    case 103:
    case 104:
    case 105:
    case 106:
    case 201:
    case 202:
        if ((adjust_key != 101 || myrq[adjust_no]->w12 != 97) && myrq[adjust_no]->w56 == 0) {
            m_popMenu->insertItem(tr(s_strMenu[2].latin1()), 2);
            m_popMenu->setItemChecked(2, myrq[adjust_no]->w24 != 0);
            if (myrq[adjust_no]->w24 != 0)
                goto container;
        }
    case 107:
    case 108:
        if (adjust_key != 107 || myrq[adjust_no]->w24 != 1) {
            m_popMenu->insertItem(tr(s_strMenu[3].latin1()), 3);
            m_popMenu->setItemChecked(3, myrq[adjust_no]->w56 != 0);
        }
        goto container;
    case 209:
        m_popMenu->insertItem(tr(s_strMenu[4].latin1()), 4);
        m_popMenu->setItemChecked(4, myrq[adjust_no]->w108 != 0);
        goto container;
    case 102:
    case 121:
        m_popMenu->insertItem(tr(s_strMenu[2].latin1()), 2);
        m_popMenu->setItemChecked(2, myrq[adjust_no]->w24 != 0);
    case 204:
    case 207:
    case 208:
    case 210:
    case 211:
    case 212:
    container:
        m_popMenu->insertItem(tr(s_strMenu[6].latin1()), 6);
    case 1000:
    case 2000:
    case 3000:
        m_popMenu->insertItem(tr(s_strMenu[9].latin1()), 9);
        m_popMenu->insertItem(tr(s_strMenu[10].latin1()), 10);
        break;
    case 302:
        if (myrq[adjust_no]->w56 != 0)
            m_popMenu->insertItem(tr(s_strMenu[0].latin1()), 0);
        else
            m_popMenu->insertItem(tr(s_strMenu[1].latin1()), 1);
        goto other;
    case 301:
        m_popMenu->insertItem(tr(s_strMenu[7].latin1()), 7);
        m_popMenu->insertItem(tr(s_strMenu[8].latin1()), 8);
        m_popMenu->insertItem(tr(s_strMenu[5].latin1()), 5);
        m_popMenu->setItemChecked(7, myrq[adjust_no]->w104 != 0);
        m_popMenu->setItemChecked(8, myrq[adjust_no]->w108 != 0);
        m_popMenu->setItemChecked(5, myrq[adjust_no]->w108 == 2);
    default:
    other:
        m_popMenu->insertItem(tr(s_strMenu[9].latin1()), 9);
        break;
    }
}

/* Loads the pictures of all containers and curves, after the experiment was read or the picture
 * set changed. */
void VLCCanvasView::set_rq_bitmap()
{
    for (int i = 0; i < myrq_count; i++) {
        switch (myrq[i]->w8) {
        case 101:
            if (myrq[i]->w12 == 0) {
                if (myrq[i]->w24 == 0) {
                    myrq_bitmap_white[i]->load(bitmap_path + "sg0.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_sg0.bmp");
                } else if (myrq[i]->w24 == 2) {
                    myrq_bitmap_white[i]->load(bitmap_path + "dsg.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_dsg.bmp");
                }
            } else if (myrq[i]->w12 == 45) {
                if (myrq[i]->w24 == 0) {
                    myrq_bitmap_white[i]->load(bitmap_path + "sg45.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_sg45.bmp");
                } else if (myrq[i]->w24 == 2) {
                    myrq_bitmap_white[i]->load(bitmap_path + "dsg.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_dsg.bmp");
                }
            } else if (myrq[i]->w12 == 97) {
                myrq_bitmap_white[i]->load(bitmap_path + "sg97.bmp");
                myrq_bitmap_black[i]->load(bitmap_path + "_sg97.bmp");
            }
            *myrq_bitmap[i] = myrq_bitmap_white[i]->copy();
            break;
        case 102:
            if (myrq[i]->w12 == 100) {
                if (myrq[i]->w24 == 0) {
                    myrq_bitmap_white[i]->load(bitmap_path + "sb100.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_sb100.bmp");
                } else if (myrq[i]->w24 == 2) {
                    myrq_bitmap_white[i]->load(bitmap_path + "dsb100.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_dsb100.bmp");
                }
            } else if (myrq[i]->w12 == 200) {
                if (myrq[i]->w24 == 0) {
                    myrq_bitmap_white[i]->load(bitmap_path + "sb200.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_sb200.bmp");
                } else if (myrq[i]->w24 == 2) {
                    myrq_bitmap_white[i]->load(bitmap_path + "dsb200.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_dsb200.bmp");
                }
            } else if (myrq[i]->w12 == 500) {
                if (myrq[i]->w24 == 0) {
                    myrq_bitmap_white[i]->load(bitmap_path + "sb500.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_sb500.bmp");
                } else if (myrq[i]->w24 == 2) {
                    myrq_bitmap_white[i]->load(bitmap_path + "dsb500.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_dsb500.bmp");
                }
            }
            *myrq_bitmap[i] = myrq_bitmap_white[i]->copy();
            break;
        case 103:
            if (myrq[i]->w12 == 100) {
                if (myrq[i]->w24 == 0) {
                    myrq_bitmap_white[i]->load(bitmap_path + "zxp100.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_zxp100.bmp");
                } else if (myrq[i]->w24 == 2) {
                    myrq_bitmap_white[i]->load(bitmap_path + "dzxp100.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_dzxp100.bmp");
                }
            } else if (myrq[i]->w12 == 250) {
                if (myrq[i]->w24 == 0) {
                    myrq_bitmap_white[i]->load(bitmap_path + "zxp250.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_zxp250.bmp");
                } else if (myrq[i]->w24 == 2) {
                    myrq_bitmap_white[i]->load(bitmap_path + "dzxp250.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_dzxp250.bmp");
                }
            }
            *myrq_bitmap[i] = myrq_bitmap_white[i]->copy();
            break;
        case 104:
            if (myrq[i]->w12 == 100) {
                if (myrq[i]->w24 == 0) {
                    myrq_bitmap_white[i]->load(bitmap_path + "ydsp100.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_ydsp100.bmp");
                } else if (myrq[i]->w24 == 2) {
                    myrq_bitmap_white[i]->load(bitmap_path + "dydsp100.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_dydsp100.bmp");
                }
            }
            *myrq_bitmap[i] = myrq_bitmap_white[i]->copy();
            break;
        case 105:
            if (myrq[i]->w12 == 100) {
                if (myrq[i]->w24 == 0) {
                    myrq_bitmap_white[i]->load(bitmap_path + "pdsp100.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_pdsp100.bmp");
                } else if (myrq[i]->w24 == 2) {
                    myrq_bitmap_white[i]->load(bitmap_path + "dpdsp100.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_dpdsp100.bmp");
                }
            }
            *myrq_bitmap[i] = myrq_bitmap_white[i]->copy();
            break;
        case 106:
            if (myrq[i]->w12 == 100) {
                myrq_bitmap_white[i]->load(bitmap_path + "blg.bmp");
                myrq_bitmap_black[i]->load(bitmap_path + "_blg.bmp");
            }
            *myrq_bitmap[i] = myrq_bitmap_white[i]->copy();
            break;
        case 107:
            if (myrq[i]->w12 == 100) {
                if (myrq[i]->w24 == 0) {
                    myrq_bitmap_white[i]->load(bitmap_path + "jqp.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_jqp.bmp");
                }
                if (myrq[i]->w24 == 1) {
                    myrq_bitmap_white[i]->load(bitmap_path + "d_jqp.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_d_jqp.bmp");
                }
            }
            *myrq_bitmap[i] = myrq_bitmap_white[i]->copy();
            break;
        case 108:
#ifdef NOAH_HOST_PORT           /* the parts box makes it with 50: no picture, a crash */
            if (myrq[i]->w12 == 100 || myrq[i]->w12 == 50) {
#else
            if (myrq[i]->w12 == 100) {
#endif
                myrq_bitmap_white[i]->load(bitmap_path + "uxg.bmp");
                myrq_bitmap_black[i]->load(bitmap_path + "_uxg.bmp");
            }
            *myrq_bitmap[i] = myrq_bitmap_white[i]->copy();
            break;
        case 121:
            if (myrq[i]->w24 == 0) {
                myrq_bitmap_white[i]->load(bitmap_path + "zfm_50.bmp");
                myrq_bitmap_black[i]->load(bitmap_path + "_zfm_50.bmp");
            } else if (myrq[i]->w24 == 2) {
                myrq_bitmap_white[i]->load(bitmap_path + "dzfm_50.bmp");
                myrq_bitmap_black[i]->load(bitmap_path + "_dzfm_50.bmp");
            }
            *myrq_bitmap[i] = myrq_bitmap_white[i]->copy();
            break;
        case 201:
            if (myrq[i]->w12 == 100) {
                if (myrq[i]->w24 == 0) {
                    myrq_bitmap_white[i]->load(bitmap_path + "gkp.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_gkp.bmp");
                } else if (myrq[i]->w24 == 2) {
                    myrq_bitmap_white[i]->load(bitmap_path + "dgkp.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_dgkp.bmp");
                }
            } else if (myrq[i]->w12 == 1000) {
                if (myrq[i]->w24 == 0) {
                    myrq_bitmap_white[i]->load(bitmap_path + "gkp_z.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_gkp.bmp");
                } else if (myrq[i]->w24 == 2) {
                    myrq_bitmap_white[i]->load(bitmap_path + "dgkp_z.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_dgkp.bmp");
                }
            }
            *myrq_bitmap[i] = myrq_bitmap_white[i]->copy();
            break;
        case 202:
            if (myrq[i]->w12 == 100) {
                if (myrq[i]->w24 == 0) {
                    myrq_bitmap_white[i]->load(bitmap_path + "xkp.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_xkp.bmp");
                } else if (myrq[i]->w24 == 2) {
                    myrq_bitmap_white[i]->load(bitmap_path + "dxkp.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_dxkp.bmp");
                }
            } else if (myrq[i]->w12 == 1000) {
                if (myrq[i]->w24 == 0) {
                    myrq_bitmap_white[i]->load(bitmap_path + "xkp_z.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_xkp.bmp");
                } else if (myrq[i]->w24 == 2) {
                    myrq_bitmap_white[i]->load(bitmap_path + "dxkp_z.bmp");
                    myrq_bitmap_black[i]->load(bitmap_path + "_dxkp.bmp");
                }
            }
            *myrq_bitmap[i] = myrq_bitmap_white[i]->copy();
            break;
        case 204:
            myrq_bitmap_white[i]->load(bitmap_path + "jtdg_2.bmp");
            myrq_bitmap_black[i]->load(bitmap_path + "_jtdg_2.bmp");
            *myrq_bitmap[i] = myrq_bitmap_white[i]->copy();
            break;
        case 207:
            if (myrq[i]->w12 == 50) {
                myrq_bitmap_white[i]->load(bitmap_path + "ssddg.bmp");
                myrq_bitmap_black[i]->load(bitmap_path + "_ssddg.bmp");
            }
            *myrq_bitmap[i] = myrq_bitmap_white[i]->copy();
            break;
        case 208:
            if (myrq[i]->w12 == 50) {
                myrq_bitmap_white[i]->load(bitmap_path + "jsddg.bmp");
                myrq_bitmap_black[i]->load(bitmap_path + "_jsddg.bmp");
            }
            *myrq_bitmap[i] = myrq_bitmap_white[i]->copy();
            break;
        case 209:
            if (myrq[i]->w12 == 50) {
                if (myrq[i]->w108 == 0) {
                    myrq_bitmap_white[i]->load(bitmap_path + "ld.bmp");
                } else if (myrq[i]->w108 == 1) {
                    myrq_bitmap_white[i]->load(bitmap_path + "ld_lz.bmp");
                }
                myrq_bitmap_black[i]->load(bitmap_path + "_ld.bmp");
            }
            *myrq_bitmap[i] = myrq_bitmap_white[i]->copy();
            break;
        case 210:
            if (myrq[i]->w12 == 50) {
                myrq_bitmap_white[i]->load(bitmap_path + "cjld.bmp");
                myrq_bitmap_black[i]->load(bitmap_path + "_cjld.bmp");
            }
            *myrq_bitmap[i] = myrq_bitmap_white[i]->copy();
            break;
        case 211:
            if (myrq[i]->w12 == 50) {
                myrq_bitmap_white[i]->load(bitmap_path + "fyld.bmp");
                myrq_bitmap_black[i]->load(bitmap_path + "_fyld.bmp");
            }
            *myrq_bitmap[i] = myrq_bitmap_white[i]->copy();
            break;
        case 212:
            if (myrq[i]->w12 == 1000) {
                myrq_bitmap_white[i]->load(bitmap_path + "shuic.bmp");
                myrq_bitmap_black[i]->load(bitmap_path + "_shuic.bmp");
            }
            *myrq_bitmap[i] = myrq_bitmap_white[i]->copy();
            break;
        case 301:
            if (myrq[i]->w12 == 0) {
                myrq_bitmap[i]->load(bitmap_path + "tiejt0.bmp");
                myrq_bitmap_black[i]->load(bitmap_path + "tiej0.bmp");
                myrq_bitmap_white[i]->load(bitmap_path + "tieq0.bmp");
                myrq_bitmap1[i]->load(bitmap_path + "shimm.bmp");
            } else if (myrq[i]->w12 == 1) {
                myrq_bitmap[i]->load(bitmap_path + "tiejt1.bmp");
                m_draw.reloadTieJ1Bitmap(i);
                myrq_bitmap_white[i]->load(bitmap_path + "tieq1.bmp");
                myrq_bitmap1[i]->load(bitmap_path + "shimm1.bmp");
            }
            vlcMakeImageTransparent(*myrq_bitmap[i], Qt::white);
            vlcMakeImageTransparent(*myrq_bitmap_black[i], Qt::white);
            vlcMakeImageTransparent(*myrq_bitmap_white[i], Qt::white);
            vlcMakeImageTransparent(*myrq_bitmap1[i], Qt::white);
            break;
        case 302:
            myrq_bitmap[i]->load(bitmap_path + "jjd.bmp");
            myrq_bitmap_white[i]->load(bitmap_path + "jjd_g.bmp");
            vlcMakeImageTransparent(*myrq_bitmap[i], Qt::white);
            vlcMakeImageTransparent(*myrq_bitmap_white[i], Qt::white);
            break;
        case 303:
            myrq_bitmap[i]->load(bitmap_path + "wendj.bmp");
            vlcMakeImageTransparent(*myrq_bitmap[i], Qt::white);
            break;
        case 316:
            *myrq_bitmap[i] = bitmap_mukuai.copy(0, 0, myrq[i]->w60, myrq[i]->w64);
            break;
        case 311:
            if (myrq[i]->w12 == 1) {
                myrq_bitmap[i]->load(bitmap_path + "bolb.bmp");
            } else if (myrq[i]->w12 == 2) {
                myrq_bitmap[i]->load(bitmap_path + "bolb_x.bmp");
            }
            vlcMakeImageTransparent(*myrq_bitmap[i], Qt::white);
            break;
        case 318:
            myrq_bitmap[i]->load(myrq[i]->s144);
            *myrq_bitmap1[i] = myrq_bitmap[i]->copy();
            *myrq_bitmap[i] = myrq_bitmap[i]->smoothScale(myrq[i]->w60, myrq[i]->w64);
            break;
        }
    }
    for (int i = 0; i < 10; i++) {
        if (fun_graph[i].type == 0)
            break;
        make_fun_graph_bitmap(fun_graph_map[i], i);
    }
}

/* Tilts the selected container, or stands it up again. */
void VLCCanvasView::procQingDao()
{
    if (myrq[adjust_no]->w24 == 0) {
        myrq[adjust_no]->w24 = 2;
        switch (myrq[adjust_no]->w8) {
        case 101:
            myrq_bitmap_white[adjust_no]->load(bitmap_path + "dsg.bmp");
            myrq_bitmap_black[adjust_no]->load(bitmap_path + "_dsg.bmp");
            *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            break;
        case 102:
            if (myrq[adjust_no]->w12 == 100) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "dsb100.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_dsb100.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            }
            if (myrq[adjust_no]->w12 == 200) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "dsb200.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_dsb200.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            }
            if (myrq[adjust_no]->w12 == 500) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "dsb500.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_dsb500.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            }
            break;
        case 103:
            if (myrq[adjust_no]->w12 == 100) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "dzxp100.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_dzxp100.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            }
            if (myrq[adjust_no]->w12 == 250) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "dzxp250.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_dzxp250.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            }
            break;
        case 104:
            myrq_bitmap_white[adjust_no]->load(bitmap_path + "dydsp100.bmp");
            myrq_bitmap_black[adjust_no]->load(bitmap_path + "_dydsp100.bmp");
            *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            break;
        case 105:
            myrq_bitmap_white[adjust_no]->load(bitmap_path + "dpdsp100.bmp");
            myrq_bitmap_black[adjust_no]->load(bitmap_path + "_dpdsp100.bmp");
            *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            break;
        case 106:
            myrq_bitmap_white[adjust_no]->load(bitmap_path + "dblg.bmp");
            myrq_bitmap_black[adjust_no]->load(bitmap_path + "_dblg.bmp");
            *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            break;
        case 121:
            myrq_bitmap_white[adjust_no]->load(bitmap_path + "dzfm_50.bmp");
            myrq_bitmap_black[adjust_no]->load(bitmap_path + "_dzfm_50.bmp");
            *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            break;
        case 201:
            if (myrq[adjust_no]->w12 == 100) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "dgkp.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_dgkp.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            } else if (myrq[adjust_no]->w12 == 1000) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "dgkp_z.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_dgkp.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            }
            break;
        case 202:
            if (myrq[adjust_no]->w12 == 100) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "dxkp.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_dxkp.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            } else if (myrq[adjust_no]->w12 == 1000) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "dxkp_z.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_dxkp.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            }
            break;
        }
    } else if (myrq[adjust_no]->w24 == 2) {
        myrq[adjust_no]->w24 = 0;
        switch (myrq[adjust_no]->w8) {
        case 101:
            if (myrq[adjust_no]->w12 == 0) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "sg0.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_sg0.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            }
            if (myrq[adjust_no]->w12 == 45) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "sg45.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_sg45.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            }
            break;
        case 102:
            if (myrq[adjust_no]->w12 == 100) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "sb100.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_sb100.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            }
            if (myrq[adjust_no]->w12 == 200) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "sb200.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_sb200.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            }
            if (myrq[adjust_no]->w12 == 500) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "sb500.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_sb500.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            }
            break;
        case 103:
            if (myrq[adjust_no]->w12 == 100) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "zxp100.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_zxp100.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            }
            if (myrq[adjust_no]->w12 == 250) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "zxp250.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_zxp250.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            }
            break;
        case 104:
            myrq_bitmap_white[adjust_no]->load(bitmap_path + "ydsp100.bmp");
            myrq_bitmap_black[adjust_no]->load(bitmap_path + "_ydsp100.bmp");
            *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            break;
        case 105:
            myrq_bitmap_white[adjust_no]->load(bitmap_path + "pdsp100.bmp");
            myrq_bitmap_black[adjust_no]->load(bitmap_path + "_pdsp100.bmp");
            *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            break;
        case 106:
            myrq_bitmap_white[adjust_no]->load(bitmap_path + "blg.bmp");
            myrq_bitmap_black[adjust_no]->load(bitmap_path + "_blg.bmp");
            *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            break;
        case 121:
            myrq_bitmap_white[adjust_no]->load(bitmap_path + "zfm_50.bmp");
            myrq_bitmap_black[adjust_no]->load(bitmap_path + "_zfm_50.bmp");
            *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            break;
        case 201:
            if (myrq[adjust_no]->w12 == 100) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "gkp.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_gkp.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            } else if (myrq[adjust_no]->w12 == 1000) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "gkp_z.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_gkp.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            }
            break;
        case 202:
            if (myrq[adjust_no]->w12 == 100) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "xkp.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_xkp.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            } else if (myrq[adjust_no]->w12 == 1000) {
                myrq_bitmap_white[adjust_no]->load(bitmap_path + "xkp_z.bmp");
                myrq_bitmap_black[adjust_no]->load(bitmap_path + "_xkp.bmp");
                *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            }
            break;
        }
    }
    if (doing_key != 1)
        redraw(1);
}

/* Marks tube dg and the tubes behind its end dk (1 or 2) for drawing. Returns the container at
 * the end of the chain, 空 for an open end, 导管封闭 for a closed loop (as find_dg_end). */
QString VLCCanvasView::set_can_draw_dg(int dg, int dk, const QString& name)
{
    QString s = name;
    can_draw_dg[dg] = true;
    mydg[dg]->visited = 1;
    if (dk == 1) {
        if (mydg[dg]->key1 > 100 && mydg[dg]->key1 < 300)
            return mydg[dg]->link1;
        if (mydg[dg]->key1 == 0)
            return tr("\xbf\xd5");
        int no = mydg_name_to_index(s);
        if (mydg[no]->visited == 1)
            return tr("\xb5\xbc\xb9\xdc\xb7\xe2\xb1\xd5");
        if (mydg[dg]->key1 == 1001)
            s = set_can_draw_dg(no, 2, mydg[no]->link2);
        if (mydg[dg]->key1 == 1002)
            s = set_can_draw_dg(no, 1, mydg[no]->link1);
    }
    if (dk == 2) {
        if (mydg[dg]->key2 > 100 && mydg[dg]->key2 < 300)
            return s;
        if (mydg[dg]->key2 == 0)
            return tr("\xbf\xd5");
        int no = mydg_name_to_index(s);
        if (mydg[no]->visited == 1)
            return tr("\xb5\xbc\xb9\xdc\xb7\xe2\xb1\xd5");
        if (mydg[dg]->key2 == 1001)
            s = set_can_draw_dg(no, 2, mydg[no]->link2);
        if (mydg[dg]->key2 == 1002)
            s = set_can_draw_dg(no, 1, mydg[no]->link1);
    }
    return s;
}

/* Draws the back picture: everything but the selected object and what moves with it, which are
 * left marked for redraw(1). */
void VLCCanvasView::drawRestingObjects()
{
    int i, j;
    for (i = 0; i < myrq_count; i++)
        can_draw_rq[i] = false;
    if (adjust_key == 301) {
        for (i = 0; i < myrq_count; i++)
            if (myrq[i]->s128 == myrq[adjust_no]->name)
                can_draw_rq[i] = true;
    } else if (adjust_key == 316) {
        for (i = 0; i < myrq_count; i++) {
            if (myrq[i]->s128 == myrq[adjust_no]->name) {
                if (myrq[i]->w8 == 301) {
                    for (j = 0; j < myrq_count; j++)
                        if (myrq[j]->s128 == myrq[i]->name)
                            can_draw_rq[j] = true;
                }
                can_draw_rq[i] = true;
            }
        }
    } else if (adjust_key > 100 && adjust_key < 300) {
        for (i = 0; i < myrq_count; i++) {
            if (i == adjust_no)
                can_draw_rq[i] = true;
            else
                can_draw_rq[i] = false;
        }
    }
    for (i = 0; i < myrq_count; i++) {
        if (myrq[i]->w8 > 100 && myrq[i]->w8 < 300 && can_draw_rq[i]) {
            for (j = 0; j < myrq_count; j++) {
                if (i != j && !can_draw_rq[j]) {
                    if (myrq[j]->w8 > 100 && myrq[j]->w8 < 300 && myrq[j]->s128 == myrq[i]->name)
                        can_draw_rq[j] = true;
                }
            }
        }
    }
    for (i = 0; i < mydg_count; i++)
        can_draw_dg[i] = false;
    if (adjust_key == 1001)
        can_draw_dg[adjust_no] = true;
    for (i = 0; i < myrq_count; i++) {
        if (can_draw_rq[i]) {
            for (j = 0; j < mydg_count; j++)
                if (mydg[j]->link1 == myrq[i]->name || mydg[j]->link2 == myrq[i]->name)
                    can_draw_dg[j] = true;
        }
    }
    for (i = 0; i < mydg_count; i++)
        mydg[i]->visited = 0;
    for (i = 0; i < mydg_count; i++) {
        if (can_draw_dg[i]) {
            set_can_draw_dg(i, 1, mydg[i]->link1);
            set_can_draw_dg(i, 2, mydg[i]->link2);
        }
    }
    switch (adjust_key) {
    case 301:
    case 302:
    case 303:
    case 311:
    case 316:
    case 318:
        can_draw_rq[adjust_no] = true;
        break;
    }
    can_draw_rq_key = true;
    can_draw_dg_key = true;
    can_draw_fun_graph_key = true;
    can_draw_zhu_shi_s_key = true;
    can_draw_mybutton_key = true;
    redraw(0);
    can_draw_rq_key = false;
    can_draw_dg_key = false;
    can_draw_fun_graph_key = false;
    can_draw_zhu_shi_s_key = false;
    can_draw_mybutton_key = false;
}

void VLCCanvasView::redrawAll()
{
    drawRestingObjects();
    redraw(1);
}

/* One step of the running experiment. */
void VLCCanvasView::procTiming()
{
    if (doing_key != 1 || mouse_down_key != 0)
        return;
    int t = clock();
#ifdef NOAH_HOST_PORT           /* no jump after a sleep */
    step_t = QMIN((unsigned)t - (unsigned)now_t, 1000000u) / 1000000.0;
#else
    step_t = (t - now_t) / 1000000.0;
#endif
    now_t = t;
    TTT += step_t;
    m_draw.set_jiujd();
    rongqi_wendu();
    QingDao::deal();
    for (int i = 0; i < myrq_count; i++) {
        if (myrq[i]->w24 == 0) {
            VLCYpManager::procAutoFcs(i);
            run(i);
        }
    }
    jisuan_zhiliang_tiji_in_myrq();
    send_by_rq();
    set_dg_before_send();
    send_by_big_dg();
    jisuan_zhiliang_tiji_in_myrq();
    read_bl();
    if (!execScript(0))
        return;
    write_bl_back();
    if (form4_show_key == 1 && m_caseAttr != 0)
        m_caseAttr->showRqYpLiang();
    read_bl();
    run_fun_graph();
    redrawAll();
}

void VLCCanvasView::prepar()
{
    jisuan_zhiliang_tiji_in_myrq();
    read_bl();
    prepar_fun_graph();
    make_cong_shu();
    make_dg_cong_shu();
    redrawAll();
}

void VLCCanvasView::procTianJiaYp()
{
    vlcAddLeechdom dlg(true, parentWidget(), "");
    dlg.exec();
    myrq[adjust_no]->w18012 = 1;
    prepar();
}

/* The properties dialog of the selected object. A running experiment goes on behind it. */
void VLCCanvasView::procObjectAttribute()
{
    qDebug("[%s:%d]%s", "vlccanvasview.cpp", 2079, "procObjectAttribute");
    if (doing_key == 1) {
        pause();
        QTimer::singleShot(50, this, SLOT(keepOn()));
    }
    if (adjust_key > 100 && adjust_key < 300) {
        m_caseAttr = new vlcCaseAttr(this, "");
        int count = myrq[adjust_no]->zhu_shi.lines.count();
        m_caseAttr->exec();
        if (count == 0) {
            myrq[adjust_no]->zhu_shi.x = -myrq_bitmap[adjust_no]->width() / 2;
            myrq[adjust_no]->zhu_shi.y = myrq_bitmap[adjust_no]->height() / 2 + 2;
        }
        if (doing_key == 0)
            m_modified = 1;
        myrq[adjust_no]->w18012 = 1;
        prepar();
        if (m_caseAttr) {
            delete m_caseAttr;
            m_caseAttr = 0;
        }
    } else if (adjust_key == 1000) {
        vlcNoteEdit dlg(parentWidget(), "");
        if (dlg.exec() == 1) {
            if (doing_key == 0)
                m_modified = 1;
            redrawAll();
        }
    } else if (adjust_key == 2000) {
        vlcButtonSet dlg(parentWidget(), 0);
        if (dlg.exec() == 1) {
            if (doing_key == 0)
                m_modified = 1;
            redraw(1);
        }
    } else if (adjust_key == 3000) {
        VLCCurveSetup dlg(parentWidget());
        if (dlg.exec() == 1) {
            if (doing_key == 0)
                m_modified = 1;
            make_fun_graph_bitmap(fun_graph_map[0], 0);
            redraw(1);
        }
    }
}

void VLCCanvasView::setBackgroundColor(const QColor& c)
{
    groundcolor = c.rgb() & 0xffffff;
    m_modified = 1;
    redrawAll();
}

/* A press on the canvas: selects what is there, and starts the long-press timer. */
void VLCCanvasView::toAdjustObject()
{
    if (creat_key != 0)
        return;
    int key = adjust_key;
    int no = adjust_no;
    if (key == 0)
        key = -1;
    if (findObject(mouse_X, mouse_Y)) {
        qDebug("adjust_key:%d, adjust_no:%d, adjust_in:%d", adjust_key, adjust_no, adjust_in);
        if (adjust_key != -1 && adjust_in == 0) {
            m_pressX = mouse_X;
            m_pressY = mouse_Y;
            m_pressTimer->start(300, true);
        }
    }
    if (key != adjust_key || no != adjust_no || findControlButton(mouse_X, mouse_Y)) {
        drawRestingObjects();
        redraw(1);
    }
    {
        QImage img;
        img = m_screen;
        m_original = img;
    }
    if (g_pMainWindow)
        g_pMainWindow->setUIClickEnable();
}

void VLCCanvasView::createButton()
{
    int x = mouse_X;
    int y = mouse_Y;
    int i;
    for (i = 0; i < 100; i++)
        if (mybutton[i].type == 0)
            break;
    if (i == 100) {
        NK2MessageBox::warning(this, QString(""), tr("\xc4\xfa\xd2\xd1\xbe\xad\xca\xb9\xd3\xc3\xcd\xea\xc1\xcb""100\xb8\xf6\xb0\xb4\xc5\xa5\xb6\xd4\xcf\xf3\xa1\xa3"), QString::null, QString::null, QString::null, 0, -1);
        return;
    }
    mybutton[i].type = 0;
    mybutton[i].text = tr("\xb0\xb4\xc5\xa5");
    mybutton[i].x = x;
    mybutton[i].y = y;
    adjust_key = 2000;
    adjust_no = i;
    vlcButtonSet dlg(parentWidget(), 0);
    if (!dlg.exec())
        adjust_key = 0;
    creat_key = 0;
}

/* There can be one curve window. */
void VLCCanvasView::createQuXian()
{
    int x = mouse_X;
    int y = mouse_Y;
    int i;
    for (i = 0; i < 10; i++)
        if (fun_graph[i].type == 0)
            break;
    if (i >= 1) {
        NK2MessageBox::warning(this, QString(""), tr("\xc4\xfa\xd2\xd1\xb4\xb4\xbd\xa8\xc1\xcb\xc7\xfa\xcf\xdf\xb6\xd4\xcf\xf3"), QString::null, QString::null, QString::null, 0, -1);
        creat_key = 0;
        return;
    }
    fun_graph[i].type = 1;
    fun_graph[i].x = x;
    fun_graph[i].y = y;
    fun_graph[i].origin_x = 20;
    fun_graph[i].origin_y = 20;
    adjust_key = creat_key;
    adjust_no = i;
    make_fun_graph_bitmap(fun_graph_map[i], i);
    creat_key = 0;
}

void VLCCanvasView::createZhuShi()
{
    int x = mouse_X;
    int y = mouse_Y;
    int i;
    for (i = 0; i < 100; i++)
        if (zhu_shi_s[i].flag == 0)
            break;
    if (i == 100) {
        NK2MessageBox::warning(this, QString(""), tr("\xc4\xfa\xd2\xd1\xbe\xad\xca\xb9\xd3\xc3\xcd\xea\xc1\xcb""100\xb8\xf6\xd7\xa2\xca\xcd\xa1\xa3"), QString::null, QString::null, QString::null, 0, -1);
        return;
    }
    zhu_shi_s[i].flag = 0;
    zhu_shi_s[i].lines.clear();
    zhu_shi_s[i].x = x;
    zhu_shi_s[i].y = y;
    adjust_key = 1000;
    adjust_no = i;
    vlcNoteEdit dlg(parentWidget(), "");
    if (!dlg.exec())
        adjust_key = 0;
    creat_key = 0;
}

/* Deletes the selected object, after a question. */
void VLCCanvasView::deleteObject()
{
    int i;
    qDebug("[%s:%d]%s", "vlccanvasview.cpp", 2151, "deleteObject");
    if (adjust_key <= 0)
        return;
    if (!NK2MessageBox::query(QString(""), tr(s_strDelete.latin1()), tr("\xca\xc7"), tr("\xb7\xf1"), this, 0))
        return;
    if (adjust_key > 100 && adjust_key < 400) {
        for (i = 0; i < myrq[adjust_no]->yp_count; i++) {
            if (myrq[adjust_no]->s3456[i] != "")
                myallbl.deletebl(myallbl.nametoindex(myrq[adjust_no]->s3456[i]));
            if (myrq[adjust_no]->s3856[i] != "")
                myallbl.deletebl(myallbl.nametoindex(myrq[adjust_no]->s3856[i]));
        }
        if (myrq[adjust_no]->w8 > 100 && myrq[adjust_no]->w8 < 200) {
            if (myrq_buble[adjust_no]) {
                delete myrq_buble[adjust_no];
                myrq_buble[adjust_no] = 0;
            }
            if (myrq_deposit[adjust_no]) {
                delete myrq_deposit[adjust_no];
                myrq_deposit[adjust_no] = 0;
            }
        }
        if (myrq[adjust_no]) {
            delete myrq[adjust_no];
            myrq[adjust_no] = 0;
        }
        for (i = adjust_no; i < myrq_count - 1; i++) {
            myrq[i] = myrq[i + 1];
            myrq_buble[i] = myrq_buble[i + 1];
            myrq_deposit[i] = myrq_deposit[i + 1];
            *myrq_bitmap_white[i] = myrq_bitmap_white[i + 1]->copy();
            *myrq_bitmap_black[i] = myrq_bitmap_black[i + 1]->copy();
            *myrq_bitmap[i] = myrq_bitmap[i + 1]->copy();
            *myrq_bitmap1[i] = myrq_bitmap1[i + 1]->copy();
        }
        myrq_count--;
    }
    if (adjust_key == 1001) {
        if (mydg[adjust_no]) {
            delete mydg[adjust_no];
            mydg[adjust_no] = 0;
        }
        for (i = adjust_no; i < mydg_count - 1; i++)
            mydg[i] = mydg[i + 1];
        mydg_count--;
    }
    if (adjust_key == 1000) {
        zhu_shi_s[adjust_no].flag = 0;
        deal_zhu_shi_s_data();
    }
    if (adjust_key == 2000) {
        mybutton[adjust_no].type = 0;
        myallcx.deletecx(adjust_no + 1);
        deal_mybutton_data();
    }
    if (adjust_key == 3000) {
        fun_graph[adjust_no].type = 0;
        deal_fun_graph_data();
    }
    make_cong_shu();
    make_dg_cong_shu();
    adjust_key = 0;
    adjust_no = 0;
    adjust_in = 0;
    if (doing_key == 0)
        m_modified = 1;
    redrawAll();
    if (g_pMainWindow)
        g_pMainWindow->setUIClickEnable();
}

VLCCanvasView::~VLCCanvasView()
{
    if (m_pressTimer) {
        delete m_pressTimer;
        m_pressTimer = 0;
    }
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
    if (m_popMenu) {
        delete m_popMenu;
        m_popMenu = 0;
    }
    free_all_data();
}

/* The first click of a new tube sets both ends, the second one end 2. */
void VLCCanvasView::createDaoGuan()
{
    int x = mouse_X;
    int y = mouse_Y;
    if (m_daoGuanDoing == 0) {
        mydg[mydg_count] = new DAOGUAN;
        mydg[mydg_count]->type = 1;
        mydg[mydg_count]->name = tr("\xb5\xbc\xb9\xdc") + QString::number(mydg_add_no);
        mydg[mydg_count]->shape = creat_model;
        mydg[mydg_count]->x1 = x;
        mydg[mydg_count]->y1 = y;
        mydg[mydg_count]->x2 = x;
        mydg[mydg_count]->y2 = y;
        mydg[mydg_count]->w68 = 1;
        mydg[mydg_count]->link1 = "";
        mydg[mydg_count]->key1 = 0;
        mydg[mydg_count]->link2 = "";
        mydg[mydg_count]->key2 = 0;
        mydg[mydg_count]->w72 = 0;
        mydg[mydg_count]->visited = 0;
        mydg[mydg_count]->w80 = 0;
        mydg[mydg_count]->w84 = 0;
        mydg[mydg_count]->d88 = 0;
        mydg[mydg_count]->d96 = 0;
        mydg[mydg_count]->d104 = 0;
        m_daoGuanDoing = 1;
        mydg_count++;
        mydg_add_no++;
    } else if (m_daoGuanDoing == 1) {
        mydg[mydg_count - 1]->x2 = x;
        mydg[mydg_count - 1]->y2 = y;
        m_daoGuanDoing = 0;
        adjust_key = 0;
        adjust_no = 0;
        creat_key = 0;
        if (mydg[mydg_count - 1]->shape == 3)
            mydg[mydg_count - 1]->y2 = mydg[mydg_count - 1]->y1;
        if (mydg[mydg_count - 1]->shape == 4)
            mydg[mydg_count - 1]->x2 = mydg[mydg_count - 1]->x1;
    }
}

/* Writes the experiment into m_dataList, in the order of readDataList. */
void VLCCanvasView::saveDataList()
{
    m_dataList.clear();
    QString ver = tr("NOAH VLC V%1").arg(2.0);
    m_dataList.append(ver);
    m_dataList.append(QString::number(myrq_count));
    m_dataList.append(QString::number(myrq_add_no));
    m_dataList.append(QString::number(mydg_count));
    m_dataList.append(QString::number(mydg_add_no));
    for (int i = 0; i < myrq_count; i++) {
        m_dataList.append(QString::number(myrq[i]->type));
        m_dataList.append(myrq[i]->name);
        m_dataList.append(QString::number(myrq[i]->w8));
        m_dataList.append(QString::number(myrq[i]->w12));
        m_dataList.append(QString::number(myrq[i]->x));
        m_dataList.append(QString::number(myrq[i]->y));
        m_dataList.append(QString::number(myrq[i]->w24));
        m_dataList.append(QString::number(myrq[i]->d32));
        m_dataList.append(QString::number(myrq[i]->d40));
        m_dataList.append(QString::number(myrq[i]->d48));
        m_dataList.append(QString::number(myrq[i]->w56));
        m_dataList.append(QString::number(myrq[i]->w60));
        m_dataList.append(QString::number(myrq[i]->w64));
        m_dataList.append(QString::number(myrq[i]->w68));
        m_dataList.append(QString::number(myrq[i]->w72));
        m_dataList.append(QString::number(myrq[i]->w76));
        m_dataList.append(QString::number(myrq[i]->w80));
        m_dataList.append(QString::number(myrq[i]->w84));
        m_dataList.append(QString::number(myrq[i]->w88));
        m_dataList.append(QString::number(myrq[i]->w92));
        m_dataList.append(QString::number(myrq[i]->w96));
        m_dataList.append(QString::number(myrq[i]->w100));
        m_dataList.append(QString::number(myrq[i]->w104));
        m_dataList.append(QString::number(myrq[i]->w108));
        m_dataList.append(QString::number(myrq[i]->w112));
        m_dataList.append(QString::number(myrq[i]->w116));
        m_dataList.append(QString::number(myrq[i]->w120));
        m_dataList.append(QString::number(myrq[i]->w124));
        m_dataList.append(myrq[i]->s128);
        m_dataList.append(QString::number(myrq[i]->w132));
        m_dataList.append(QString::number(myrq[i]->d136));
        m_dataList.append(myrq[i]->s144);
        m_dataList.append(myrq[i]->s148);
        m_dataList.append(myrq[i]->s152);
        m_dataList.append(QString::number(myrq[i]->w156[0]));
        m_dataList.append(QString::number(myrq[i]->w156[1]));
        m_dataList.append(QString::number(myrq[i]->w156[2]));
        m_dataList.append(QString::number(myrq[i]->d168));
        m_dataList.append(QString::number(myrq[i]->d176));
        m_dataList.append(QString::number(myrq[i]->d184));
        m_dataList.append(QString::number(myrq[i]->yp_count));
        for (int j = 0; j < myrq[i]->yp_count; j++) {
            m_dataList.append(myrq[i]->yp_name[j]);
            m_dataList.append(QString::number(myrq[i]->d656[j]));
            m_dataList.append(QString::number(myrq[i]->d2256[j]));
        }
        m_dataList.append(QString::number(myrq[i]->fcs_count));
        for (int j = 0; j < myrq[i]->fcs_count; j++) {
            m_dataList.append(QString::number(myrq[i]->fcs[j].index));
            m_dataList.append(myrq[i]->fcs[j].name);
            m_dataList.append(QString::number(myrq[i]->fcs[j].source_count));
            m_dataList.append(QString::number(myrq[i]->fcs[j].target_count));
            for (int k = 0; k < myrq[i]->fcs[j].source_count; k++) {
                m_dataList.append(myrq[i]->fcs[j].a_source[k]);
                m_dataList.append(QString::number(myrq[i]->fcs[j].i_source[k]));
            }
            for (int k = 0; k < myrq[i]->fcs[j].target_count; k++) {
                m_dataList.append(myrq[i]->fcs[j].a_target[k]);
                m_dataList.append(QString::number(myrq[i]->fcs[j].i_target[k]));
            }
            m_dataList.append(QString::number(myrq[i]->fcs[j].fanyingre));
            m_dataList.append(myrq[i]->fcs[j].tiaojian);
            m_dataList.append(QString::number(myrq[i]->fcs[j].d_mol));
            m_dataList.append(QString::number(myrq[i]->fcs[j].balance));
            m_dataList.append(myrq[i]->fcs[j].balance_type);
        }
        for (int j = 0; j < 20; j++)
            m_dataList.append(QString::number(myrq[i]->w16264[j]));
    }
    for (int i = 0; i < mydg_count; i++) {
        m_dataList.append(QString::number(mydg[i]->type));
        m_dataList.append(mydg[i]->name);
        m_dataList.append(QString::number(mydg[i]->x1));
        m_dataList.append(QString::number(mydg[i]->y1));
        m_dataList.append(QString::number(mydg[i]->x2));
        m_dataList.append(QString::number(mydg[i]->y2));
        m_dataList.append(QString::number(mydg[i]->w24));
        m_dataList.append(QString::number(mydg[i]->w28));
        m_dataList.append(QString::number(mydg[i]->w32));
        m_dataList.append(QString::number(mydg[i]->w36));
        m_dataList.append(QString::number(mydg[i]->shape));
        m_dataList.append(mydg[i]->link1);
        m_dataList.append(QString::number(mydg[i]->key1));
        m_dataList.append(QString::number(mydg[i]->done1));
        m_dataList.append(mydg[i]->link2);
        m_dataList.append(QString::number(mydg[i]->key2));
        m_dataList.append(QString::number(mydg[i]->done2));
        m_dataList.append(QString::number(mydg[i]->w68));
        m_dataList.append(QString::number(mydg[i]->w72));
        m_dataList.append(QString::number(mydg[i]->visited));
        m_dataList.append(QString::number(mydg[i]->w80));
        m_dataList.append(QString::number(mydg[i]->w84));
        m_dataList.append(QString::number(mydg[i]->d88));
        m_dataList.append(QString::number(mydg[i]->d96));
        m_dataList.append(QString::number(mydg[i]->d104));
    }
    for (int i = 0; i < myrq_count; i++) {
        for (int j = 0; j < myrq[i]->yp_count; j++) {
            m_dataList.append(myrq[i]->s3856[j]);
            m_dataList.append(myrq[i]->s3456[j]);
        }
    }
    m_dataList.append(QString::number(myallbl.num));
    for (int i = 0; i < myallbl.num; i++) {
        m_dataList.append(QString::number(myallbl.b[i].i0));
        m_dataList.append(QString::number(myallbl.b[i].i4));
        m_dataList.append(QString::number(myallbl.b[i].i8));
        m_dataList.append(myallbl.b[i].name);
        m_dataList.append(myallbl.b[i].text);
        m_dataList.append(myallbl.b[i].value);
        m_dataList.append(myallbl.b[i].s64);
    }
    for (int i = 0; i < 10; i++) {
        if (fun_graph[i].type == 0) {
            m_dataList.append(QString::number(i));
            break;
        }
    }
    for (int i = 0; i < 10; i++) {
        if (fun_graph[i].type == 0)
            break;
        m_dataList.append(QString::number(fun_graph[i].type));
        m_dataList.append(QString::number(fun_graph[i].x));
        m_dataList.append(QString::number(fun_graph[i].y));
        m_dataList.append(QString::number(fun_graph[i].d16));
        m_dataList.append(QString::number(fun_graph[i].d24));
        m_dataList.append(QString::number(fun_graph[i].origin_x));
        m_dataList.append(QString::number(fun_graph[i].origin_y));
        m_dataList.append(QString::number(fun_graph[i].bk_color));
        m_dataList.append(QString::number(fun_graph[i].w52));
        m_dataList.append(QString::number(fun_graph[i].w56));
        for (int j = 0; j < 5; j++) {
            m_dataList.append(QString::number(fun_graph[i].color[j]));
            m_dataList.append(QString::number(fun_graph[i].w80[j]));
            m_dataList.append(QString::number(fun_graph[i].prev_x[j]));
            m_dataList.append(QString::number(fun_graph[i].cur_x[j]));
            m_dataList.append(QString::number(fun_graph[i].w184[j]));
            m_dataList.append(QString::number(fun_graph[i].prev_y[j]));
            m_dataList.append(QString::number(fun_graph[i].cur_y[j]));
            m_dataList.append(fun_graph[i].x_name[j]);
            m_dataList.append(fun_graph[i].y_name[j]);
        }
    }
    for (int i = 0; i < 102; i++) {
        if (zhu_shi_s[i].flag == 0) {
            m_dataList.append(QString::number(i));
            break;
        }
    }
    for (int i = 0; i < 102; i++) {
        if (zhu_shi_s[i].flag == 0)
            break;
        m_dataList.append(QString::number(zhu_shi_s[i].flag));
        m_dataList.append(QString::number(zhu_shi_s[i].x));
        m_dataList.append(QString::number(zhu_shi_s[i].y));
        m_dataList.append(QString::number(zhu_shi_s[i].w12));
        m_dataList.append(QString::number(zhu_shi_s[i].w16));
        m_dataList.append(zhu_shi_s[i].s20);
        m_dataList.append(QString::number(zhu_shi_s[i].color));
        m_dataList.append(QString::number(zhu_shi_s[i].w28));
        m_dataList.append(zhu_shi_s[i].s32);
        m_dataList.append(QString::number(zhu_shi_s[i].w36));
        m_dataList.append(QString::number(0));
        m_dataList.append(QString::number(0));
        m_dataList.append(QString::number(0));
        m_dataList.append(QString::number(0));
        m_dataList.append(zhu_shi_s[i].font);
        m_dataList.append(QString::number(zhu_shi_s[i].lines.count()));
        for (uint u = 0; u < zhu_shi_s[i].lines.count(); u++)
            m_dataList.append(zhu_shi_s[i].lines[u]);
    }
    m_dataList.append(QString::number(myallcx.num));
    for (int i = 0; i < myallcx.num; i++) {
        m_dataList.append(QString::number(myallcx.c[i].n));
        m_dataList.append(QString::number(myallcx.c[i].i4));
        m_dataList.append(QString::number(myallcx.c[i].i8));
        m_dataList.append(QString::number(myallcx.c[i].i12));
        for (int j = 0; j < myallcx.c[i].n; j++)
            m_dataList.append(myallcx.c[i].line[j]);
    }
    m_dataList.append(QString::number(show_enlarge));
    for (int i = 0; i < 102; i++) {
        if (mybutton[i].type == 0) {
            m_dataList.append(QString::number(i));
            break;
        }
    }
    for (int i = 0; i < 102; i++) {
        if (mybutton[i].type == 0)
            break;
        m_dataList.append(QString::number(mybutton[i].type));
        m_dataList.append(QString::number(mybutton[i].x));
        m_dataList.append(QString::number(mybutton[i].y));
        m_dataList.append(QString::number(mybutton[i].w12));
        m_dataList.append(QString::number(mybutton[i].w16));
        m_dataList.append(mybutton[i].s20);
        m_dataList.append(QString::number(mybutton[i].color));
        m_dataList.append(QString::number(mybutton[i].w28));
        m_dataList.append(mybutton[i].s32);
        m_dataList.append(QString::number(mybutton[i].w36));
        m_dataList.append(QString::number(0));
        m_dataList.append(QString::number(0));
        m_dataList.append(QString::number(0));
        m_dataList.append(QString::number(0));
        m_dataList.append(mybutton[i].font);
        m_dataList.append(mybutton[i].text);
        m_dataList.append(QString::number(mybutton[i].w));
        m_dataList.append(QString::number(mybutton[i].h));
        m_dataList.append(QString::number(mybutton[i].w60));
        m_dataList.append(QString::number(mybutton[i].w64));
        m_dataList.append(QString::number(mybutton[i].w68));
        m_dataList.append(QString::number(mybutton[i].w72));
        m_dataList.append(QString::number(mybutton[i].w76));
        m_dataList.append(QString::number(mybutton[i].w80));
        m_dataList.append(QString::number(mybutton[i].w84));
        m_dataList.append(QString::number(mybutton[i].w88));
    }
    for (int i = 0; i < myrq_count; i++) {
        m_dataList.append(QString::number(myrq[i]->zhu_shi.flag));
        m_dataList.append(QString::number(myrq[i]->zhu_shi.x));
        m_dataList.append(QString::number(myrq[i]->zhu_shi.y));
        m_dataList.append(QString::number(myrq[i]->zhu_shi.w12));
        m_dataList.append(QString::number(myrq[i]->zhu_shi.w16));
        m_dataList.append(myrq[i]->zhu_shi.s20);
        m_dataList.append(QString::number(myrq[i]->zhu_shi.color));
        m_dataList.append(QString::number(myrq[i]->zhu_shi.w28));
        m_dataList.append(myrq[i]->zhu_shi.s32);
        m_dataList.append(QString::number(myrq[i]->zhu_shi.w36));
        m_dataList.append(QString::number(0));
        m_dataList.append(QString::number(0));
        m_dataList.append(QString::number(0));
        m_dataList.append(QString::number(0));
        m_dataList.append(myrq[i]->zhu_shi.font);
        m_dataList.append(QString::number(myrq[i]->zhu_shi.lines.count()));
        for (uint u = 0; u < myrq[i]->zhu_shi.lines.count(); u++)
            m_dataList.append(myrq[i]->zhu_shi.lines[u]);
    }
    m_dataList.append(tr("%1").arg(groundcolor));
}

/* The experiment goes to listFile, the pictures (as PNG with a size before each) to picFile. */
void VLCCanvasView::saveToFile(const QString& listFile, const char* picFile)
{
    if (picFile) {
        FILE* f = fopen(NOAH_PATH_C( picFile ), "wb");
        long size = 0;
        char tmp[16] = "/tmp/tmpimg.png";
        if (f) {
            for (int i = 0; i < myrq_count; i++) {
                if (myrq[i]->w8 == 318) {
                    myrq_bitmap1[i]->save(QString(tmp), "PNG");
                    FILE* f1 = fopen(NOAH_PATH_C( tmp ), "rb");
                    if (!f1)
                        break;
                    fseek(f1, 0, SEEK_END);
                    size = ftell(f1);
                    fseek(f1, 0, SEEK_SET);
                    char* buf = (char*)malloc(size);
                    if (!buf)
                        break;
                    fread(buf, size, 1, f1);
                    fclose(f1);
                    fwrite(&size, 4, 1, f);
                    fwrite(buf, size, 1, f);
                    free(buf);
                }
            }
            fclose(f);
            remove(NOAH_PATH_C( tmp ));
        }
    }
    saveDataList();
    saveDataToFile(listFile, m_dataList);
    m_modified = 0;
}

/* Puts a picture from the user disk on the canvas, at most 320x240. */
void VLCCanvasView::createTuPian()
{
    int x = mouse_X;
    int y = mouse_Y;
    NMFileBrowser* fb = new NMFileBrowser(this, 0, true);
    fb->setMultiSelection(false);
    fb->changeCaption(tr("\xd1\xa1\xd4\xf1\xcd\xbc\xc6\xac"));
    fb->setDir(QString("/mnt/UsrDisk"));
    fb->setNameFilter(QString("*.bmp;*.png;*.gif"));
    if (fb->exec(0) == 1) {
        myrq[myrq_count] = new RONGQI;
        new_myrq_i_data(myrq_count);
        myrq[myrq_count]->zhu_shi.lines.clear();
        myrq[myrq_count]->type = 1;
        myrq[myrq_count]->name = tr("\xcd\xbc\xc6\xac") + QString::number(myrq_add_no);
        myrq[myrq_count]->w8 = 318;
        myrq[myrq_count]->w12 = creat_model;
        myrq[myrq_count]->w80 = 0;
        myrq[myrq_count]->x = x;
        myrq[myrq_count]->y = y;
        myrq[myrq_count]->w56 = 0;
        myrq[myrq_count]->d40 = 0;
        QString file = ((NMFileItem*)fb->selectedItem())->getFilePath();
        myrq_bitmap[myrq_count]->load(file);
        *myrq_bitmap1[myrq_count] = myrq_bitmap[myrq_count]->copy();
        uint w = myrq_bitmap[myrq_count]->width();
        uint h = myrq_bitmap[myrq_count]->height();
        bool big = false;
        if (w > 320) {
            w = 320;
            big = true;
        }
        if (h > 240) {
            h = 240;
            big = true;
        }
        if (big)
            *myrq_bitmap[myrq_count] = myrq_bitmap[myrq_count]->smoothScale(w, h);
        myrq[myrq_count]->s144 = file;
        setRqGaiZi(myrq_count, 1.0, 1.0, 1.0, 1.0, 1);
        m_offsetX = x - myrq[myrq_count]->x;
        m_offsetY = y - myrq[myrq_count]->y;
        adjust_key = creat_key;
        adjust_no = myrq_count;
        myrq_count++;
        myrq_add_no++;
        creat_key = 0;
    } else
        creat_key = 0;
    if (fb)
        delete fb;
}

/* 木块: its picture is cut out of the wood grain. */
void VLCCanvasView::createMuKuai()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);
    myrq[myrq_count]->w8 = 316;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->w80 = 0;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    myrq[myrq_count]->w56 = 0;
    myrq[myrq_count]->d40 = 0;
    *myrq_bitmap[myrq_count] = bitmap_mukuai.copy(0, 0, 35, 30);
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* Rebuilds the experiment from m_dataList: containers, tubes, the variables tied to reagents, the
 * variables, the curves, the notes, the programs, the buttons, the labels, the background. */
void VLCCanvasView::readDataList()
{
    int k, m, n;
    qDebug(".........data count: %d", m_dataList.count());
    QString ver = m_dataList[0];
    float version = ver.right(ver.length() - ver.findRev('V') - 1).toFloat();
    if (version > 2.0f) {
        NK2MessageBox::warning(this, QString(""), tr("\xce\xc4\xbc\xfe\xb0\xe6\xb1\xbe\xb9\xfd\xb8\xdf\xa3\xac\xc7\xeb\xc9\xfd\xbc\xb6\xb3\xcc\xd0\xf2"), QString::null, QString::null, QString::null, 0, -1);
        return;
    }
    myrq_count = m_dataList[1].toInt();
    myrq_add_no = m_dataList[2].toInt();
    mydg_count = m_dataList[3].toInt();
    mydg_add_no = m_dataList[4].toInt();
    n = 5;
    for (int i = 0; i < myrq_count; i++) {
        myrq[i] = new RONGQI;
        new_myrq_i_data(i);
        myrq[i]->zhu_shi.lines.clear();
        myrq[i]->type = m_dataList[n].toInt();
        n++;
        myrq[i]->name = m_dataList[n];
        n++;
        myrq[i]->w8 = m_dataList[n].toInt();
        n++;
        myrq[i]->w12 = m_dataList[n].toInt();
        n++;
        myrq[i]->x = m_dataList[n].toInt();
        n++;
        myrq[i]->y = m_dataList[n].toInt();
        n++;
        myrq[i]->w24 = m_dataList[n].toInt();
        n++;
        myrq[i]->d32 = m_dataList[n].toDouble();
        n++;
        myrq[i]->d40 = m_dataList[n].toDouble();
        n++;
        myrq[i]->d48 = m_dataList[n].toDouble();
        n++;
        myrq[i]->w56 = m_dataList[n].toInt();
        n++;
        myrq[i]->w60 = m_dataList[n].toInt();
        n++;
        myrq[i]->w64 = m_dataList[n].toInt();
        n++;
        myrq[i]->w68 = m_dataList[n].toInt();
        n++;
        myrq[i]->w72 = m_dataList[n].toInt();
        n++;
        myrq[i]->w76 = m_dataList[n].toInt();
        n++;
        myrq[i]->w80 = m_dataList[n].toInt();
        n++;
        myrq[i]->w84 = m_dataList[n].toInt();
        n++;
        myrq[i]->w88 = m_dataList[n].toInt();
        n++;
        myrq[i]->w92 = m_dataList[n].toInt();
        n++;
        myrq[i]->w96 = m_dataList[n].toInt();
        n++;
        myrq[i]->w100 = m_dataList[n].toInt();
        n++;
        myrq[i]->w104 = m_dataList[n].toInt();
        n++;
        myrq[i]->w108 = m_dataList[n].toInt();
        n++;
        myrq[i]->w112 = m_dataList[n].toInt();
        n++;
        myrq[i]->w116 = m_dataList[n].toInt();
        n++;
        myrq[i]->w120 = m_dataList[n].toInt();
        n++;
        myrq[i]->w124 = m_dataList[n].toInt();
        n++;
        myrq[i]->s128 = m_dataList[n];
        n++;
        myrq[i]->w132 = m_dataList[n].toInt();
        n++;
        myrq[i]->d136 = m_dataList[n].toDouble();
        n++;
        myrq[i]->s144 = m_dataList[n];
        n++;
        myrq[i]->s148 = m_dataList[n];
        n++;
        myrq[i]->s152 = m_dataList[n];
        n++;
        myrq[i]->w156[0] = m_dataList[n].toInt();
        n++;
        myrq[i]->w156[1] = m_dataList[n].toInt();
        n++;
        myrq[i]->w156[2] = m_dataList[n].toInt();
        n++;
        myrq[i]->d168 = m_dataList[n].toDouble();
        n++;
        myrq[i]->d176 = m_dataList[n].toDouble();
        n++;
        myrq[i]->d184 = m_dataList[n].toDouble();
        n++;
        myrq[i]->yp_count = m_dataList[n].toInt();
        n++;
        for (int j = 0; j < myrq[i]->yp_count; j++) {
            myrq[i]->yp_name[j] = m_dataList[n];
            n++;
            myrq[i]->d656[j] = m_dataList[n].toDouble();
            n++;
            myrq[i]->d2256[j] = m_dataList[n].toDouble();
            n++;
            k = allyp_name_to_index(myrq[i]->yp_name[j], true);
            if (k >= 0)
                myrq[i]->yp[j] = all_yp[k];
        }
        myrq[i]->fcs_count = m_dataList[n].toInt();
        n++;
        if (myrq[i]->fcs_count < 0)
            myrq[i]->fcs_count = 0;
        for (int j = 0; j < myrq[i]->fcs_count; j++) {
            myrq[i]->fcs[j].index = m_dataList[n].toInt();
            n++;
            myrq[i]->fcs[j].name = m_dataList[n];
            n++;
            myrq[i]->fcs[j].source_count = m_dataList[n].toInt();
            n++;
            myrq[i]->fcs[j].target_count = m_dataList[n].toInt();
            n++;
            for (int k = 0; k < myrq[i]->fcs[j].source_count; k++) {
                myrq[i]->fcs[j].a_source[k] = m_dataList[n];
                n++;
                myrq[i]->fcs[j].i_source[k] = m_dataList[n].toInt();
                n++;
            }
            for (int k = 0; k < myrq[i]->fcs[j].target_count; k++) {
                myrq[i]->fcs[j].a_target[k] = m_dataList[n];
                n++;
                myrq[i]->fcs[j].i_target[k] = m_dataList[n].toInt();
                n++;
            }
            myrq[i]->fcs[j].fanyingre = m_dataList[n].toDouble();
            n++;
            myrq[i]->fcs[j].tiaojian = m_dataList[n].stripWhiteSpace();
            n++;
            myrq[i]->fcs[j].d_mol = m_dataList[n].toDouble();
            n++;
            myrq[i]->fcs[j].balance = m_dataList[n].toDouble();
            n++;
            myrq[i]->fcs[j].balance_type = m_dataList[n];
            n++;
            VLCYpManager::resetFcsFanyingType(myrq[i]->fcs[j]);
            VLCYpManager::resetFcsTypeI(myrq[i]->fcs[j]);
        }
        for (int j = 0; j < 20; j++) {
            myrq[i]->w16264[j] = m_dataList[n].toInt();
            n++;
        }
    }
    for (int i = 0; i < mydg_count; i++) {
        mydg[i] = new DAOGUAN;
        mydg[i]->type = m_dataList[n].toInt();
        n++;
        mydg[i]->name = m_dataList[n];
        n++;
        mydg[i]->x1 = m_dataList[n].toInt();
        n++;
        mydg[i]->y1 = m_dataList[n].toInt();
        n++;
        mydg[i]->x2 = m_dataList[n].toInt();
        n++;
        mydg[i]->y2 = m_dataList[n].toInt();
        n++;
        mydg[i]->w24 = m_dataList[n].toInt();
        n++;
        mydg[i]->w28 = m_dataList[n].toInt();
        n++;
        mydg[i]->w32 = m_dataList[n].toInt();
        n++;
        mydg[i]->w36 = m_dataList[n].toInt();
        n++;
        mydg[i]->shape = m_dataList[n].toInt();
        n++;
        mydg[i]->link1 = m_dataList[n];
        n++;
        mydg[i]->key1 = m_dataList[n].toInt();
        n++;
        mydg[i]->done1 = m_dataList[n].toInt();
        n++;
        mydg[i]->link2 = m_dataList[n];
        n++;
        mydg[i]->key2 = m_dataList[n].toInt();
        n++;
        mydg[i]->done2 = m_dataList[n].toInt();
        n++;
        mydg[i]->w68 = m_dataList[n].toInt();
        n++;
        mydg[i]->w72 = m_dataList[n].toInt();
        n++;
        mydg[i]->visited = m_dataList[n].toInt();
        n++;
        mydg[i]->w80 = m_dataList[n].toInt();
        n++;
        mydg[i]->w84 = m_dataList[n].toInt();
        n++;
        mydg[i]->d88 = m_dataList[n].toInt();
        n++;
        mydg[i]->d96 = m_dataList[n].toInt();
        n++;
        mydg[i]->d104 = m_dataList[n].toInt();
        n++;
    }
    for (int i = 0; i < myrq_count; i++) {
        for (int j = 0; j < myrq[i]->yp_count; j++) {
            myrq[i]->s3856[j] = m_dataList[n];
            n++;
            myrq[i]->s3456[j] = m_dataList[n];
            n++;
        }
    }
    myallbl.num = m_dataList[n].toInt();
    n++;
    for (int i = 0; i < myallbl.num; i++) {
        myallbl.b[i].i0 = m_dataList[n].toInt();
        n++;
        myallbl.b[i].i4 = m_dataList[n].toInt();
        n++;
        myallbl.b[i].i8 = m_dataList[n].toInt();
        n++;
        myallbl.b[i].name = m_dataList[n];
        n++;
        myallbl.b[i].text = m_dataList[n];
        n++;
        myallbl.b[i].value = m_dataList[n];
        n++;
        myallbl.b[i].s64 = m_dataList[n];
        n++;
    }
    m = m_dataList[n].toInt();
    n++;
    for (int i = 0; i < m; i++) {
        fun_graph[i].type = m_dataList[n].toInt();
        n++;
        fun_graph[i].x = m_dataList[n].toInt();
        n++;
        fun_graph[i].y = m_dataList[n].toInt();
        n++;
        fun_graph[i].d16 = m_dataList[n].toDouble();
        n++;
        fun_graph[i].d24 = m_dataList[n].toDouble();
        n++;
        fun_graph[i].origin_x = m_dataList[n].toDouble();
        n++;
        fun_graph[i].origin_y = m_dataList[n].toDouble();
        n++;
        fun_graph[i].bk_color = m_dataList[n].toInt();
        n++;
        fun_graph[i].w52 = m_dataList[n].toInt();
        n++;
        fun_graph[i].w56 = m_dataList[n].toInt();
        n++;
        for (int j = 0; j < 5; j++) {
            fun_graph[i].color[j] = m_dataList[n].toInt();
            n++;
            fun_graph[i].w80[j] = m_dataList[n].toInt();
            n++;
            fun_graph[i].prev_x[j] = m_dataList[n].toDouble();
            n++;
            fun_graph[i].cur_x[j] = m_dataList[n].toDouble();
            n++;
            fun_graph[i].w184[j] = m_dataList[n].toInt();
            n++;
            fun_graph[i].prev_y[j] = m_dataList[n].toDouble();
            n++;
            fun_graph[i].cur_y[j] = m_dataList[n].toDouble();
            n++;
            fun_graph[i].x_name[j] = m_dataList[n];
            n++;
            fun_graph[i].y_name[j] = m_dataList[n];
            n++;
        }
    }
    QString s;
    s = m_dataList[n];
    n++;
    m = s.toInt();
    for (int i = 0; i < m; i++) {
        zhu_shi_s[i].lines.clear();
        s = m_dataList[n];
        n++;
        zhu_shi_s[i].flag = s.toInt();
        s = m_dataList[n];
        n++;
        zhu_shi_s[i].x = s.toInt();
        s = m_dataList[n];
        n++;
        zhu_shi_s[i].y = s.toInt();
        s = m_dataList[n];
        n++;
        zhu_shi_s[i].w12 = s.toInt();
        s = m_dataList[n];
        n++;
        zhu_shi_s[i].w16 = s.toInt();
        s = m_dataList[n];
        n++;
        zhu_shi_s[i].s20 = (char)s.toInt();
        s = m_dataList[n];
        n++;
        zhu_shi_s[i].color = s.toInt();
        s = m_dataList[n];
        n++;
        zhu_shi_s[i].w28 = s.toInt();
        s = m_dataList[n];
        n++;
        zhu_shi_s[i].s32 = (char)s.toInt();
        s = m_dataList[n];
        n++;
        zhu_shi_s[i].w36 = s.toInt();
        s = m_dataList[n];
        n++;
        s = m_dataList[n];
        n++;
        s = m_dataList[n];
        n++;
        s = m_dataList[n];
        n++;
        s = m_dataList[n];
        n++;
        zhu_shi_s[i].font = s;
        s = m_dataList[n];
        n++;
        k = s.toInt();
        for (int j = 0; j < k; j++) {
            zhu_shi_s[i].lines += m_dataList[n];
            n++;
        }
    }
    if (n < m_dataList.count()) {
        myallcx.num = m_dataList[n].toInt();
        n++;
        for (int i = 0; i < myallcx.num; i++) {
            myallcx.c[i].n = m_dataList[n].toInt();
            n++;
            myallcx.c[i].i4 = m_dataList[n].toInt();
            n++;
            myallcx.c[i].i8 = m_dataList[n].toInt();
            n++;
            myallcx.c[i].i12 = m_dataList[n].toInt();
            n++;
            for (int j = 0; j < myallcx.c[i].n; j++) {
                myallcx.c[i].line[j] = m_dataList[n];
                n++;
            }
        }
    }
    n++;               /* show_enlarge is saved but not read */
    show_enlarge = 1.0;
    s = m_dataList[n];
    n++;
    m = s.toInt();
    for (int i = 0; i < m; i++) {
        s = m_dataList[n];
        n++;
        mybutton[i].type = s.toInt();
        s = m_dataList[n];
        n++;
        mybutton[i].x = s.toInt();
        s = m_dataList[n];
        n++;
        mybutton[i].y = s.toInt();
        s = m_dataList[n];
        n++;
        mybutton[i].w12 = s.toInt();
        s = m_dataList[n];
        n++;
        mybutton[i].w16 = s.toInt();
        s = m_dataList[n];
        n++;
        mybutton[i].s20 = (char)s.toInt();
        s = m_dataList[n];
        n++;
        mybutton[i].color = s.toInt();
        s = m_dataList[n];
        n++;
        mybutton[i].w28 = s.toInt();
        s = m_dataList[n];
        n++;
        mybutton[i].s32 = (char)s.toInt();
        s = m_dataList[n];
        n++;
        mybutton[i].w36 = s.toInt();
        s = m_dataList[n];
        n++;
        s = m_dataList[n];
        n++;
        s = m_dataList[n];
        n++;
        s = m_dataList[n];
        n++;
        s = m_dataList[n];
        n++;
        mybutton[i].font = s;
        s = m_dataList[n];
        n++;
        mybutton[i].text = s;
        s = m_dataList[n];
        n++;
        mybutton[i].w = s.toInt();
        s = m_dataList[n];
        n++;
        mybutton[i].h = s.toInt();
        s = m_dataList[n];
        n++;
        mybutton[i].w60 = s.toInt();
        s = m_dataList[n];
        n++;
        mybutton[i].w64 = s.toInt();
        s = m_dataList[n];
        n++;
        mybutton[i].w68 = s.toInt();
        s = m_dataList[n];
        n++;
        mybutton[i].w72 = s.toInt();
        s = m_dataList[n];
        n++;
        mybutton[i].w76 = s.toInt();
        s = m_dataList[n];
        n++;
        mybutton[i].w80 = s.toInt();
        s = m_dataList[n];
        n++;
        mybutton[i].w84 = s.toInt();
        s = m_dataList[n];
        n++;
        mybutton[i].w88 = s.toInt();
    }
    for (int i = 0; i < myrq_count; i++) {
        myrq[i]->zhu_shi.lines.clear();
        s = m_dataList[n];
        n++;
        myrq[i]->zhu_shi.flag = s.toInt();
        s = m_dataList[n];
        n++;
        myrq[i]->zhu_shi.x = s.toInt();
        s = m_dataList[n];
        n++;
        myrq[i]->zhu_shi.y = s.toInt();
        s = m_dataList[n];
        n++;
        myrq[i]->zhu_shi.w12 = s.toInt();
        s = m_dataList[n];
        n++;
        myrq[i]->zhu_shi.w16 = s.toInt();
        s = m_dataList[n];
        n++;
        myrq[i]->zhu_shi.s20 = (char)s.toInt();
        s = m_dataList[n];
        n++;
        myrq[i]->zhu_shi.color = s.toInt();
        s = m_dataList[n];
        n++;
        myrq[i]->zhu_shi.w28 = s.toInt();
        s = m_dataList[n];
        n++;
        myrq[i]->zhu_shi.s32 = (char)s.toInt();
        s = m_dataList[n];
        n++;
        myrq[i]->zhu_shi.w36 = s.toInt();
        s = m_dataList[n];
        n++;
        s = m_dataList[n];
        n++;
        s = m_dataList[n];
        n++;
        s = m_dataList[n];
        n++;
        s = m_dataList[n];
        n++;
        myrq[i]->zhu_shi.font = s;
        s = m_dataList[n];
        n++;
        k = s.toInt();
        for (int j = 0; j < k; j++) {
            myrq[i]->zhu_shi.lines += m_dataList[n];
            n++;
        }
    }
    if (version > 1.0f)
        groundcolor = m_dataList[n].toInt();
    set_rq_bitmap();
    set_rq_buble_and_deposit();
    for (int i = 0; i < myrq_count; i++)
        can_draw_rq[i] = true;
}

void VLCCanvasView::openFromFile(const QString& listFile, const char* picFile)
{
    int i;
    free_all_data();
    new_all_data(1);
    readDataFromFile(listFile, m_dataList);
    readDataList();
    for (i = 0; i < myrq_count; i++) {
        if (!myrq_bitmap_white[i])
            myrq_bitmap_white[i] = new QImage;
        if (!myrq_bitmap_black[i])
            myrq_bitmap_black[i] = new QImage;
        if (!myrq_bitmap[i])
            myrq_bitmap[i] = new QImage;
        if (!myrq_bitmap1[i])
            myrq_bitmap1[i] = new QImage;
    }
    if (picFile) {
        FILE* f = fopen(NOAH_PATH_C( picFile ), "rb");
        int size = 0;
        if (f) {
            for (i = 0; i < myrq_count; i++) {
                if (myrq[i]->w8 == 318) {
                    size = 0;
                    fread(&size, 4, 1, f);
                    uchar* buf = (uchar*)malloc(size);
                    if (!buf)
                        break;
                    fread(buf, size, 1, f);
                    myrq_bitmap[i]->loadFromData(buf, size, "PNG");
                    *myrq_bitmap1[i] = myrq_bitmap[i]->copy();
                    *myrq_bitmap[i] = myrq_bitmap[i]->smoothScale(myrq[i]->w60, myrq[i]->w64);
                    free(buf);
                }
            }
            fclose(f);
        }
    }
    m_modified = 0;
    prepar();
}

/* Stops the experiment and puts back the state from before play(). The equations that the user
 * added meanwhile are kept. */
void VLCCanvasView::stop()
{
    int i, j;
    doing_key = 0;
    m_timer->stop();
    TTT = 0;
    if (m_saved) {
        t_myrq_fcs_count = 0;
        for (i = 0; i < myrq_count; i++) {
            MYRQ_FCS* fcs = new MYRQ_FCS;
            t_myrq_fcs[i] = fcs;
            t_myrq_fcs[i]->w0 = 1;
            t_myrq_fcs[i]->name = myrq[i]->name;
            for (j = 0; j < myrq[i]->fcs_count; j++)
                t_myrq_fcs[i]->fcs[j] = myrq[i]->fcs[j];
            t_myrq_fcs[i]->count = myrq[i]->fcs_count;
            t_myrq_fcs_count++;
        }
        new_all_data(0);
        readDataList();
        for (i = 0; i < myrq_count; i++) {
            if (myrq[i]->w156[2] == 1) {
                int no = tmyrq_index_of(i);
                if (no != -1) {
                    for (j = 0; j < t_myrq_fcs[no]->count; j++)
                        myrq[i]->fcs[j] = t_myrq_fcs[no]->fcs[j];
                    myrq[i]->fcs_count = t_myrq_fcs[no]->count;
                }
                myrq[i]->w248 = 0;
            }
        }
        for (i = 0; i < t_myrq_fcs_count; i++) {
            if (t_myrq_fcs[i])
                delete t_myrq_fcs[i];
            t_myrq_fcs[i] = 0;
        }
        t_myrq_fcs_count = 0;
        adjust_key = m_adjustKey;
        adjust_no = m_adjustNo;
    }
    m_saved = false;
    g_bSetJiujd = true;
    prepar();
}

/* Starts the experiment: saves the state for stop() and clears the counters. */
void VLCCanvasView::play()
{
    int i, j;
    m_adjustKey = adjust_key;
    m_adjustNo = adjust_no;
    if (m_saved) {
        t_myrq_fcs_count = 0;
        for (i = 0; i < myrq_count; i++) {
            MYRQ_FCS* fcs = new MYRQ_FCS;
            t_myrq_fcs[i] = fcs;
            t_myrq_fcs[i]->w0 = 1;
            t_myrq_fcs[i]->name = myrq[i]->name;
            for (j = 0; j < myrq[i]->fcs_count; j++)
                t_myrq_fcs[i]->fcs[j] = myrq[i]->fcs[j];
            t_myrq_fcs[i]->count = myrq[i]->fcs_count;
            t_myrq_fcs_count++;
        }
        new_all_data(0);
        readDataList();
        for (i = 0; i < myrq_count; i++) {
            if (myrq[i]->w156[2] == 1) {
                int no = tmyrq_index_of(i);
                if (no != -1) {
                    for (j = 0; j < t_myrq_fcs[no]->count; j++)
                        myrq[i]->fcs[j] = t_myrq_fcs[no]->fcs[j];
                    myrq[i]->fcs_count = t_myrq_fcs[no]->count;
                }
            }
        }
        for (i = 0; i < t_myrq_fcs_count; i++) {
            if (t_myrq_fcs[i])
                delete t_myrq_fcs[i];
            t_myrq_fcs[i] = 0;
        }
        t_myrq_fcs_count = 0;
        adjust_key = m_adjustKey;
        adjust_no = m_adjustNo;
    }
    for (i = 0; i < myrq_count; i++) {
        myrq[i]->d16352 = 0;
        myrq[i]->d17968 = 0;
        for (j = 0; j < myrq[i]->yp_count; j++) {
            myrq[i]->d16368[j] = 0;
            myrq[i]->d17168[j] = 0;
        }
    }
    for (i = 0; i < mydg_count; i++) {
        mydg[i]->qipao = 0;
        mydg[i]->qipao_end = 0;
    }
    g_bSetJiujd = true;
    prepar();
    TTT = 0;
    saveDataList();
    m_saved = true;
    add_yp_by_fcs();
    add_duo_qi_before_runing();
    VLCYpManager::resortFcsIndex(-1);
    VLCYpManager::procAutoFcs(-1);
    doing_key = 1;
    now_t = clock();
    m_timer->start(60);
}

/* Reads the reagents and the equations, once. */
int VLCCanvasView::loadConfigData()
{
    if (g_bLoadYpFcsOK)
        return g_bLoadYpFcsOK;
    qApp->processEvents();
    NK2WaitDialog* dlg = new NK2WaitDialog(tr("\xd5\xfd\xd4\xda\xbc\xd3\xd4\xd8\xd2\xa9\xc6\xb7\xbf\xe2..."), this);
    dlg->start();
    qApp->processEvents();
    read_all_yp(DATA_PATH + "vlcyp.con");
    all_fcs_count = 0;
    read_all_fcs(DATA_PATH + "vlcfcs.con");
    VLCYpManager::relateFcs();
    dlg->stop();
    if (dlg)
        delete dlg;
    g_bLoadYpFcsOK = 1;
    return g_bLoadYpFcsOK;
}

/* Puts filter paper into a funnel, or takes it out. */
void VLCCanvasView::procLuZhi()
{
    qDebug("[%s:%d]%s", "vlccanvasview.cpp", 4228, "procLuZhi");
    if (myrq[adjust_no]->w8 == 209) {
        if (myrq[adjust_no]->w108 == 0) {
            myrq_bitmap_white[adjust_no]->load(bitmap_path + "ld_lz.bmp");
            *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            myrq[adjust_no]->w108 = 1;
        } else if (myrq[adjust_no]->w108 == 1) {
            myrq_bitmap_white[adjust_no]->load(bitmap_path + "ld.bmp");
            *myrq_bitmap[adjust_no] = myrq_bitmap_white[adjust_no]->copy();
            myrq[adjust_no]->w108 = 0;
        }
    }
    if (doing_key != 1)
        redraw(1);
}

void VLCCanvasView::procLongPress()
{
    mouse_down_key = 0;
    m_pressTimer->stop();
    initPopupMenu();
#ifdef NOAH_HOST_RESIZE
    /* the vendor's place is for the window's on the device */
    switch (m_popMenu->exec(QPoint(mouse_X + 10, mouse_Y + 20) + noahWindowShift(this))) {
#else
    switch (m_popMenu->exec(QPoint(mouse_X + 10, mouse_Y + 20))) {
#endif
    case 0:
        procDianRan();
        break;
    case 1:
        procXiMie();
        break;
    case 2:
        procQingDao();
        break;
    case 3:
        procSaiZi();
        break;
    case 4:
        procLuZhi();
        break;
    case 5:
        procShiMianWang();
        break;
    case 6:
        procTianJiaYp();
        break;
    case 7:
        procTieJia();
        break;
    case 8:
        procTieQuan();
        break;
    case 9:
        deleteObject();
        break;
    case 10:
        procObjectAttribute();
        break;
    }
    if (m_keepOn)
        keepOn();
}

/* 圆底烧瓶 */
void VLCCanvasView::createYuanDiShaoPing()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w8 = 104;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->d40 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    if (creat_model == 100) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "ydsp100.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_ydsp100.bmp");
    }
    *myrq_bitmap[myrq_count] = myrq_bitmap_white[myrq_count]->copy();
    setRqGaiZi(myrq_count, -12.0 / 88, -47.0 / 82, 10.0 / 88, -35.0 / 82, 1);
    myrq[myrq_count]->w76 = 0x969696;
    QRect rect(0, 0, myrq_bitmap[myrq_count]->width(), myrq_bitmap[myrq_count]->height());
    myrq_buble[myrq_count] = new TBuble(rect, 0xffffff, 0);
    myrq_deposit[myrq_count] = new TDeposit(rect);
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* 锥形瓶 */
void VLCCanvasView::createZhuiXingPing()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w8 = 103;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->d40 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    if (creat_model == 100) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "zxp100.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_zxp100.bmp");
    } else if (creat_model == 250) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "zxp250.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_zxp250.bmp");
    }
    *myrq_bitmap[myrq_count] = myrq_bitmap_white[myrq_count]->copy();
    if (creat_model == 100) {
        setRqGaiZi(myrq_count, -6.0 / 43, -31.0 / 52, 5.0 / 43, -20.0 / 52, 1);
    } else if (creat_model == 250) {
        setRqGaiZi(myrq_count, -8.0 / 58, -38.0 / 66, 7.0 / 58, -27.0 / 66, 1);
    }
    myrq[myrq_count]->w76 = 0x969696;
    QRect rect(0, 0, myrq_bitmap[myrq_count]->width(), myrq_bitmap[myrq_count]->height());
    myrq_buble[myrq_count] = new TBuble(rect, 0xffffff, 0);
    myrq_deposit[myrq_count] = new TDeposit(rect);
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* 烧杯 */
void VLCCanvasView::createShaoBei()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w8 = 102;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->d40 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    if (creat_model == 100) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "sb100.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_sb100.bmp");
    } else if (creat_model == 200) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "sb200.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_sb200.bmp");
    } else if (creat_model == 500) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "sb500.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_sb500.bmp");
    }
    *myrq_bitmap[myrq_count] = myrq_bitmap_white[myrq_count]->copy();
    QRect rect(0, 0, myrq_bitmap[myrq_count]->width(), myrq_bitmap[myrq_count]->height());
    myrq_buble[myrq_count] = new TBuble(rect, 0xffffff, 0);
    myrq_deposit[myrq_count] = new TDeposit(rect);
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

void VLCCanvasView::initGlobalVar()
{
    int i;
    form4_show_key = 0;
    m_keepOn = 0;
    m_dataList.clear();
    m_daoGuanDoing = 0;
    m_saved = false;
    myrq_count = 0;
    mydg_count = 0;
    for (i = 0; i < 102; i++) {
        zhu_shi_s[i].flag = 0;
        zhu_shi_s[i].lines.clear();
    }
    for (i = 0; i < 10; i++)
        fun_graph[i].type = 0;
    new_all_data(1);
    myallbl.clear();
    bitmap_guti_fen.load(bitmap_path + "guti.bmp");
    bitmap_mukuai.load(bitmap_path + "muwen.bmp");
    myallbl.b[0].text = tr("\xca\xb1\xbc\xe4\xb1\xe4\xc1\xbf");
}

#ifdef NOAH_HOST_RESIZE
/* Host resize: the off-screen image follows the widget (the objects
 * keep their coordinates; more or less of the canvas shows). */
void VLCCanvasView::resizeEvent(QResizeEvent*)
{
    if (m_back.isNull() || m_back.size() == size())
        return;
    m_back.resize(width(), height());
    redrawAll();
    m_original = m_screen.convertToImage();
}
#endif

void VLCCanvasView::newProject()
{
    initGlobalVar();
    m_back.resize(width(), height());
    m_back.fill(backgroundColor());
    m_modified = 0;
    if (g_pMainWindow)
        g_pMainWindow->setUIClickEnable();
    redrawAll();
}

void VLCCanvasView::initUI()
{
    setFixedSize(320, 214);
    QFont f = font();
    f.setPointSize(12);
    setFont(f);
    m_pressTimer = new QTimer(this);
    connect(m_pressTimer, SIGNAL(timeout()), this, SLOT(procLongPress()));
    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(procTiming()));
    setBackgroundMode(NoBackground);
    i_bitmap_type = 1;
    bitmap_path = PICS_PATH + "res/";
    groundcolor = 0xc8c8c8;
    newProject();
    QTimer::singleShot(30, this, SLOT(loadConfigData()));
}

VLCCanvasView::VLCCanvasView(QWidget* parent, const char* name, uint wflags)
    : QWidget(parent, name, wflags), m_popMenu(0), m_timer(0), m_caseAttr(0), m_modified(0)
{
    for (int i = 0; i < 100; i++) {
        myrq_bitmap_white[i] = 0;
        myrq_bitmap_black[i] = 0;
        myrq_bitmap[i] = 0;
        myrq_bitmap1[i] = 0;
    }
    initUI();
}

/* The picture set changed: 光影 in res/, 黑白 in res/white/. */
void VLCCanvasView::reloadImages()
{
    if (i_bitmap_type == 0)
        bitmap_path = PICS_PATH + "res/white/";
    else
        bitmap_path = PICS_PATH + "res/";
    set_rq_bitmap();
    redrawAll();
}

/* 集气瓶; a negative model stands on its mouth */
void VLCCanvasView::createJiQiPing()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w8 = 107;
    myrq[myrq_count]->w12 = (int)fabs((double)creat_model);
    myrq[myrq_count]->d40 = myrq[myrq_count]->w12;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    if (creat_model == 100) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "jqp.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_jqp.bmp");
        *myrq_bitmap[myrq_count] = myrq_bitmap_white[myrq_count]->copy();
        setRqGaiZi(myrq_count, -9.0 / 36, -32.0 / 54, 7.0 / 36, -21.0 / 54, 1);
        myrq[myrq_count]->w24 = 0;
        myrq[myrq_count]->w76 = 0x969696;
    } else {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "d_jqp.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_d_jqp.bmp");
        *myrq_bitmap[myrq_count] = myrq_bitmap_white[myrq_count]->copy();
        setRqGaiZi(myrq_count, -9.0 / 36, 31.0 / 54, 9.0 / 36, 21.0 / 54, 1);
        myrq[myrq_count]->w24 = 1;
        myrq[myrq_count]->w76 = 0x969696;
    }
    QRect rect(0, 0, myrq_bitmap[myrq_count]->width(), myrq_bitmap[myrq_count]->height());
    myrq_buble[myrq_count] = new TBuble(rect, 0xffffff, 0);
    myrq_deposit[myrq_count] = new TDeposit(rect);
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* 胶头滴管 */
void VLCCanvasView::createJiaoTouDiGuan()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w104 = 1;
    myrq[myrq_count]->w8 = 204;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->d40 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    myrq_bitmap_white[myrq_count]->load(bitmap_path + "jtdg_2.bmp");
    myrq_bitmap_black[myrq_count]->load(bitmap_path + "_jtdg_2.bmp");
    *myrq_bitmap[myrq_count] = myrq_bitmap_white[myrq_count]->copy();
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* 温度计 */
void VLCCanvasView::createWenDuJi()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w56 = 1;
    myrq[myrq_count]->w8 = 303;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->d40 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    myrq_bitmap[myrq_count]->load(bitmap_path + "wendj.bmp");
    vlcMakeImageTransparent(*myrq_bitmap[myrq_count], Qt::white);
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* 玻璃棒; model 2 lies slanted */
void VLCCanvasView::createBoLiBang()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w8 = 311;
    myrq[myrq_count]->w80 = 0;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    myrq[myrq_count]->w56 = 0;
    myrq[myrq_count]->d40 = 0;
    if (creat_model == 1) {
        myrq_bitmap[myrq_count]->load(bitmap_path + "bolb.bmp");
        myrq[myrq_count]->w60 = 0;
        myrq[myrq_count]->w64 = -myrq_bitmap[myrq_count]->height() / 2;
        myrq[myrq_count]->w68 = 0;
        myrq[myrq_count]->w72 = myrq_bitmap[myrq_count]->height() / 2;
    } else if (creat_model == 2) {
        myrq_bitmap[myrq_count]->load(bitmap_path + "bolb_x.bmp");
        myrq[myrq_count]->w60 = -(myrq_bitmap[myrq_count]->width() / 2) + 1;
        myrq[myrq_count]->w64 = -myrq_bitmap[myrq_count]->height() / 2;
        myrq[myrq_count]->w68 = myrq_bitmap[myrq_count]->width() / 2 - 1;
        myrq[myrq_count]->w72 = myrq_bitmap[myrq_count]->height() / 2;
    }
    vlcMakeImageTransparent(*myrq_bitmap[myrq_count], Qt::white);
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* U型干燥管, filled with 20 g of CuSO4 */
void VLCCanvasView::createUXingGanZaoGuan()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w8 = 108;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->d40 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    myrq_bitmap_white[myrq_count]->load(bitmap_path + "uxg.bmp");
    myrq_bitmap_black[myrq_count]->load(bitmap_path + "_uxg.bmp");
    *myrq_bitmap[myrq_count] = myrq_bitmap_white[myrq_count]->copy();
    setRqGaiZi(myrq_count, -24.0 / 48, -45.0 / 79, -12.0 / 48, -33.0 / 79, 1);
    myrq[myrq_count]->w76 = 0x969696;
    setRqGaiZi(myrq_count, 11.0 / 48, -45.0 / 79, 24.0 / 48, -33.0 / 79, 2);
    myrq[myrq_count]->w100 = 0x969696;
    int n = myrq[myrq_count]->yp_count;
    myrq[myrq_count]->yp_name[n] = gs_pYpCuSO4->symbol;
    myrq[myrq_count]->d2256[n] = 20.0 / gs_pYpCuSO4->fenziliang;
    myrq[myrq_count]->d656[n] = 20.0;
    myrq[myrq_count]->yp[n] = gs_pYpCuSO4;
    myrq[myrq_count]->d1456[n] = 20.0 / gs_pYpCuSO4->midu;
    myrq[myrq_count]->yp_count++;
    QRect rect(0, 0, myrq_bitmap[myrq_count]->width(), myrq_bitmap[myrq_count]->height());
    myrq_buble[myrq_count] = new TBuble(rect, 0xffffff, 0);
    myrq_deposit[myrq_count] = new TDeposit(rect);
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* 硬质玻璃管, a stopper at each end */
void VLCCanvasView::createYingZhiBoLiGuan()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w8 = 106;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->d40 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    if (creat_model == 100) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "blg.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_blg.bmp");
    }
    *myrq_bitmap[myrq_count] = myrq_bitmap_white[myrq_count]->copy();
    setRqGaiZi(myrq_count, -55.0 / 99, -7.0 / 18, -42.0 / 99, 7.0 / 18, 1);
    myrq[myrq_count]->w76 = 0x969696;
    setRqGaiZi(myrq_count, 52.0 / 99, -7.0 / 18, 42.0 / 99, 7.0 / 18, 2);
    myrq[myrq_count]->w100 = 0x969696;
    QRect rect(0, 0, myrq_bitmap[myrq_count]->width(), myrq_bitmap[myrq_count]->height());
    myrq_buble[myrq_count] = new TBuble(rect, 0xffffff, 0);
    myrq_deposit[myrq_count] = new TDeposit(rect);
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* 酒精灯 */
void VLCCanvasView::createJiuJingDeng()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w56 = 1;
    myrq[myrq_count]->w8 = 302;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->d40 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    myrq_bitmap[myrq_count]->load(bitmap_path + "jjd.bmp");
    myrq_bitmap_white[myrq_count]->load(bitmap_path + "jjd_g.bmp");
    vlcMakeImageTransparent(*myrq_bitmap[myrq_count], Qt::white);
    vlcMakeImageTransparent(*myrq_bitmap_white[myrq_count], Qt::white);
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* 铁架台 */
void VLCCanvasView::createTieJiaTai()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w8 = 301;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->d40 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    if (creat_model == 0) {
        myrq_bitmap[myrq_count]->load(bitmap_path + "tiejt0.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "tiej0.bmp");
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "tieq0.bmp");
        myrq_bitmap1[myrq_count]->load(bitmap_path + "shimm.bmp");
    } else if (creat_model == 1) {
        myrq_bitmap[myrq_count]->load(bitmap_path + "tiejt1.bmp");
        m_draw.reloadTieJ1Bitmap(myrq_count);
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "tieq1.bmp");
        myrq_bitmap1[myrq_count]->load(bitmap_path + "shimm1.bmp");
    }
    vlcMakeImageTransparent(*myrq_bitmap[myrq_count], Qt::white);
    vlcMakeImageTransparent(*myrq_bitmap_black[myrq_count], Qt::white);
    vlcMakeImageTransparent(*myrq_bitmap_white[myrq_count], Qt::white);
    vlcMakeImageTransparent(*myrq_bitmap1[myrq_count], Qt::white);
    int h = myrq_bitmap[myrq_count]->height();
    myrq[myrq_count]->w104 = 1;
    if (myrq[myrq_count]->w12 == 0) {
        myrq[myrq_count]->w108 = 2;
        myrq[myrq_count]->w116 = 140 * h / 206;
        myrq[myrq_count]->w124 = 72 * h / 206;
    } else if (myrq[myrq_count]->w12 == 1) {
        myrq[myrq_count]->w108 = 0;
        myrq[myrq_count]->w116 = 100 * h / 206;
        myrq[myrq_count]->w124 = 72 * h / 206;
    }
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* 试管; the model is its angle */
void VLCCanvasView::createShiGuan()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->d40 = 100;
    myrq[myrq_count]->w8 = 101;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    if (creat_model == 0) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "sg0.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_sg0.bmp");
    } else if (creat_model == 45) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "sg45.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_sg45.bmp");
    } else if (creat_model == 97) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "sg97.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_sg97.bmp");
    }
    *myrq_bitmap[myrq_count] = myrq_bitmap_white[myrq_count]->copy();
    if (creat_model == 0)
        setRqGaiZi(myrq_count, -16.0 / 36, -52.0 / 88, 14.0 / 36, -38.0 / 88, 1);
    myrq[myrq_count]->w76 = 0x969696;
    QRect rect(0, 0, myrq_bitmap[myrq_count]->width(), myrq_bitmap[myrq_count]->height());
    myrq_buble[myrq_count] = new TBuble(rect, 0xffffff, 0);
    myrq_deposit[myrq_count] = new TDeposit(rect);
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* 平底烧瓶 */
void VLCCanvasView::createPingDiShaoPing()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w8 = 105;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->d40 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    if (creat_model == 100) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "pdsp100.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_pdsp100.bmp");
    }
    *myrq_bitmap[myrq_count] = myrq_bitmap_white[myrq_count]->copy();
    setRqGaiZi(myrq_count, -12.0 / 86, -46.0 / 79, 10.0 / 86, -33.0 / 79, 1);
    myrq[myrq_count]->w76 = 0x969696;
    QRect rect(0, 0, myrq_bitmap[myrq_count]->width(), myrq_bitmap[myrq_count]->height());
    myrq_buble[myrq_count] = new TBuble(rect, 0xffffff, 0);
    myrq_deposit[myrq_count] = new TDeposit(rect);
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* 碱式滴定管 */
void VLCCanvasView::createJianShiDiDingGuan()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w104 = 1;
    myrq[myrq_count]->w8 = 208;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->d40 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    if (creat_model == 50) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "jsddg.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_jsddg.bmp");
    }
    *myrq_bitmap[myrq_count] = myrq_bitmap_white[myrq_count]->copy();
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* 酸式滴定管 */
void VLCCanvasView::createSuanShiDiDingGuan()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w104 = 1;
    myrq[myrq_count]->w8 = 207;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->d40 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    if (creat_model == 50) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "ssddg.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_ssddg.bmp");
    }
    *myrq_bitmap[myrq_count] = myrq_bitmap_white[myrq_count]->copy();
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* 分液漏斗 */
void VLCCanvasView::createFenYiLouDou()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w104 = 1;
    myrq[myrq_count]->w8 = 211;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->d40 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    if (creat_model == 50) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "fyld.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_fyld.bmp");
    }
    *myrq_bitmap[myrq_count] = myrq_bitmap_white[myrq_count]->copy();
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* 长颈漏斗 */
void VLCCanvasView::createChangJingLouDou()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w104 = 0;
    myrq[myrq_count]->w8 = 210;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->d40 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    if (creat_model == 50) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "cjld.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_cjld.bmp");
    }
    *myrq_bitmap[myrq_count] = myrq_bitmap_white[myrq_count]->copy();
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* 漏斗 */
void VLCCanvasView::createLouDou()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w104 = 0;
    myrq[myrq_count]->w8 = 209;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->d40 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    if (creat_model == 50) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "ld.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_ld.bmp");
    }
    *myrq_bitmap[myrq_count] = myrq_bitmap_white[myrq_count]->copy();
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* 水槽, filled with 599.9328 g of water */
void VLCCanvasView::createShuiCao()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w104 = 1;
    myrq[myrq_count]->w8 = 212;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->d40 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    myrq_bitmap_white[myrq_count]->load(bitmap_path + "shuic.bmp");
    myrq_bitmap_black[myrq_count]->load(bitmap_path + "_shuic.bmp");
    *myrq_bitmap[myrq_count] = myrq_bitmap_white[myrq_count]->copy();
    int n = myrq[myrq_count]->yp_count;
    myrq[myrq_count]->yp_name[n] = gs_pYpH2O->symbol;
    myrq[myrq_count]->d2256[n] = 599.9328 / gs_pYpH2O->fenziliang;
    myrq[myrq_count]->d656[n] = 599.9328;
    myrq[myrq_count]->d1456[n] = 599.9328 / gs_pYpH2O->midu;
    myrq[myrq_count]->yp[n] = gs_pYpH2O;
    myrq[myrq_count]->yp_count++;
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* 蒸发皿 */
void VLCCanvasView::createZhengFaMing()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w8 = 121;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->d40 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    myrq_bitmap_white[myrq_count]->load(bitmap_path + "zfm_50.bmp");
    myrq_bitmap_black[myrq_count]->load(bitmap_path + "_zfm_50.bmp");
    *myrq_bitmap[myrq_count] = myrq_bitmap_white[myrq_count]->copy();
    QRect rect(0, 0, myrq_bitmap[myrq_count]->width(), myrq_bitmap[myrq_count]->height());
    myrq_buble[myrq_count] = new TBuble(rect, 0xffffff, 0);
    myrq_deposit[myrq_count] = new TDeposit(rect);
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* 广口瓶 */
void VLCCanvasView::createGuangKouPing()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w104 = 1;
    myrq[myrq_count]->w8 = 201;
    myrq[myrq_count]->d40 = 100;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    if (creat_model == 100) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "gkp.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_gkp.bmp");
    }
    if (creat_model == 1000) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "gkp_z.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_gkp.bmp");
    }
    *myrq_bitmap[myrq_count] = myrq_bitmap_white[myrq_count]->copy();
    setRqGaiZi(myrq_count, -0.2, -28.0 / 49, 0.2, -16.0 / 49, 1);
    myrq[myrq_count]->w76 = 0x969696;
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

/* 细口瓶 */
void VLCCanvasView::createXiKouPing()
{
    int x = mouse_X;
    int y = mouse_Y;
    myrq[myrq_count] = new RONGQI;
    new_myrq_i_data(myrq_count);
    myrq[myrq_count]->zhu_shi.lines.clear();
    myrq[myrq_count]->type = 1;
    myrq[myrq_count]->name = tr("\xc8\xdd\xc6\xf7") + QString::number(myrq_add_no);   /* 容器 */
    myrq[myrq_count]->w104 = 1;
    myrq[myrq_count]->w8 = 202;
    myrq[myrq_count]->d40 = 100;
    myrq[myrq_count]->w12 = creat_model;
    myrq[myrq_count]->x = x;
    myrq[myrq_count]->y = y;
    if (creat_model == 100) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "xkp.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_xkp.bmp");
    }
    if (creat_model == 1000) {
        myrq_bitmap_white[myrq_count]->load(bitmap_path + "xkp_z.bmp");
        myrq_bitmap_black[myrq_count]->load(bitmap_path + "_xkp.bmp");
    }
    *myrq_bitmap[myrq_count] = myrq_bitmap_white[myrq_count]->copy();
    setRqGaiZi(myrq_count, -0.2, -31.0 / 52, 0.2, -18.0 / 52, 1);
    myrq[myrq_count]->w76 = 0x969696;
    m_offsetX = x - myrq[myrq_count]->x;
    m_offsetY = y - myrq[myrq_count]->y;
    adjust_key = creat_key;
    adjust_no = myrq_count;
    myrq_count++;
    myrq_add_no++;
    creat_key = 0;
}

void VLCCanvasView::createObject()
{
    adjust_key = 0;
    adjust_no = 0;
    adjust_in = 0;
    switch (creat_key) {
    case 101:
        createShiGuan();
        break;
    case 102:
        createShaoBei();
        break;
    case 103:
        createZhuiXingPing();
        break;
    case 104:
        createYuanDiShaoPing();
        break;
    case 105:
        createPingDiShaoPing();
        break;
    case 106:
        createYingZhiBoLiGuan();
        break;
    case 107:
        createJiQiPing();
        break;
    case 108:
        createUXingGanZaoGuan();
        break;
    case 121:
        createZhengFaMing();
        break;
    case 201:
        createGuangKouPing();
        break;
    case 202:
        createXiKouPing();
        break;
    case 204:
        createJiaoTouDiGuan();
        break;
    case 207:
        createSuanShiDiDingGuan();
        break;
    case 208:
        createJianShiDiDingGuan();
        break;
    case 209:
        createLouDou();
        break;
    case 210:
        createChangJingLouDou();
        break;
    case 211:
        createFenYiLouDou();
        break;
    case 212:
        createShuiCao();
        break;
    case 301:
        createTieJiaTai();
        break;
    case 302:
        createJiuJingDeng();
        break;
    case 303:
        createWenDuJi();
        break;
    case 311:
        createBoLiBang();
        break;
    case 316:
        createMuKuai();
        break;
    case 318:
        createTuPian();
        break;
    case 1000:
        createZhuShi();
        break;
    case 1001:
        createDaoGuan();
        break;
    case 2000:
        createButton();
        break;
    case 3000:
        createQuXian();
        break;
    }
}

void VLCCanvasView::toCreateObject()
{
    if (creat_key == 0)
        return;
    createObject();
    g_bSetJiujd = true;
    if (doing_key == 0)
        m_modified = 1;
    drawRestingObjects();
    redraw(1);
    {
        QImage img;
        img = m_screen;
        m_original = img;
    }
    if (g_pMainWindow)
        g_pMainWindow->setUIClickEnable();
}

void VLCCanvasView::mouseReleaseEvent(QMouseEvent* e)
{
    QWidget::mouseReleaseEvent(e);
    if (e == 0)
        return;
    mouse_X = e->x();
    mouse_Y = e->y();
    if (creat_key == 1000 || creat_key == 2000)
        toCreateObject();
    if (adjust_key == -1)
        adjust_key = 0;
    if (doing_key == 1)
        now_t = clock();
    if (mouse_down_key == 1) {
        mouse_down_key = 0;
        m_pressTimer->stop();
        bool found = false;
        if (doing_key == 1) {
            if (findControlButton(mouse_X, mouse_Y)) {
                ControlButton::deal(this, m_screen);
                found = true;
            } else if (findButtonObject(mouse_X, mouse_Y))
                found = true;
        }
        if (!found) {
            make_cong_shu();
            make_dg_cong_shu();
            if (doing_key != 1)
                redrawAll();
        }
    }
    if (m_keepOn)
        keepOn();
}

/* NOAH_RIGHT_CLICK (builds with a mouse, e.g. host-native ones): a right
 * click opens the long-press menu at once (procLongPress) instead of
 * starting its 300 ms timer; the press logic before it (the object under
 * the pointer) is the same for every button. */
void VLCCanvasView::mousePressEvent(QMouseEvent* e)
{
    QWidget::mousePressEvent(e);
    if (e == 0)
        return;
    mouse_X = e->x();
    mouse_Y = e->y();
    mouse_down_key = 1;
    if (doing_key == 1) {
        pause();
        doing_key = 1;
        m_keepOn = 1;
    } else {
        m_keepOn = 0;
    }
    if (creat_key == 1000 || creat_key == 2000)
        return;
    if (creat_key == 0)
        toAdjustObject();
    else
        toCreateObject();
#ifdef NOAH_RIGHT_CLICK
    if (e->button() == RightButton && m_pressTimer->isActive())
        procLongPress();                /* the long press at once */
#endif
}
