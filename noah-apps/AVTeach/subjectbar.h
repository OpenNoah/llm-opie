#ifndef SUBJECTBAR_H
#define SUBJECTBAR_H

#include <qtabbar.h>

// Not used
class SubjectBar : public QTabBar
{
    Q_OBJECT
public:
    SubjectBar(QWidget *parent = 0, const char *name = 0);
    ~SubjectBar();
};

#endif
