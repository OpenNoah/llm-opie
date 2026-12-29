/*
 * imhwframe.cpp: IMHWFrame, handwriting for the player and the lesson programs. What is
 * written goes to the Hanwang recogniser (HWRecognize() in 3rdParty/libchshw.so); its
 * first candidate is sent with signalSendChar(), picking another one replaces it, and a
 * picked one brings up its associations (engine.h).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qpainter.h>
#include <qpen.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qtimer.h>
#include <qtextcodec.h>
#include <qdatastream.h>
#include <qlist.h>
#include <qpe/config.h>
#include "imhwframe.h"
#include "engine.h"

#define MAX_POINTS 1024
#define RESULT_SIZE 64

/* The keys of the panel: rows of s_keyRects. */
enum {
    HWKEY_NONE = -1,
    HWKEY_CLOSE = 0,
    HWKEY_CHINESE, HWKEY_LOWER, HWKEY_UPPER, HWKEY_DIGIT, HWKEY_SYMBOL,
    HWKEY_SPACE, HWKEY_BACKSPACE,
    HWKEY_GRAY,         /* drawn gray, does nothing */
    HWKEY_DELETE, HWKEY_ENTER,
    HWKEY_STYLE,        /* between the full screen and the strip */
    HWKEY_PREV, HWKEY_NEXT,
    HWKEY_PAGE          /* the page to write on */
};

/* By key and style; the keys below the page: from the top of the panel's picture. */
static const THWRect s_keyRects[][3] = {
    { { 293, 5, 312, 22 }, { 293, 5, 312, 22 }, { 290, 5, 312, 22 } },
    { { 30, 26, 53, 43 }, { 30, 26, 53, 43 }, { 5, 26, 72, 42 } },
    { { 55, 26, 78, 43 }, { 55, 26, 78, 43 }, { 5, 44, 72, 60 } },
    { { 80, 26, 104, 43 }, { 80, 26, 104, 43 }, { 5, 62, 72, 78 } },
    { { 106, 26, 130, 43 }, { 106, 26, 130, 43 }, { 5, 80, 37, 96 } },
    { { 132, 26, 156, 43 }, { 132, 26, 156, 43 }, { 39, 80, 72, 96 } },
    { { 184, 26, 207, 43 }, { 184, 26, 207, 43 }, { 245, 44, 278, 60 } },
    { { 235, 26, 259, 43 }, { 235, 26, 259, 43 }, { 280, 44, 312, 60 } },
    { { 158, 26, 182, 43 }, { 158, 26, 182, 43 }, { 245, 26, 312, 42 } },
    { { 209, 26, 233, 43 }, { 209, 26, 233, 43 }, { 245, 62, 312, 78 } },
    { { 287, 26, 312, 43 }, { 287, 26, 312, 43 }, { 245, 80, 312, 96 } },
    { { 4, 26, 30, 43 }, { 4, 26, 30, 43 }, { -1, -1, -1, -1 } },
    { { 66, 5, 81, 20 }, { 66, 5, 81, 20 }, { 66, 5, 81, 20 } },
    { { 258, 5, 273, 20 }, { 258, 5, 273, 20 }, { 258, 5, 273, 20 } },
    { { 0, 0, 320, 194 }, { 79, 27, 158, 95 }, { 160, 27, 239, 95 } }
};

#define KEYRECT(k, s) s_keyRects[k][s]
#define SET_RECT(r, from) \
    ((r).left = (from).left, (r).top = (from).top, (r).right = (from).right, \
     (r).bottom = (from).bottom)
#define IN_KEY(x, y, k, s) \
    ((x) >= KEYRECT(k, s).left && (x) <= KEYRECT(k, s).right && \
     (y) >= KEYRECT(k, s).top && (y) <= KEYRECT(k, s).bottom)

/* Vendor quirk kept: with no key pressed (m_key is -1) the rectangle is read from before the
 * table; what is there gives a place off the screen. */
#ifdef __mips__
#define DRAW_KEY(from, k, dy) \
    QPixmap pm(QSize(10, 10)); \
    pm.resize(KEYRECT(k, m_style).right - KEYRECT(k, m_style).left + 1, \
              KEYRECT(k, m_style).bottom - KEYRECT(k, m_style).top + 1); \
    bitBlt(&pm, 0, 0, from, KEYRECT(k, m_style).left, KEYRECT(k, m_style).top + dy, \
           KEYRECT(k, m_style).right - KEYRECT(k, m_style).left + 1, \
           KEYRECT(k, m_style).bottom - KEYRECT(k, m_style).top + 1); \
    QPainter p(this); \
    p.drawPixmap(KEYRECT(k, m_style).left + 1, \
                 KEYRECT(k, m_style).top + height() - m_pm->height(), pm);
#else
#define DRAW_KEY(from, k, dy) \
    if ((int)(k) >= 0) { \
    QPixmap pm(QSize(10, 10)); \
    pm.resize(KEYRECT(k, m_style).right - KEYRECT(k, m_style).left + 1, \
              KEYRECT(k, m_style).bottom - KEYRECT(k, m_style).top + 1); \
    bitBlt(&pm, 0, 0, from, KEYRECT(k, m_style).left, KEYRECT(k, m_style).top + dy, \
           KEYRECT(k, m_style).right - KEYRECT(k, m_style).left + 1, \
           KEYRECT(k, m_style).bottom - KEYRECT(k, m_style).top + 1); \
    QPainter p(this); \
    p.drawPixmap(KEYRECT(k, m_style).left + 1, \
                 KEYRECT(k, m_style).top + height() - m_pm->height(), pm); \
    }
#endif

#define FIRST_X 85      /* the first candidate, and the last character sent */
#define CHAR_X  35

char acFilePng[10];
QRect hanziRect[10];            /* the candidates of the first page */
QRect fullRect(0, 0, 320, 194);
uint IMHWFrame::curRecogType;
bool IMHWFrame::isKernelInited;
char pRam[0x3800];
unsigned char *pRom;
THWAttribute attr;
QRect IMHWFrame::fullRegion(0, 0, 321, 195);
SamplePoint INVALID_point = { -1, -1 };

static bool s_adjust;           /* the next adjustFrame() starts the timer */
static int s_charWidth;         /* of a candidate */
static bool s_firstPaint;

void IMHWFrame::addAStrokeEnd()
{
    m_recogTimer->start(m_interval, true);
    if (m_pointCount != MAX_POINTS) {
        m_points[m_pointCount].x = m_strokeEnd.x;
        m_points[m_pointCount].y = m_strokeEnd.y;
        m_pointCount++;
    }
}

/* Vendor bug kept: compares with the place the point goes to (an old character's point),
 * not with the last one. */
void IMHWFrame::addStrokePoint(short x, short y)
{
    int dx = m_points[m_pointCount].x - x;
    if (dx < 0)
        dx = -dx;
    if (dx < 10) {
        int dy = m_points[m_pointCount].y - y;
        if (dy < 0)
            dy = -dy;
        if (dy < 10)
            return;
    }
    if (m_pointCount != MAX_POINTS) {
        m_points[m_pointCount].x = x;
        m_points[m_pointCount].y = y;
        m_pointCount++;
    }
}

void IMHWFrame::addStrokeEnd()
{
    m_points[m_pointCount - 1].x = m_charEnd.x;
    m_points[m_pointCount - 1].y = m_charEnd.y;
}

void IMHWFrame::mouseReleaseEvent(QMouseEvent *e)
{
    int x = e->x();
    int y = e->y();
    int style = m_style;

    m_pos.setX(-1);
    if (m_key == HWKEY_NONE && m_arrowKey == HWKEY_NONE && m_area == -1)
        return;
    if (m_key == HWKEY_NONE && m_arrowKey == HWKEY_NONE) {
        m_key = HWKEY_PAGE;
        m_style = m_area;
    } else {
        if (m_key == HWKEY_NONE)
            m_key = m_arrowKey;
        y -= height() - m_pm->height();
    }
    if (!IN_KEY(x, y, m_key, m_style)) {
        if (m_key == HWKEY_PAGE) {
            m_style = style;
            emit signal(HWKEY_PAGE);
        } else if (m_key == HWKEY_PREV || m_key == HWKEY_NEXT) {
            m_key = HWKEY_NONE;
        } else {
            DRAW_KEY(m_pm, m_key, 1)
            m_key = HWKEY_NONE;
            m_style = style;
        }
    } else {
        m_style = style;
        emit signal(m_key);
    }
    switch (m_key) {
    case HWKEY_NONE:
        break;
    case HWKEY_CLOSE:
    case HWKEY_SPACE:
    case HWKEY_BACKSPACE:
    case HWKEY_GRAY:
    case HWKEY_DELETE:
    case HWKEY_ENTER:
    case HWKEY_STYLE:
        {
            DRAW_KEY(m_pm, m_key, 0)
        }
        break;
    case HWKEY_CHINESE:
    case HWKEY_LOWER:
    case HWKEY_UPPER:
    case HWKEY_DIGIT:
    case HWKEY_SYMBOL:
        if (m_key == (int)curRecogType)
            return;
        {
            DRAW_KEY(m_pm, curRecogType, 0)
            curRecogType = m_key;
        }
        break;
    case HWKEY_PREV:
        if (m_prev->state != 2) {
            m_prev->pm = &m_arrowPics[0][0];
            m_prev->state = 0;
        }
        break;
    case HWKEY_NEXT:
        if (m_next->state != 2) {
            m_next->pm = &m_arrowPics[1][0];
            m_next->state = 0;
        }
        break;
    default:
        return;
    }
    m_key = m_arrowKey = HWKEY_NONE;
    m_area = -1;
}

void IMHWFrame::clearStroke()
{
    for (int i = 0; i < m_pointCount; i++) {
        m_points[i].x = -1;
        m_points[i].y = -1;
    }
}

void IMHWFrame::setHWRegion(QRect *region)
{
    m_region->setLeft(region->left());
    m_region->setTop(region->top());
    m_region->setBottom(region->bottom());
    m_region->setRight(region->right());
}

int IMHWFrame::HWRE_LoadDict(unsigned char **dict)
{
    char path[256];
    FILE *fp;
    int size;
    unsigned char *data;

    memset(path, 0, sizeof(path));
    strcpy(path, getenv("OPIEDIR"));
    strcat(path, "/3rdParty/");
    strcat(path, "CHS_Unicode_LittleEndian.dic");
    fp = fopen(path, "rb");
    if (fp == NULL) {
        printf("+++ open hanwang .dic fail!\n");
        return -1;
    }
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    data = (unsigned char *)malloc(size);
    if (data == NULL) {
        printf("+++ hw: can't load dic\n");
        fclose(fp);
        return -2;
    }
    fread(data, 1, size, fp);
    fclose(fp);
    *dict = data;
    return 0;
}

void IMHWFrame::adjustFrame1(char *)
{
    if (s_adjust) {
        s_adjust = false;
        if (m_spandTimer->isActive())
            m_spandTimer->stop();
        m_spandTimer->start(400, true);
    }
}

QRect *IMHWFrame::getHWRegion()
{
    return m_region;
}

/* The recogniser's little-endian characters as QChars, high byte first. */
void IMHWFrame::ToLowHighSort(char *src, char *dst)
{
    int i = 0, j = 0;

    while (*(unsigned short *)(src + i) != 0) {
        dst[j++] = src[i + 1];
        dst[j++] = src[i];
        i += 2;
        m_page.count++;
    }
}

void IMHWFrame::setRecogType(unsigned long range)
{
    if (isKernelInited)
        attr.iRange = range;
}

int IMHWFrame::initpanel()
{
    m_last.setX(-1);
    m_last.setY(-1);
    m_unused3 = true;
    m_recogTimer = new QTimer;
    connect(m_recogTimer, SIGNAL(timeout()), this, SLOT(recognize()));
    m_spandTimer = new QTimer;
    connect(m_spandTimer, SIGNAL(timeout()), this, SLOT(slotSpandRect()));
    m_region = new QRect;
    m_points = new SamplePoint[MAX_POINTS];
    m_result = new char[RESULT_SIZE];
    m_sorted = new char[RESULT_SIZE];
    m_strokeEnd.x = -1;
    m_strokeEnd.y = 0;
    m_charEnd.x = -1;
    m_charEnd.y = -1;
    InitAllBuff();
    m_unusedPoints.resize(0);
    m_pointCount = 0;
    return initRecogKernel();
}

void IMHWFrame::recognize()
{
    if (m_pointCount == 0)
        return;
    addStrokeEnd();
    m_busy = true;
    if (recognize_kernel((unsigned short *)m_points, m_pointCount)) {
        m_isLegend = false;
        drawCandidateChars();
        SendKey(m_cands[(int)m_page.start].unicode(), false, true);
    } else {
        setGeometry(QRect(0, 240 - m_pm->height(), 320, m_pm->height()));
        m_ready = false;
        if (m_spandTimer->isActive())
            m_spandTimer->stop();
        m_spandTimer->start(400, true);
    }
    m_pointCount = 0;
    m_unusedPoints.resize(0);
    m_busy = false;
    printf("----recognize return \n\n");
}

int IMHWFrame::slot(int key)
{
    switch (key) {
    case HWKEY_STYLE:
        if (m_style == 0) {
            m_style = 1;
            m_pm = &m_panel[1][0];
            m_pmPressed = &m_panel[1][1];
            s_adjust = false;
            QRect r(0, 240 - m_pm->height(), 320, m_pm->height());
            setGeometry(r);
        } else if (m_style == 1) {
            m_style = 0;
            m_pm = &m_panel[0][0];
            m_pmPressed = &m_panel[0][1];
            s_adjust = true;
            QRect r(0, 0, 320, 240);
            setGeometry(r);
        }
        break;
    case HWKEY_CLOSE:
        break;
    case HWKEY_CHINESE:
        m_recogType = 3;
        setRecogType(m_recogType);
        break;
    case HWKEY_LOWER:
        m_recogType = HW_RANGE_LOWER;
        setRecogType(m_recogType);
        break;
    case HWKEY_UPPER:
        m_recogType = 0x20;
        setRecogType(m_recogType);
        break;
    case HWKEY_DIGIT:
        m_recogType = HW_RANGE_DIGIT;
        setRecogType(m_recogType);
        break;
    case HWKEY_SYMBOL:
        m_recogType = HW_RANGE_SYMBOL;
        setRecogType(m_recogType);
        break;
    case HWKEY_SPACE:
        SendKey(' ', false, true);
        break;
    case HWKEY_BACKSPACE:
        SendKey(Key_Backspace, false, false);
        break;
    case HWKEY_DELETE:
        SendKey(Key_Delete, false, false);
        break;
    case HWKEY_ENTER:
        SendKey(Key_Enter, false, true);
        break;
    case HWKEY_PREV:
        if (m_page.start != 0) {
            m_page.start -= m_page.pageStep;
            drawCandidateChars();
        }
        break;
    case HWKEY_NEXT:
        if (m_page.start + m_page.shown < m_page.count) {
            m_page.pageStep = m_page.shown;
            m_page.start += m_page.shown;
            drawCandidateChars();
        }
        break;
    case HWKEY_PAGE:
        if (m_writing) {
            if (m_area != 2)
                addAStrokeEnd();
            m_writing = false;
        }
        m_last.setX(-1);
        m_last.setY(-1);
        m_key = HWKEY_NONE;
        break;
    }
    return 0;
}

void IMHWFrame::mousePressEvent(QMouseEvent *e)
{
    int x = e->x();
    int y = e->y() - (height() - m_pm->height());

    if (m_style == 0 || m_style == 1) {
        if (!m_ready)
            return;
        if (m_style == 0 && QRect(0, 0, 321, 195).contains(e->x(), e->y())) {
            if (m_busy)
                return;
            m_writing = true;
            m_area = 0;
            m_recogTimer->stop();
            addStrokePoint(e->x(), e->y());
            if (m_last.x() != -1) {
                QPainter p(this);
                p.setPen(*m_pen);
                p.drawLine(m_last.x(), m_last.y(), e->x(), e->y());
            }
            m_last = e->pos();
        } else if (y <= KEYRECT(HWKEY_CLOSE, m_style).bottom && y >= KEYRECT(HWKEY_CLOSE, m_style).top) {
            if (IN_KEY(x, y, HWKEY_CLOSE, m_style)) {
                m_key = HWKEY_CLOSE;
            } else if (IN_KEY(x, y, HWKEY_PREV, m_style)) {
                if (m_prev->state != 2) {
                    m_prev->state = 1;
                    m_prev->pm = &m_arrowPics[0][1];
                    m_arrowKey = HWKEY_PREV;
                }
            } else if (IN_KEY(x, y, HWKEY_NEXT, m_style)) {
                if (m_next->state != 2) {
                    m_next->state = 1;
                    m_next->pm = &m_arrowPics[1][1];
                    m_arrowKey = HWKEY_NEXT;
                }
            }
        } else if (y >= KEYRECT(HWKEY_STYLE, m_style).top) {
            if (IN_KEY(x, y, HWKEY_STYLE, m_style))
                m_key = HWKEY_STYLE;
            else if (IN_KEY(x, y, HWKEY_CHINESE, m_style))
                m_key = HWKEY_CHINESE;
            else if (IN_KEY(x, y, HWKEY_LOWER, m_style))
                m_key = HWKEY_LOWER;
            else if (IN_KEY(x, y, HWKEY_UPPER, m_style))
                m_key = HWKEY_UPPER;
            else if (IN_KEY(x, y, HWKEY_DIGIT, m_style))
                m_key = HWKEY_DIGIT;
            else if (IN_KEY(x, y, HWKEY_SYMBOL, m_style))
                m_key = HWKEY_SYMBOL;
            else if (IN_KEY(x, y, HWKEY_GRAY, m_style))
                m_key = HWKEY_GRAY;
            else if (IN_KEY(x, y, HWKEY_SPACE, m_style))
                m_key = HWKEY_SPACE;
            else if (IN_KEY(x, y, HWKEY_DELETE, m_style))
                m_key = HWKEY_DELETE;
            else if (IN_KEY(x, y, HWKEY_BACKSPACE, m_style))
                m_key = HWKEY_BACKSPACE;
            else if (IN_KEY(x, y, HWKEY_ENTER, m_style))
                m_key = HWKEY_ENTER;
        }
        if (m_page.count != 0) {
            if (m_style == 0)
                y = e->y();
            selectCandidateChars(x, y);
        }
    }
    DRAW_KEY(m_pmPressed, m_key, 0)
}

void IMHWFrame::slotSpandRect()
{
    setGeometry(QRect(0, 0, 320, 240));
    m_ready = true;
}

void IMHWFrame::drawStrokes(QPainter *)
{
}

void IMHWFrame::selectDefaultChar()
{
    SendKey(m_cands[(int)m_page.start].unicode(), false, true);
}

void IMHWFrame::HWRE_FreeDict(unsigned char **dict)
{
    if (dict != NULL && *dict != NULL) {
        free(*dict);
        *dict = NULL;
    }
}

void IMHWFrame::initGlobal()
{
}

/* Returns the number of candidates. The copy of the trace is never freed. */
int IMHWFrame::recognize_kernel(unsigned short *trace, int points)
{
    unsigned short n;

    printf("---recognize_kernel: enter \n");
    memset(m_result, 0, 30);
    memset(m_sorted, 0, 30);
    char *copy = new char[points * sizeof(SamplePoint)];
    memset(copy, 0, points * sizeof(SamplePoint));
    memcpy(copy, trace, points * sizeof(SamplePoint));
    n = HWRecognize((SamplePoint *)copy, &attr, (ushort *)m_result);
    if (n != 0) {
        m_sel = 0;
        m_page.count = 0;
        ToLowHighSort(m_result, m_sorted);
        m_cands = QString((QChar *)m_sorted, n);
        m_page.start = 0;
        m_page.shown = 0;
        m_sel = 0;
    }
    printf("---recognize_kernel: return ret=%d\n", n);
    return n;
}

/* The painter is never deleted. */
void IMHWFrame::paintEvent(QPaintEvent *)
{
    if (s_firstPaint) {
        s_firstPaint = false;
        s_adjust = true;
        adjustFrame1(0);
    }
    QPainter *p = new QPainter(this);
    QPixmap pm(*m_pm);
    if (m_key != (int)curRecogType && m_key != HWKEY_CHINESE && m_key != HWKEY_LOWER &&
        m_key != HWKEY_UPPER && m_key != HWKEY_DIGIT && m_key != HWKEY_SYMBOL) {
        SET_RECT(m_rect, KEYRECT(curRecogType, m_style));
        bitBlt(&pm, m_rect.left, m_rect.top, m_pmPressed, m_rect.left, m_rect.top,
               m_rect.right - m_rect.left, m_rect.bottom - m_rect.top);
    }
    p->drawPixmap(1, height() - m_pm->height(), pm);
    drawCandidateChars();
}

void IMHWFrame::mouseMoveEvent(QMouseEvent *e)
{
    int x = e->x();
    int y = e->y();
    ushort border = 0;
    THWRect r;

    if (!m_writing)
        return;
    if ((int)m_pen->width() >= 3)
        border = m_pen->width() - 2;
    SET_RECT(r, KEYRECT(HWKEY_PAGE, m_area));
    r.left += border;
    r.right -= border;
    r.bottom -= border;
    if (x < r.left || x > r.right || y < r.top || y > r.bottom) {
        m_last = QPoint(-1, -1);
        return;
    }
    m_pos = QPoint(x, y);
    addStrokePoint(e->x(), e->y());
    if (m_last.x() != -1) {
        QPainter p(this);
        p.setPen(*m_pen);
        p.drawLine(m_last.x(), m_last.y(), e->x(), e->y());
    }
    m_last = QPoint(e->x(), e->y());
}

QSize IMHWFrame::sizeHint() const
{
    IMHWFrame *self = (IMHWFrame *)this;

    self->readConfigInfo();
    self->m_cands = "";
    self->m_sel = 0;
    self->m_page.start = 0;
    self->m_page.count = 0;
    self->m_page.shown = 0;
    self->m_busy = false;
    if (m_style == 0)
        s_firstPaint = true;
    return QSize(320, m_pm->height());
}

void drawButton(int)
{
}

void IMHWFrame::SendKey(unsigned short ch, bool associate, bool sent)
{
    m_sent = sent;
    emit signalSendChar(ch);
    if (m_style == 0) {
        setGeometry(QRect(0, 240 - m_pm->height(), 320, m_pm->height()));
        m_ready = false;
        if (m_spandTimer->isActive())
            m_spandTimer->stop();
        m_spandTimer->start(400, true);
    }
    uint shown = m_page.shown;
    if (associate && legend(ch))
        drawCandidateChars();
    else
        m_page.shown = shown;
}

/* The arrows, the pen, the second timer and the dictionary (HWRE_FreeDict() is not called)
 * are never freed. */
IMHWFrame::~IMHWFrame()
{
    if (m_recogTimer)
        delete m_recogTimer;
    delete m_region;
    if (m_points)
        delete[] m_points;
    if (m_result)
        delete[] m_result;
    if (m_sorted)
        delete[] m_sorted;
    UninitDataEngine();
    delete m_unusedAttr;
}

void IMHWFrame::charFeedback(QString s)
{
    if (m_sent) {
        m_sent = false;
        return;
    }
    char ch[3] = { 0 };
    *(unsigned short *)ch = s[0].unicode();
    /* The hint only gives the vendor's block order (a second epilogue). */
    if (__builtin_expect(legend(*(unsigned short *)ch), 0)) {
        m_sel = s[0];
        if (!m_sent)
            drawCandidateChars();
    }
}

/* Residual: 6 lines. The order of the operands of one compare (the loop constructing
 * m_panel) and the place of the store of m_next->state between its neighbours. */
IMHWFrame::IMHWFrame(QWidget *parent, const char *name, WFlags f)
    : QFrame(parent, name, f), m_unused1(0)
{
    setBackgroundMode(NoBackground);
    QString dir = getenv("OPIEDIR");
    m_panel[0][0] = QPixmap(dir + "/pics/np1000/neplayer/full_hw.png");
    m_panel[0][1] = QPixmap(dir + "/pics/np1000/neplayer/full_hw_clk.png");
    m_panel[1][0] = QPixmap(dir + "/pics/np1000/neplayer/full_hw_1.png");
    m_panel[1][1] = QPixmap(dir + "/pics/np1000/neplayer/full_hw_1_clk.png");
    m_arrowPics[0][0] = QPixmap(dir + "/pics/np1000/inputmethod/keyboard/previous.png");
    m_arrowPics[0][1] = QPixmap(dir + "/pics/np1000/inputmethod/keyboard/previous_clk.png");
    m_arrowPics[0][2] = QPixmap(dir + "/pics/np1000/inputmethod/keyboard/previous_clk_gry.png");
    m_arrowPics[1][0] = QPixmap(dir + "/pics/np1000/inputmethod/keyboard/next.png");
    m_arrowPics[1][1] = QPixmap(dir + "/pics/np1000/inputmethod/keyboard/next_clk.png");
    m_arrowPics[1][2] = QPixmap(dir + "/pics/np1000/inputmethod/keyboard/next_gry.png");
    m_prev = new THWArrow;
    m_prev->x = m_prev->y = 100;
    m_prev->state = 2;
    m_prev->pm = m_arrowPics[0] + 2;
    m_next = new THWArrow;
    m_next->x = 200;
    m_next->y = 100;
    m_next->pm = m_arrowPics[1] + 2;
    m_next->state = 2;
    m_arrowKey = HWKEY_NONE;
    m_writing = false;
    m_pen = new QPen;
    readConfigInfo();
    curRecogType = HWKEY_LOWER;
    m_recogType = HW_RANGE_LOWER;
    m_pm = &m_panel[0][0];
    m_key = HWKEY_NONE;
    m_style = 0;
    m_pmPressed = m_panel[0] + 1;
    m_cands = "";
    m_sel = 0;
    m_isLegend = false;
    m_ready = true;
    m_area = -1;
    connect(this, SIGNAL(signal(int)), this, SLOT(slot(int)));
    initpanel();
    m_unusedAttr = new THWAttribute;
    m_busy = false;
}

void IMHWFrame::readConfigInfo()
{
    Config cfg("hwsetting");
    int width, red, green, blue;

    cfg.setGroup("interval");
    m_interval = cfg.readNumEntry("value", 500);
    cfg.setGroup("lineWidth");
    width = cfg.readNumEntry("value", 2);
    cfg.setGroup("LineColor");
    red = cfg.readNumEntry("red", 255);
    green = cfg.readNumEntry("green", 0);
    blue = cfg.readNumEntry("blue", 0);
    m_pen->setColor(QColor(red, green, blue));
    m_pen->setWidth(width);
}

int IMHWFrame::initRecogKernel()
{
    if (isKernelInited)
        return 0;
    if (HWRE_LoadDict(&pRom) != 0) {
        isKernelInited = false;
        return -2;
    }
    attr.iRange = m_recogType;
    attr.pRam = pRam;
    attr.iCandidateNum = 15;
    attr.pRom = (char *)pRom;
    InitDataEngine();
    printf("+++ hanwang kernel init success\n");
    isKernelInited = true;
    return 0;
}

void IMHWFrame::drawCandidateChars()
{
    QPainter p(this);
    int y = height() - m_pm->height() + 21;
    QFont font;
    p.setFont(QFont(font.family(), 16));
    QFontMetrics fm = p.fontMetrics();
    if (s_charWidth == 0)
        s_charWidth = 16;
    QString s;
    QRect r;
    s = m_sel;
    QPixmap pm(QSize(22, 21));
    bitBlt(&pm, 0, 0, m_pm, CHAR_X, 0, 22, 21);
    p.drawPixmap(CHAR_X, y - 21, pm);
    if (m_sel.unicode() != 0)
        p.drawText(CHAR_X, y, s);
    pm.resize(173, fm.height() + 2);
    bitBlt(&pm, 0, 0, m_pm, FIRST_X, 0, 173, fm.height() + 3);
    p.drawPixmap(FIRST_X, y - 21, pm);
    m_page.shown = 0;
    p.setFont(QFont(font.family(), 16));
    int x = FIRST_X;
    for (int i = m_page.start; m_page.shown < 10 && i < m_page.count; i++) {
        fm.boundingRect(m_cands[(int)i]);       /* the result is not used */
        s = m_cands[(int)i];
        r = fm.boundingRect(s);
        if (x + s_charWidth >= 255)
            break;
        if ((int)i < 10)
            hanziRect[i] = QRect(x, y - 13, s_charWidth, r.height());
        p.drawText(x, y, s);
        x += s_charWidth + 1;
        s = "";
        m_page.shown++;
    }
    if (m_page.start != 0)
        m_prev->state = 0;
    else
        m_prev->state = 2;
    m_prev->pm = &m_arrowPics[0][m_prev->state];
    SET_RECT(m_rect, KEYRECT(HWKEY_PREV, m_prev->state));
    p.drawPixmap(m_rect.left + 1, m_rect.top + height() - m_pm->height(), *m_prev->pm);
    if (m_page.start + m_page.shown < m_page.count)
        m_next->state = 0;
    else
        m_next->state = 2;
    m_next->pm = &m_arrowPics[1][m_next->state];
    SET_RECT(m_rect, KEYRECT(HWKEY_NEXT, m_prev->state));
    p.drawPixmap(m_rect.left + 1, m_rect.top + height() - m_pm->height(), *m_next->pm);
}

void IMHWFrame::selectCandidateChars(int x, int y)
{
    for (int i = 0; i < m_page.shown; i++) {
        if (hanziRect[i].contains(x, y)) {
            m_sel = m_cands[(int)(i + m_page.start)];
            if (!m_isLegend)
                SendKey(Key_Backspace, false, false);   /* replaces the first candidate */
            SendKey(m_cands[(int)(i + m_page.start)].unicode(), true, true);
            break;
        }
    }
}

void IMHWFrame::adjustFrame(char *)
{
    setGeometry(QRect(0, 240 - m_pm->height(), 320, m_pm->height()));
    if (s_adjust) {
        s_adjust = false;
        if (m_spandTimer->isActive())
            m_spandTimer->stop();
        m_spandTimer->start(200, true);
    }
}

/* The associations of `ch` as the candidates; false: it has none. */
bool IMHWFrame::legend(unsigned short ch)
{
    char result[1024] = { 0 };
    char unused[1024] = { 0 };
    int n;

    memset(result, 0, sizeof(result));
    memset(unused, 0, sizeof(unused));
    char key[3] = { 0 };
    QChar c(ch);
    QConstString cs(&c, 1);
    QString s = cs.string();
    unsigned short gbk = *(unsigned short *)QTextCodec::codecForName("gbk")->fromUnicode(s).data();
    LianXiangImeApp(gbk, key, result);
    n = strlen(result) / 2;
    if (n <= 0)
        return false;
    m_isLegend = true;
    m_cands = QTextCodec::codecForName("gbk")->toUnicode(result);
    m_page.count = n;
    m_page.shown = 0;
    m_page.start = 0;
    return true;
}

void IMHWFrame::qcopReceive(const QCString &msg, const QByteArray &data)
{
    QDataStream stream(data, IO_ReadOnly);

    if (msg == "charFeedback(QString)") {
        QString s;
        stream >> s;
        charFeedback(s);
    }
}
