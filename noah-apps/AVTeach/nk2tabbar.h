#ifndef NK2TABBAR_H
#define NK2TABBAR_H

#include <qwidget.h>
#include <qstring.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qmap.h>
#include <qpoint.h>
#include <qscrollview.h>
#include <qbutton.h>

/* ---- NK2TabButton — the tab-strip arrow button (QButton-derived) ---- */

class NK2TabButton : public QButton
{
public:
    NK2TabButton(const QString& normal, const QString& clickedName,
                 const QString& gray, QWidget* parent = 0,
                 const char* name = 0);

    ~NK2TabButton() {}

    void drawButton(QPainter*);

private:
    QImage  m_imgNormal;   /* +172 — nk2LoadPixmap(normal) when the
                            * name is not a genuine null */
    QImage  m_imgClicked;  /* +176 — nk2LoadPixmap(clickedName) when
                            * not null */
    QImage  m_imgGray;     /* +180 — nk2LoadPixmap(gray) ALWAYS */
    QString m_str184;
};

#include "nk2tabitem.h"

/* ---- NK2TabBar ---- */

class QHBoxLayout;

// RE: unlike the NK2TabBar of VLP, the tabs may have different widths, and the buttons are there only when they are needed
class NK2TabBar : public QWidget
{
    Q_OBJECT
public:
    NK2TabBar(QWidget* parent = 0, const char* name = 0);
    ~NK2TabBar();

    void appendItem(QString& text);
    void insertItem(NK2TabItem* item);
    void setCurrentItem(int item);
    int  count();
    void leftKeyPress();
    void rightKeyPress();

public slots:
    void reNew();
    void leftbtnClicked();
    void rightbtnClicked();
    void initUI();
    void selectionChanged(int);

signals:
    void isSelected(NK2TabItem*);
    void selected(int);

protected:
    void keyPressEvent(QKeyEvent*);
    void focusInEvent(QFocusEvent*);

private:
    QMap<long, NK2TabItem*> m_map;
    int m_spacing;
    int m_first;                /* the first item shown */
    NK2TabButton* m_right;
    NK2TabButton* m_left;
    QScrollView* m_scroll;
    int m_count;
    NK2TabItem* m_item;
    int m_current;
    QHBoxLayout* m_layout;
};

#endif /* NK2TABBAR_H */
