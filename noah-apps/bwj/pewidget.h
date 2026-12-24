#ifndef PEWIDGET_H
#define PEWIDGET_H

#include <qwidget.h>

// A widget whose focus can be moved from outside.
class PEWidget : public QWidget
{
    Q_OBJECT
public:
    PEWidget(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~PEWidget();

    bool focusNextPrevChild(bool next);
};

#endif
