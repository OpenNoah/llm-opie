#ifndef VROUNDCORNERLABEL_H
#define VROUNDCORNERLABEL_H

#include <qwidget.h>

class VRoundcornerLabelPrivate;

// RE: never finished by the vendor, paints nothing
class VRoundcornerLabel : public QWidget
{
    Q_OBJECT
public:
    VRoundcornerLabel(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~VRoundcornerLabel();

protected:
    void paintEvent(QPaintEvent *e);

private:
    VRoundcornerLabelPrivate *d;
};

#endif
