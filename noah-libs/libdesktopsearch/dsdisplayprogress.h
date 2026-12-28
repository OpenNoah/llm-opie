// libdesktopsearch.so (np1501): "the file library is being updated", with a button to stop. np1501/notes/60-system-programs.md
#ifndef DSDISPLAYPROGRESS_H
#define DSDISPLAYPROGRESS_H

#include <qlabel.h>
#include <nmqdialog.h>
#include "nk2skinbutton.h"

class DSDisplayProgress : public NMQDialog
{
    Q_OBJECT
public:
    DSDisplayProgress(QWidget *parent = 0, const char *name = 0);
    ~DSDisplayProgress();
    void init();

public slots:
    void closeProgress();

protected:
    void timerEvent(QTimerEvent *);
    void paintEvent(QPaintEvent *);

private:
    QLabel *m_label;
    QLabel *m_progress;
    NK2SkinButton *m_cancel;
    int m_percent;
};

#endif
