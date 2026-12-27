#ifndef MYTOOLBAR_H
#define MYTOOLBAR_H

// MyToolBar: the hidden holder of an NK2 window's title-bar buttons. Its NK2SkinButton
// children are the custom title buttons; inserting or removing one is reported to the
// window, mouse events are passed to it. The state that belongs to the NK2Window of this
// directory: a QToolBar.

#include <qmainwindow.h>
#include <qtoolbar.h>
#include <qobjectlist.h>

class NK2SkinButton;

class MyToolBar : public QToolBar
{
    Q_OBJECT
public:
    MyToolBar(QMainWindow *parent = 0, const char *name = 0);
    // Not used.
    MyToolBar(const QString &label, QMainWindow *mainWindow, QMainWindow::ToolBarDock dock = QMainWindow::Top,
              bool newLine = FALSE, const char *name = 0);
    MyToolBar(const QString &label, QMainWindow *mainWindow, QWidget *parent,
              bool newLine = FALSE, const char *name = 0, WFlags f = 0);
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
    virtual void mousePressEvent(QMouseEvent *e);
    virtual void mouseMoveEvent(QMouseEvent *e);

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
