#ifndef VIEWSHEET_H
#define VIEWSHEET_H

#include <stdint.h>
#include <qwidget.h>
#include "avt.h"

class AVTNoteWidget;
class QVBox;
struct tagAvxInfo;

tagAvxInfo *GetAvxByDir(tagDir *dir);

// Texts, with the marks of the user
class ViewSheet : public QWidget
{
    Q_OBJECT
public:
    ViewSheet(tagDir *dir, QWidget *parent = 0, const char *name = 0);
    ~ViewSheet();

protected slots:
    void procSelectTab(int no);
    void procLoadData(T_Dir *dir, int no);

private:
    tagDir *m_dir;
    int m_unused;
    QVBox *m_box;
    intptr_t *m_pages;                          // AVTNoteWidget *
    int m_current;
};

#endif
