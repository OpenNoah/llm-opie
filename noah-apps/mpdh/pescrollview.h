#ifndef PESCROLLVIEW_H
#define PESCROLLVIEW_H

#include <qscrollview.h>

// A scroll view whose focus can be moved from outside.
class PEScrollView : public QScrollView
{
    Q_OBJECT
public:
    PEScrollView(QWidget *parent = 0, const char *name = 0, WFlags f = 0);

    bool focusNextPrevChild(bool next);
};

#endif
