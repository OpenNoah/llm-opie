#ifndef MSSUBJECTTHEMEMARKING_H
#define MSSUBJECTTHEMEMARKING_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qstring.h>
#include <iostream>

class QCloseEvent;
class QKeyEvent;
class QWidget;

class MSSubjectThemeMarking : public NMQDialog
{
    Q_OBJECT
public:
    MSSubjectThemeMarking(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MSSubjectThemeMarking();
    virtual void keyPressEvent(QKeyEvent *);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual void closeEvent(QCloseEvent *);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);

signals:
    void saveThemeClicked();
};

#endif
