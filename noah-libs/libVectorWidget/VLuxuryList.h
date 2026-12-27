#ifndef VLUXURYLIST_H
#define VLUXURYLIST_H

#include <qwidget.h>
#include <qlist.h>

class VLuxuryListPrivate;

// The lion of the AGG example "alpha_mask" as a widget
class VLuxuryList : public QWidget
{
    Q_OBJECT
public:
    VLuxuryList(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~VLuxuryList();

protected:
    void paintEvent(QPaintEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseMoveEvent(QMouseEvent *e);

private:
    VLuxuryListPrivate *d;
};

#endif
