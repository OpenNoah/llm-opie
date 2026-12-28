#ifndef XPLIST_H
#define XPLIST_H

#include <qlist.h>
#include <qpixmap.h>
#include <qstring.h>
#include <qwidget.h>
#include "avt.h"

class QPainter;
class QScrollBar;

class XPListItem
{
public:
    XPListItem(QString &text);
    ~XPListItem();
    bool isSingle();
    bool isExpand();
    int height();
    void setRect(QRect &r);
    XPListItem *GetListItemByPos(QPoint &pos);
    void drawItem(QPainter *p, int state);

    QString m_text;
    QList<XPListItem> m_child;
    bool m_expand;
    int m_height;
    XPListItem *m_parent;
    tagDir *m_dir;
    QPixmap m_pixmap;
    QRect m_rect;
};

// A tree that looks like the side pane of a Windows XP folder
class XPList : public QWidget
{
    Q_OBJECT
public:
    XPList(QWidget *parent = 0);
    ~XPList();
    void addItem(XPListItem *item);
    void addItem(QString &text);

signals:
    void clicked(XPListItem *);

protected slots:
    void procDoLayout();
    void procAdjustPos();
    void procScroll();

protected:
    void paintEvent(QPaintEvent *);
    void resizeEvent(QResizeEvent *);
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);
#ifdef NOAH_HOST_PORT
    bool m_pressed;                     // m_current, a single item
#endif

private:
    QList<XPListItem> m_items;
    bool m_layout;
    QScrollBar *m_scrollBar;
    int m_itemHeight;
    XPListItem *m_current;
};

#endif
