#ifndef MYBUTTON_H
#define MYBUTTON_H
#include <qpushbutton.h>
#include <qstring.h>

extern QString g_pPath;

// vendor: without Q_OBJECT, so toggleSlots() is no slot and the connect() in the constructor fails
class MyButton : public QPushButton
{
public:
    MyButton(QString text, QWidget *parent, const char *name = 0);

    void toggleSlots(bool on);

protected:
    void drawButton(QPainter *p);
};

#endif
