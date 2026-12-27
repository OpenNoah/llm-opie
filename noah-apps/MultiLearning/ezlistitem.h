// EZListItem: the bar of category buttons with an arrow button at each end.

#ifndef EZLISTITEM_H
#define EZLISTITEM_H

#include <qwidget.h>
#include <qmap.h>
#include <qpoint.h>
#include <qscrollview.h>
#include "ezitembtn.h"
#include "mybutton.h"

class EZListItem : public QWidget
{
    Q_OBJECT
public:
    EZListItem(bool arrows, bool horizontal, QWidget *parent = 0, const char *name = 0);
    ~EZListItem();
    // not used
    int count();
    void setVisibleCount(int count);
    void setSpace(int space);
    void setFlag2(bool on);
    void setFlag1(bool on);
    bool flag2();
    bool flag1();

    void leftKeyPress();
    void rightKeyPress();
    void setCurrentItemVisible();
    void insertItem(EZItembtn *item);
    void setCurrentItem(int index);

signals:
    void isSelected(EZItembtn *item);

public slots:
    void reNew();
    void leftbtnClicked();
    void rightbtnClicked();
    void initUI();
    void selectionChanged(int index);

protected:
    void focusInEvent(QFocusEvent *e);
    void keyPressEvent(QKeyEvent *e);

private:
    QMap<long, EZItembtn *> m_items;
    bool m_flag1;                   // RE: set, never read
    bool m_flag2;                   // RE: set, never read
    bool m_arrows;
    bool m_horizontal;
    int m_space;
    int m_visible;                  // the number of buttons shown
    QString m_path;
    int m_x;
    int m_y;
    int m_itemWidth;
    int m_itemHeight;
    int m_first;                    // the first button shown
    MyButton *m_right;
    MyButton *m_left;
    QScrollView *m_scroll;
    int m_count;
    EZItembtn *m_item;
    QPoint m_leftPos;
    QPoint m_scrollPos;
    QPoint m_rightPos;
};

#endif
