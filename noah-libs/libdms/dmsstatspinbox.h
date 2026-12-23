#ifndef DMSSTATSPINBOX_H
#define DMSSTATSPINBOX_H

#include <qspinbox.h>

class QWidget;

class DMSStatSpinBox : public QSpinBox
{
    Q_OBJECT
public:
    DMSStatSpinBox(QWidget *parent = 0, const char *name = 0);
    DMSStatSpinBox(int, int, int, QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatSpinBox();
};

#endif
