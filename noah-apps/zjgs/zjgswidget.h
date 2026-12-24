/*
 * zjgswidget.h: ZJGSWidget, a box for the words.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef ZJGSWIDGET_H
#define ZJGSWIDGET_H

#include <qwidget.h>

class ZJGSWidget : public QWidget
{
    Q_OBJECT
public:
    ZJGSWidget(QWidget *parent, const char *name, WFlags f);

    /* The part of the parent's background behind the box. */
    virtual void drawBackgroundPixmap();

private:
    QWidget *m_parent;                      /* +156 */
};

#endif
