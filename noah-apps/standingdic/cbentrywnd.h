/*
 * cbentrywnd.h: CBEntryWnd, the start window of 常备词典 (standingdic):
 * six painted buttons, one per list (proverbs, personal names, place
 * names, irregular verbs, prefixes, suffixes), with a hand marker for the
 * keyboard. Choosing one opens its dictionary file and the input window.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 208); names are ours.
 */
#ifndef CBENTRYWND_H
#define CBENTRYWND_H

#include <nmqwidget.h>
#include "cbfont.h"
#include "cbglobal.h"

class CBEntryWnd : public NMQWidget
{
    Q_OBJECT
public:
    CBEntryWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~CBEntryWnd();

#ifdef NOAH_HOST_RESIZE
    /* A larger window: the background stretches, the menu keeps its size,
       in the middle; the handlers go on in the device's coordinates. */
private:
    QPoint menuPos() const { return QPoint((width() - 320) / 2, (height() - 214) / 2); }
    void repaint(int x, int y, int w, int h, bool erase)
    {
        const QPoint o = menuPos();
        QWidget::repaint(x + o.x(), y + o.y(), w, h, erase);
    }
    void paintLarge(QPainter &p);

#endif
protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);

protected slots:
    void closeEvent(QCloseEvent *e);
    void YanyuButtonClicked();          /* 1. proverbs (谚语) */
    void YingmeiButtonClicked();        /* 2. personal names (英美人名) */
    void CountryButtonClicked();        /* 3. place names */
    void VerbButtonClicked();           /* 4. irregular verbs */
    void WordHeadButtonClicked();       /* 5. prefixes */
    void WordTrailButtonClicked();      /* 6. suffixes */

private:
    int m_unused;                   /* +0xc8 set to -1, never read */
    int m_cur;                      /* +0xcc the current button, 0..5 */
};

#endif
