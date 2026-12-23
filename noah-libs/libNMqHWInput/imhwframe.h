/*
 * imhwframe.h: IMHWFrame of libNMqHWInput, the panel for handwriting along the bottom of
 * the screen: a strip with the character set keys, the candidates and the page arrows,
 * and, with the full screen style, the page above it to write on.
 */
#ifndef IMHWFRAME_H
#define IMHWFRAME_H

#include <qframe.h>
#include <qpixmap.h>
#include <qstring.h>
#include <qcstring.h>
#include <qarray.h>
#include <qrect.h>
#include "../nminputmethod/libtouch-handpanal/chshw.h"

class QTimer;
class QPen;

struct THWRect {
    short left, top, right, bottom;     /* the last pixels included */
};

/* A page arrow. */
struct THWArrow {
    short x, y;         /* set, not read */
    int unused;
    QPixmap *pm;        /* the picture for the state */
    int state;          /* 0 up, 1 pressed, 2 gray */
};

struct THWCandidates {
    THWCandidates() { count = 0; start = 0; shown = 0; pageStep = 0; }

    uint count;
    uint start;         /* the first one shown */
    uint shown;
    uint pageStep;      /* the length of the page left with the "next" arrow */
};

class IMHWFrame : public QFrame
{
    Q_OBJECT
public:
    /* In the class: the programs have a WORD of their own. */
    typedef unsigned short WORD;

    IMHWFrame(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~IMHWFrame();
    QSize sizeHint() const;

    void setHWRegion(QRect *region);
    QRect *getHWRegion();

    static uint curRecogType;           /* the character set key that is down, 1..5 */
    static bool isKernelInited;
    static QRect fullRegion;

signals:
    void signal(int key);
    void signalSendChar(WORD ch);       /* a character, or a Qt::Key_* code */
    void key(ushort, ushort, ushort, bool, bool);

protected slots:
    int slot(int key);
    void recognize();
    void selectDefaultChar();
    void charFeedback(QString s);
    void qcopReceive(const QCString &msg, const QByteArray &data);
    void slotSpandRect();

protected:
    void paintEvent(QPaintEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void mouseMoveEvent(QMouseEvent *e);

private:
    void initGlobal();
    int initpanel();
    int initRecogKernel();
    void readConfigInfo();
    static void setRecogType(unsigned long range);
    int HWRE_LoadDict(unsigned char **dict);
    void HWRE_FreeDict(unsigned char **dict);
    int recognize_kernel(unsigned short *trace, int points);
    void ToLowHighSort(char *src, char *dst);
    void addStrokePoint(short x, short y);
    void addAStrokeEnd();
    void addStrokeEnd();
    void clearStroke();
    void drawStrokes(QPainter *p);
    void drawCandidateChars();
    void selectCandidateChars(int x, int y);
    bool legend(unsigned short ch);
    void SendKey(unsigned short ch, bool associate, bool sent);
    void adjustFrame(char *);
    void adjustFrame1(char *);

    SamplePoint *m_points;      /* the character being written, MAX_POINTS */
    SamplePoint m_strokeEnd;
    SamplePoint m_charEnd;
    int m_pointCount;
    QPoint m_last;              /* the pen's last place, (-1, -1): up */
    QArray<QPoint> m_unusedPoints;
    int m_recogType;            /* HW_RANGE_*: what the recogniser looks for */
    bool m_busy;                /* recognising */
    QPixmap m_panel[3][2];      /* full screen, strip, not used; normal, keys pressed */
    QPixmap m_arrowPics[4][3];  /* previous, next, not used; by THWArrow.state */
    QPixmap *m_pmPressed;       /* of m_panel, for the style */
    QPixmap *m_pm;
    QPixmap m_unusedPic1, m_unusedPic2, m_unusedPic3, m_unusedPic4, m_unusedPic5;
    int m_unused1;
    THWRect m_rect;             /* the key being drawn */
    int m_arrowKey;             /* the arrow pressed or -1 */
    THWArrow *m_prev;
    THWArrow *m_next;
    bool m_writing;             /* the pen is down on the page */
    int m_unused2[3];
    int m_style;                /* 0 full screen, 1 the strip only */
    int m_key;                  /* the key pressed or -1 */
    int m_area;                 /* the style whose page is written on, or -1 */
    QPoint m_pos;               /* set, not read */
    QTimer *m_recogTimer;       /* the pen was up long enough: recognize() */
    QTimer *m_spandTimer;       /* back to the full screen: slotSpandRect() */
    QRect *m_region;
    bool m_unused3;
    bool m_sent;                /* the next charFeedback() is of our own character */
    bool m_isLegend;            /* the candidates are associations */
    bool m_ready;               /* the panel has its full size */
    char *m_result;             /* the recogniser's characters */
    char *m_sorted;             /* the same as QChars */
    QString m_cands;
    QChar m_sel;                /* the last character, shown on the left */
    int m_interval;             /* ms from the last stroke to recognize() */
    QPen *m_pen;
    THWAttribute *m_unusedAttr;
    THWCandidates m_page;
};

#endif
