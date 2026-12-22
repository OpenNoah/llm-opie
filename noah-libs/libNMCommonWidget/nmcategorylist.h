/*
 * nmcategorylist.h: a grid of text buttons (two columns, 25-pixel rows)
 * chosen by pen or arrow keys, 220 bytes.
 */
#ifndef NMCATEGORYLIST_H
#define NMCATEGORYLIST_H

#include <qframe.h>
#include <qstringlist.h>
#include <qpixmap.h>

class NMCategoryList : public QFrame
{
    Q_OBJECT
public:
    NMCategoryList(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NMCategoryList();
    void append(const QString &text);
    void clear();

signals:
    void pressed(int index);

protected:
    void keyReleaseEvent(QKeyEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void drawContents(QPainter *p);

private:
    QStringList m_items;                /* +0xbc */
    QPixmap m_hand;                     /* +0xc0: marks the current item */
    int m_cols;                         /* +0xd0: 2 */
    int m_current;                      /* +0xd4: -1 none */
    int m_pressed;                      /* +0xd8: pen-pressed item, -1 none */
};

#endif
