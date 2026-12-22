#ifndef MYTOOLBAR_H
#define MYTOOLBAR_H

// MyToolBar: the hidden holder of an NK2 window's title-bar buttons. Its NK2SkinButton
// children are the custom title buttons; inserting or removing one is reported to the
// window. The search apps' revision (VLE: noah-apps/VLE/mytoolbar.h).

#include <qwidget.h>
#include <qobjectlist.h>

class NK2SkinButton;

class MyToolBar : public QWidget
{
    Q_OBJECT
public:
    MyToolBar(QWidget *parent = 0, const char *name = 0);
    ~MyToolBar();

    void setCanAddCustom(int i);
    int buttonChildNum();
    NK2SkinButton *childButton(int no);
    int setChildNo(QObject *child, int no);
    // Unreferenced in the vendor binary (not in its dynamic symbol table).
    QObject *getNewChild();
    void saveOldChildren();

protected:
    virtual void childEvent(QChildEvent *e);

private:
    void init();

    char         m_flag;            // set to 0 by init(), never read
    int          m_canAddCustom;
    QObjectList *m_childList;

signals:
    void widgetChildInserted(QWidget *);
    void widgetChildRemoved(QWidget *);
    void widgetChildShow(QWidget *);
    void widgetChildHide(QWidget *);
};

#endif // MYTOOLBAR_H
