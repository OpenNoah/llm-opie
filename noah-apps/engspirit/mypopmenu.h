/*
 * mypopmenu.h: myPopMenu, a pop-up menu of myButton items (vendor TU
 * 0x5ac5b0..0x5ad1e0, moc TU 0x6a3df0..0x6a4740).
 */
#ifndef MYPOPMENU_H
#define MYPOPMENU_H

#include <qwidget.h>

class myButton;

/* size 156 */
class myPopMenu : public QWidget
{
    Q_OBJECT
public:
    myPopMenu(QWidget *parent);
    myPopMenu(QWidget *parent, const char *back);  /* never called; signature a guess */
    ~myPopMenu();
    void pop_up(int x, int y);
    myButton *insertItem(int x, int y, int w, int h, const char *normal,
                         const char *press, const char *disable, bool enable,
                         void *data);
signals:
    void clicked(void *data);
};

#endif
