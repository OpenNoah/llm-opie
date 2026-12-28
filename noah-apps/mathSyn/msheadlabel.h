#ifndef MSHEADLABEL_H
#define MSHEADLABEL_H

#include <qlabel.h>
#include <qimage.h>
#include <qpixmap.h>
#include <qcolor.h>

class QMouseEvent;
class QPaintEvent;
class QWidget;
class QPainter;

class MSLabel : public QLabel
{
    Q_OBJECT
public:
    MSLabel(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    virtual void setEnabled(bool);
    void setBackgroundPixmap(QPixmap);
    void setBackgroundColor(QColor);
    virtual void mouseReleaseEvent(QMouseEvent *);
    virtual void mousePressEvent(QMouseEvent *);
    virtual void drawContents(QPainter *);

signals:
    void clicked();

public:
    int m_iState;
    QPixmap m_pixmap;
    QColor m_color;
    bool m_bPress;
    bool m_bEnabled;
    int m_iSetCount;
};

class MSHeadLabel : public QLabel
{
    Q_OBJECT
public:
    MSHeadLabel(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    virtual void mousePressEvent(QMouseEvent *);
    void reLoadMap(QImage, int, int, int, int);
    void setMap(QPixmap);
    void setInfo(int level, int sex) { m_iLevel = level; m_iSex = sex; }
    virtual void paintEvent(QPaintEvent *);

signals:
    void clicked();

public:
    QPixmap m_pixmap;
    QImage m_image;
    bool m_bImage;
    int m_iX;
    int m_iY;
    int m_iW;
    int m_iH;
    int m_iLevel;
    int m_iSex;
};

#endif
