#ifndef TVFRAMELABEL_H
#define TVFRAMELABEL_H

// TVFrameLabel: a QLabel with a one-pixel frame in the text colour.

#include <qlabel.h>

class TVFrameLabel : public QLabel
{
    Q_OBJECT
public:
    TVFrameLabel(const QString &text, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    TVFrameLabel(QWidget *parent = 0, const char *name = 0, WFlags f = 0);

protected:
    virtual void paintEvent(QPaintEvent *e);
};

#endif
