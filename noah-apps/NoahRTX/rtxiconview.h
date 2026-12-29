// Pictures in a grid, by pages
#ifndef RTXICONVIEW_H
#define RTXICONVIEW_H

#include "nk2pub.h"
#include <qimage.h>
#include <qlabel.h>
#include <qlist.h>
#include <qscrollbar.h>
#include <qwidget.h>

class RTXIconItem : public QLabel
{
    Q_OBJECT
public:
    RTXIconItem(QWidget *parent = 0, const char *name = 0);
    ~RTXIconItem();

    void setIcon(QImage &img);
    void setIcon(QPixmap &pm);
    QImage *icon();
    void setDown(bool on);

signals:
    void clicked();

protected:
    void drawContents(QPainter *p);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);

private:
    QImage *m_icon;
    QImage *m_normal;
    QImage *m_focus;
    bool m_down;
};

class RTXIconView : public QWidget
{
    Q_OBJECT
public:
    RTXIconView(QWidget *parent = 0, const char *name = 0);
    ~RTXIconView();

    void addItem(QImage &img);
    void addItem(QPixmap &pm);
    RTXIconItem *item(int index);
    void clear();
    void setIconWidth(int w);
    void setIconHeight(int h);
    void setMargin(int margin);
    void setSpacing(int spacing);

signals:
    void clicked(int index);
    void clicked(RTXIconItem *item);

protected:
    void paintEvent(QPaintEvent *e);
    void resizeEvent(QResizeEvent *e);

private slots:
    void nextPage();
    void priorPage();
    void showPage();
    void procPage(int page);
    void procClickedItem();

private:
    void initUI();
    void doLayout();

    QList<RTXIconItem> m_items;
    QScrollBar *m_scrollBar;
    int m_scroll;               // more than one page
    int m_spacing;
    int m_margin;
    int m_current;              // first item of the page
    int m_iconWidth;
    int m_iconHeight;
    int m_columns;
    int m_perPage;
    int m_rows;
};

#endif
