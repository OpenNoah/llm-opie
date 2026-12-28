#ifndef PREPAREUI_H
#define PREPAREUI_H

#include "NMFullscreenDialog.h"

struct PrepareUIPrivate;

// Shown while the packages are searched for the first time
class PrepareUI : public NMFullscreenDialog
{
    Q_OBJECT
public:
    PrepareUI();
    ~PrepareUI();

protected:
    bool event(QEvent *e);

private slots:
    void buildDb();
    void searchNFlash();

private:
    PrepareUIPrivate *d;
};

#endif
