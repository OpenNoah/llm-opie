/*
 * nmfollowlist.h: two widgets left and right of a shared vertical scroll
 * bar, with a "search..." label shown while waiting, 176 bytes.
 */
#ifndef NMFOLLOWLIST_H
#define NMFOLLOWLIST_H

#include <qwidget.h>
#include "nmcommondefs.h"

class QLabel;
class QGridLayout;
class QScrollBar;

class NMFollowList : public QWidget
{
    Q_OBJECT
public:
    /* Vendor quirk: rows and cols are not used (the grid is 1 x 3). */
    NMFollowList(QWidget *parent, int rows, int cols, const char *name = 0, WFlags f = 0);
    ~NMFollowList();
    void setWaitingText(const QString &text);
    void setWaitingTextVisble(bool visible);
    int getScrollBarValue();
    void setScrollBarValue(int value);
    void initScrollBar(int max, int pageStep);
    void setWidget(QWidget *w, E_FollowlistLayoutFlag flag);

    /* Ours: eedic and abbrevdic set the scroll bar's maximum. */
    QScrollBar *scrollBar() const { return m_scrollBar; }

signals:
    void scrollBarValueChanged(int);

#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent *);
#endif

private:
    QWidget *m_left;                    /* +0x9c */
    QWidget *m_right;                   /* +0xa0 */
    QLabel *m_waitLabel;                /* +0xa4 */
    QGridLayout *m_layout;              /* +0xa8 */
    QScrollBar *m_scrollBar;            /* +0xac */
};

#endif
