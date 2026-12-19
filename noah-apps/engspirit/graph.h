/*
 * graph.h: the vendor's pixmap-skinned widgets and the NFBI resource file
 * (vendor TU 0x61fd10..0x62f21c; moc TU 0x6b3490..0x6b4d98).
 *
 *   GraphScrollBar     scroll bar drawn from arrow / track / slider pixmaps
 *                      (QWidget + QRangeControl).
 *   GraphListViewItem  one row of a GraphListView: up to 10 columns, each a
 *                      QString or a QPixmap.
 *   GraphListView      list of GraphListViewItems with a GraphScrollBar.
 *   GraphPushButton    push button drawn from normal / down / disabled
 *                      pixmaps, with optional frame animation.
 *   NfbinFile          "NFBI" resource file: a table of offsets followed by
 *                      the entries (images, strings).
 *   qpixmap_get_effect copy of a pixmap rectangle, inverted or greyed.
 *
 * Several members are never called through the GOT, so they are not in the
 * vendor's .dynsym and their names are ours (marked "name ours").
 */
#ifndef GRAPH_H
#define GRAPH_H

#include <qwidget.h>
#include <qpushbutton.h>
#include <qrangecontrol.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qcolor.h>
#include <qstring.h>
#include <qvaluelist.h>
#include <stdio.h>

class QTimer;
class NfbinFile;

/* size 536 */
class GraphScrollBar : public QWidget, public QRangeControl
{
    Q_OBJECT
public:
    GraphScrollBar(QWidget *parent = 0, const char *name = 0);
    GraphScrollBar(int orientation, QWidget *parent = 0, const char *name = 0);
    ~GraphScrollBar();

    virtual void setOrientation(int o);
    int orientation() const;                    /* name ours */

    int minValue() const;
    int maxValue() const;
    int lineStep() const;
    int pageStep() const;
    int value() const;
    void setMinValue(int v);
    void setMaxValue(int v);
    void setLineStep(int v);
    void setPageStep(int v);

    int getArrowWidth();
    void setArrowPixmap(const char *arrow1, const char *arrow2);
    void setArrowPixmap(const QPixmap *p1, int x1, int y1, int w1, int h1,
                        const QPixmap *p2, int x2, int y2, int w2, int h2);
    void setTrackPixmap(const char *file, QPixmap *p, int x, int y, int w, int h);
    void setSliderPixmap(const char *file);
    void setSliderPixmap(const QPixmap &p, int x, int y, int w, int h);

public slots:
    void setValue(int v);
private slots:
    void doAutoRepeat();
    void startAutoTimer();

signals:
    void valueChanged(int v);

protected:
    virtual void valueChange();
    void paintEvent(QPaintEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void mouseMoveEvent(QMouseEvent *e);

    int judgeClickArea(int x, int y);
    void init();
    void generateArrow1PixmapFromImage(QImage &img);
    void generateArrow2PixmapFromImage(QImage &img);
    void generateArrow2PixmapFromArrow1();

    int m_needInit;             /* 0xbc */
    int m_orientation;          /* 0xc0: 1 vertical, else horizontal */
    QPixmap *m_arrow1;          /* 0xc4 up / left arrow */
    QPixmap *m_arrow1Down;      /* 0xc8 */
    QPixmap *m_arrow1Off;       /* 0xcc */
    QPixmap *m_arrow2;          /* 0xd0 down / right arrow */
    QPixmap *m_arrow2Down;      /* 0xd4 */
    QPixmap *m_arrow2Off;       /* 0xd8 */
    QPixmap *m_slider;          /* 0xdc */
    char m_trackFile[256];      /* 0xe0 */
    QPixmap *m_track;           /* 0x1e0 */
    int m_pressArea;            /* 0x1e4: 0 none, 1 arrow1, 2 arrow2, 3 track, 4 slider */
    int m_slideSpace;           /* 0x1e8 */
    int m_arrow2X;              /* 0x1ec */
    int m_arrow2Y;              /* 0x1f0 */
    int m_sliderMinX;           /* 0x1f4 */
    int m_sliderMaxX;           /* 0x1f8 */
    int m_sliderMinY;           /* 0x1fc */
    int m_sliderMaxY;           /* 0x200 */
    int m_sliderX;              /* 0x204 */
    int m_sliderY;              /* 0x208 */
    int m_pressOffset;          /* 0x20c */
    int m_autoRepeat;           /* 0x210 */
    QTimer *m_timer;            /* 0x214 */
};

/* One column of a GraphListViewItem. */
struct GraphListViewColumn
{
    int type;                   /* 0 empty, 1 QString, 2 QPixmap */
    union {
        void *data;
        QString *str;
        QPixmap *pix;
    };
};

/* size 8 */
class GraphListViewItem
{
public:
    GraphListViewItem();
    GraphListViewItem(int columns);
    GraphListViewItem(const GraphListViewItem &other);
    ~GraphListViewItem();
    GraphListViewItem &operator=(const GraphListViewItem &other);

    int getColumnNum() const;
    GraphListViewColumn *getColumn(int i) const;
    void fill(int i, QPixmap &p);
    void fill(int i, QString s);
    void freeItems();
    void copyItem(const GraphListViewItem &other);

private:
    int m_columnNum;
    GraphListViewColumn *m_columns;
};

/* size 332 */
class GraphListView : public QWidget
{
    Q_OBJECT
public:
    GraphListView(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~GraphListView();

    void setGeometry(int x, int y, int w, int h);
    void setGeometry(const QRect &r);
    void setVbarGeometry(int x, int y, int w, int h);
    void setListMargin(int x, int y);
    void setLineMargin(int x, int y);
    void setLineHeight(int h);
    void setColumnWidth(int column, int w);
    void setForeColor(QColor c);
    void setBackColor(QColor c);                /* name ours */
    void setHiForeColor(QColor c);
    void setHiBackColor(QColor c);
    void setListBackgroundPixmap(const QPixmap &p, int x, int y, int w, int h);
    void setListTilePixmap(const QPixmap &p, int x, int y, int w, int h); /* name ours */
    void setListTilePixmap(const char *file);   /* name ours */
    void setVBarArrowPixmap(const QPixmap *p1, int x1, int y1, int w1, int h1,
                            const QPixmap *p2, int x2, int y2, int w2, int h2);
    void setVBarArrowPixmap(const char *arrow1, const char *arrow2); /* name ours */
    void setVBarTrackPixmap(const QPixmap &p, int x, int y, int w, int h);
    void setVBarTrackPixmap(const char *file);  /* name ours */
    void setVBarSliderPixmap(const QPixmap &p, int x, int y, int w, int h);
    void setVBarSliderPixmap(const char *file); /* name ours */

    void append(const GraphListViewItem &item);
    GraphListViewItem *getItem(int i);
    int getStartLine();
    int getFoucsIndex();
    bool setFocusIndex(int i);

public slots:
    void clear();
    void setStartLine(int line);
    void addLine();
    void subLine();

signals:
    void clicked(GraphListViewItem *item, int row, int column);

protected:
    void paintEvent(QPaintEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void init();

    bool m_needInit;            /* 0x99, in QWidget's tail padding */
    GraphScrollBar *m_vbar;     /* 0x9c */
    int m_x, m_y, m_w, m_h;     /* 0xa0 */
    int m_vbarX, m_vbarY, m_vbarW, m_vbarH; /* 0xb0 */
    int m_pageLines;            /* 0xc0: whole lines that fit */
    int m_showLines;            /* 0xc4: lines drawn (incl. a partial one) */
    QPixmap *m_tilePixmap;      /* 0xc8 */
    QPixmap *m_bgPixmap;        /* 0xcc */
    int m_focusIndex;           /* 0xd0 */
    bool m_hasForeColor;        /* 0xd4 */
    QColor m_foreColor;         /* 0xd8 */
    bool m_hasBackColor;        /* 0xe0 */
    QColor m_backColor;         /* 0xe4 */
    bool m_hasHiForeColor;      /* 0xec */
    QColor m_hiForeColor;       /* 0xf0 */
    bool m_hasHiBackColor;      /* 0xf8 */
    QColor m_hiBackColor;       /* 0xfc */
    int m_pressLine;            /* 0x104 */
    int m_startLine;            /* 0x108 */
    int m_lineHeight;           /* 0x10c */
    int m_lineMarginX;          /* 0x110 */
    int m_lineMarginY;          /* 0x114 */
    int m_listMarginX;          /* 0x118 */
    int m_listMarginY;          /* 0x11c */
    int m_columnWidth[10];      /* 0x120 */
    QValueList<GraphListViewItem> m_items; /* 0x148 */
};

/* size 204 */
class GraphPushButton : public QPushButton
{
    Q_OBJECT
public:
    GraphPushButton(QWidget *parent = 0, const char *name = 0);
    GraphPushButton(const QString &text, QWidget *parent = 0, const char *name = 0); /* not exported */
    ~GraphPushButton();

    void setTextFlags(int flags);               /* name ours */
    void setPixmap(const QPixmap &p);
    void setStatusPixmap(int flags, const QPixmap *p0, int x0, int y0, int w0, int h0,
                         const QPixmap *p1, int x1, int y1, int w1, int h1,
                         const QPixmap *p2, int x2, int y2, int w2, int h2);
    void setStatusPixmap(const QPixmap *p0, int x0, int y0, int w0, int h0,
                         const QPixmap *p1, int x1, int y1, int w1, int h1,
                         const QPixmap *p2, int x2, int y2, int w2, int h2);
    void setStatusPixmap(int flags, const char *normal, const char *down, const char *off);
    void setStatusPixmap(const char *normal, const char *down, const char *off); /* not exported */
    void setStatusPixmap(NfbinFile &f, int flags, int normal, int down, int off);
    void invertOnOffPixmap();
    void appendAniPixmap(const QPixmap &p);     /* name ours */
    void startAni();                            /* name ours */

private slots:
    void changeButtonAniFrame();

protected:
    void paintEvent(QPaintEvent *e);

    int m_textFlags;            /* 0xb0 */
    QPixmap *m_normal;          /* 0xb4 */
    QPixmap *m_down;            /* 0xb8 */
    QPixmap *m_off;             /* 0xbc */
    int m_aniFrame;             /* 0xc0 */
    QValueList<QPixmap> m_aniPixmaps; /* 0xc4 */
    QTimer *m_aniTimer;         /* 0xc8 */
};

/* size 12 */
class NfbinFile
{
public:
    NfbinFile(const char *file);
    ~NfbinFile();
    bool isOpen();                              /* name ours */
    int getCount();                             /* name ours */
    int getIdLen(int id);
    int getIdContent(int id, char *buf, int size); /* name ours */
    QString getIdContentString(int id);
    QPixmap *getIdContentPointer(int id);
    QPixmap getIdContent(int id);

private:
    int m_count;
    FILE *m_fp;
    int *m_offsets;             /* m_count + 1 entries */
};

QPixmap *qpixmap_get_effect(const QPixmap &src, int effect, int x, int y, int w, int h);

#endif
