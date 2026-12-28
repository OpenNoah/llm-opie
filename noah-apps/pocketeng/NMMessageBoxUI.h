#ifndef NMMESSAGEBOXUI_H
#define NMMESSAGEBOXUI_H

#include "NMFullscreenDialog.h"

struct NMMessageBoxUIPrivate;

// "Deleting, please wait"
class NMMessageBoxUI : public NMFullscreenDialog
{
    Q_OBJECT
public:
    NMMessageBoxUI();
    ~NMMessageBoxUI();

protected:
    bool event(QEvent *e);

private:
    NMMessageBoxUIPrivate *d;
};

#endif
