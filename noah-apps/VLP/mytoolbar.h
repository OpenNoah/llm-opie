#ifndef MYTOOLBAR_H
#define MYTOOLBAR_H

#include <qwidget.h>
#include <qobjectlist.h>

class NK2SkinButton;

class MyToolBar : public QWidget
{

    Q_OBJECT
public:
    MyToolBar(QWidget *parent = 0, const char *name = 0);
    ~MyToolBar();

    NK2SkinButton *childButton(int no);
    int  buttonChildNum();
    void setCanAddCustom(int);
    int  setChildNo(QObject *child, int no);   /* vendor returns int (-1 err / count) */
    QObject *newChild();                       /* uncalled; name ours */
    void saveChildren();                       /* uncalled; name ours */

protected:

    virtual void childEvent(QChildEvent *e);

private:

    void init();

    char         m_flag153;      /* +153 vendor; init = 0; semantics TBD */
    int          m_canAddCustom; /* +156 vendor; setCanAddCustom */
    QObjectList *m_childList;    /* +160 vendor; init = new; dtor = delete */

signals:
    void widgetChildInserted(QWidget*);
    void widgetChildRemoved(QWidget*);
    void widgetChildShow(QWidget*);
    void widgetChildHide(QWidget*);

};

extern const int SYSTEM_BUTTON_WIDTH;    /* 32 */
extern const int SYSTEM_BUTTON_HEIGHT;   /* 19 */
extern const int USER_BUTTON_WIDTH;      /* 20 */
extern const int USER_BUTTON_HEIGHT;     /* 20 */
extern const int MENU_BUTTON_WIDTH;      /* 33 */
extern const int MENU_BUTTON_HEIGHT;     /* 20 */
extern const int TITLE_BUTTON_SPACE;     /* 1 */
extern const int YI_FONT_HEIGHT;         /* 15 */
extern const int YI_FONT_WIDTH;          /* 21 */

#endif /* MYTOOLBAR_H */