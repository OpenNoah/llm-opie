#ifndef MYTOOLBAR_H
#define MYTOOLBAR_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qwidget.h>

class QChildEvent;
class QGList;
class QObject;

class MyToolBar : public QWidget
{
    Q_OBJECT
public:
    MyToolBar(QWidget *parent = 0, const char *name = 0);
    virtual ~MyToolBar();
    virtual void childEvent(QChildEvent *);
    int setChildNo(QObject *, int);
    void saveOldChildren();
    int getNewChild();
    int *childButton(int);
    int buttonChildNum();
    void init();
    void setCanAddCustom(int);

signals:
    void widgetChildInserted(QWidget *);
    void widgetChildRemoved(QWidget *);
    void widgetChildShow(QWidget *);
    void widgetChildHide(QWidget *);

public:
    bool                    m_153;    // only written
    int                     m_156;
    QGList *                m_160;
};

#endif
