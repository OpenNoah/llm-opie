#ifndef MSTHEMELOOKINGBACK_H
#define MSTHEMELOOKINGBACK_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qstring.h>

class QWidget;

class MSThemeLookingback : public NMQDialog
{
    Q_OBJECT
public:
    MSThemeLookingback(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MSThemeLookingback();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);

signals:
    void saveThemeClicked();
};

#endif
