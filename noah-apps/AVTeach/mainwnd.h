#ifndef MAINWND_H
#define MAINWND_H

#include <qiconview.h>
#include "nmqmainwindow.h"

// The five subjects, when the program is started without one
class MainWnd : public NMQMainWindow
{
    Q_OBJECT
public:
    MainWnd(QWidget *parent = 0, const char *name = 0);
    ~MainWnd();

public slots:
    void procIconViewItemClicked(QIconViewItem *);

private:
    void initUI();
    void initIconView();

    QIconView *m_iconView;
};

#endif
