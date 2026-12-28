#ifndef MSTEXTVIEWERDIALOG_H
#define MSTEXTVIEWERDIALOG_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qstring.h>

class MSTextView;
class QKeyEvent;
class QWidget;

class MSTextViewerDialog : public NMQDialog
{
    Q_OBJECT
public:
    MSTextViewerDialog(bool, QWidget *parent = 0, const char *name = 0);
    ~MSTextViewerDialog();
    virtual void keyReleaseEvent(QKeyEvent *);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    void iniView();
    virtual QString GetButtonTip(WindowDecorationInterface::Button);

signals:
    void RequestPrev();
    void RequestNext();

public:
    MSTextView *m_pView;
    int m_iReserved;
};

#endif
