#ifndef VBARLIST_H
#define VBARLIST_H

#include <qwidget.h>
#include <qlist.h>
#include <qcolor.h>
#include <qstring.h>
#include <qpixmap.h>

// One line of the list
class VBarListItem
{
public:
    enum Type { Plain = 0, Help = 1, Level = 2 };

    QColor color() const { return m_color; }
    QColor barColor() const { return m_barColor; }

    int m_icon;             // index into the icon list, -1: none
    QColor m_color;         // background
    QColor m_barColor;      // the bar in front of it
    float m_ratio;          // length of the bar, 0..1
    QString m_text;
    int m_reserved;         // RE: not used in this library
    int m_type;
    unsigned int m_level;   // Level: 0 (D-) to 11 (A+)
    int m_trend;            // Level: -1 no result yet, 1 up, 2 same, 3 down
};

class VBarListPrivate;

class VBarList : public QWidget
{
    Q_OBJECT
public:
    VBarList(QList<VBarListItem> &items, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~VBarList();
    void setIconList(QList<QPixmap> *icons);

public slots:
    void scrollUp();
    void scrollDown();
    void animate();
    void refresh();

signals:
    void clicked(int index);
    void helpClicked(int index);

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);

private:
    QPixmap *m_itemBg;
    QList<QPixmap> *m_icons;
    int m_count;
    int m_first;
    int m_visible;
    VBarListPrivate *d;
    QList<VBarListItem> &m_items;
};

#endif
