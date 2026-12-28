// A box for the words of the sorting exercise.

#ifndef WDJKWIDGET_H
#define WDJKWIDGET_H

#include <qwidget.h>

class WDJKWidget : public QWidget
{
    Q_OBJECT
public:
    WDJKWidget(QWidget *parent, const char *name, WFlags f);

    // The part of the parent's background behind the box.
    virtual void drawBackgroundPixmap();
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent *) { drawBackgroundPixmap(); }
#endif

private:
    QWidget *m_parent;
};

#endif
