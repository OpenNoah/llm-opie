#ifndef STUDYWND_H
#define STUDYWND_H

#include <stdint.h>
#include "avt.h"
#include "nk2dialog.h"

class NK2TabBar;
class QHBox;

// A lesson: a page for each part of it (film, texts, exercises)
class StudyWnd : public NK2Dialog
{
    Q_OBJECT
public:
    StudyWnd(tagDir *dir, QWidget *parent = 0, const char *name = 0);
    ~StudyWnd();

private slots:
    void procSelectTab(int no);

private:
    void initUI();
    void initTabBar();

    NK2TabBar *m_tabBar;
    intptr_t *m_pages;                          // QWidget *
    QHBox *m_box;
    tagDir *m_dir;
    int m_current;
};

#endif
