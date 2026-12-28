#ifndef MSSCROLLVIEW_H
#define MSSCROLLVIEW_H

#include <qscrollview.h>
#include <qpixmap.h>
#include <qpoint.h>
#include <qstring.h>
#include <qpen.h>
#include <qcolor.h>
#include <qpointarray.h>

class QMouseEvent;
class QPainter;
class QResizeEvent;
class QWidget;

class MSScrollView : public QScrollView
{
    Q_OBJECT
public:
    MSScrollView(QWidget *parent = 0, const char *name = 0);
    ~MSScrollView();
    virtual void contentsMouseReleaseEvent(QMouseEvent *);
    int saveContents(QString, QString);
    void bitBltRect(int, int, int, int);
    void scrollToEnd();
    void setDrawArg(int, int);
    void setPen(const QPen &);
    void reloadArg();
    bool increaseContentHeight(int);
    bool loadPixmap(QString);
    virtual void drawContents(QPainter *, int, int, int, int);
    void updateViewport();
    void clear();
    QColor background() const { return m_background; }
    virtual void resizeEvent(QResizeEvent *);
    virtual void contentsMouseMoveEvent(QMouseEvent *);
    virtual void contentsMousePressEvent(QMouseEvent *);

signals:
    void ArgChanged(int, int);

public:
    int m_iTool;
    int m_iWidth;
    QPoint m_press;
    QPen m_pen;
    QColor m_background;
    bool m_bChanged;
    QPointArray m_points;
    QPixmap *m_pPixmap;
};

#endif
