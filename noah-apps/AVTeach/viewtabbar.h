#ifndef VIEWTABBAR_H
#define VIEWTABBAR_H

#include <qtabbar.h>

// Tabs that look like links
class ViewTabBar : public QTabBar
{
    Q_OBJECT
public:
    ViewTabBar(QWidget *parent = 0, const char *name = 0);
    ~ViewTabBar();

protected:
    void paint(QPainter *p, QTab *tab, bool selected) const;
    void paintLabel(QPainter *p, const QRect &r, QTab *tab, bool selected) const;
    void paintEvent(QPaintEvent *);
    void updateMask();
};

#endif
