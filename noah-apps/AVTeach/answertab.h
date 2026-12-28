#ifndef ANSWERTAB_H
#define ANSWERTAB_H

#include <stdint.h>
#include <qwidget.h>
#include "avt.h"

class AnswerSheet;
class QVBox;

// Exercises, a page for each kind
class AnswerTab : public QWidget
{
    Q_OBJECT
public:
    AnswerTab(tagDir *dir, QWidget *parent = 0, const char *name = 0);
    ~AnswerTab();

protected slots:
    void procSelectTab(int no);
    void procLoadData(T_Dir *dir, int no);

private:
    tagDir *m_dir;
    int m_unused;
    QVBox *m_box;
    intptr_t *m_pages;                          // AnswerSheet *
    int m_current;
};

#endif
