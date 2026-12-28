// An icon view that reports the keys for its pictures (libtutorship.so).
#ifndef CICONVIEW_H
#define CICONVIEW_H

#include <qiconview.h>

class CIconView : public QIconView
{
    Q_OBJECT
public:
    CIconView(QWidget *parent = 0, const char *name = 0) : QIconView(parent, name) {}

signals:
    void signal_return();
    void signal_enter(QIconViewItem *item);

protected:
    void keyPressEvent(QKeyEvent *e);
};

#endif
