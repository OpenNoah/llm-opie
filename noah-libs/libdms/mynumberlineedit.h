#ifndef MYNUMBERLINEEDIT_H
#define MYNUMBERLINEEDIT_H

#include <qlineedit.h>
#include <qstring.h>

class QKeyEvent;
class QWidget;

class MyNumberLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    MyNumberLineEdit(QString, QWidget *parent = 0, const char *name = 0);
    MyNumberLineEdit(QWidget *parent = 0, const char *name = 0);
    virtual ~MyNumberLineEdit();
    virtual void keyPressEvent(QKeyEvent *);
};

#endif
