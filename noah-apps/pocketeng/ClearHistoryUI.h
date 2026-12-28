#ifndef CLEARHISTORYUI_H
#define CLEARHISTORYUI_H

#include "NMFullscreenDialog.h"

class ClearHistoryControl;
struct ClearHistoryUIPrivate;

// Which records to clear
class ClearHistoryUI : public NMFullscreenDialog
{
    Q_OBJECT
public:
    ClearHistoryUI(ClearHistoryControl *control);
    ~ClearHistoryUI();

private slots:
    void procClose();
    void procConfirm();
    void procCancel();

private:
    ClearHistoryControl *m_control;
    ClearHistoryUIPrivate *d;
};

#endif
