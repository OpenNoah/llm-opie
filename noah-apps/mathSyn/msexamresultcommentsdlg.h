#ifndef MSEXAMRESULTCOMMENTSDLG_H
#define MSEXAMRESULTCOMMENTSDLG_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qstring.h>
#include <iostream>

class QWidget;

class MSExamResultCommentsDlg : public NMQDialog
{
    Q_OBJECT
public:
    MSExamResultCommentsDlg(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MSExamResultCommentsDlg();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
};

#endif
