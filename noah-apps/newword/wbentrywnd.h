/*
 * wbentrywnd.h: WBEntryWnd, the start window of 生词库 (newword): two painted
 * buttons, the English and the Chinese word book, with a hand marker for the
 * keyboard.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's;
 * names are ours.
 */
#ifndef WBENTRYWND_H
#define WBENTRYWND_H

#include <nmqwidget.h>

class WBEntryWnd : public NMQWidget
{
    Q_OBJECT
public:
    WBEntryWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~WBEntryWnd();

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);

protected slots:
    void closeEvent(QCloseEvent *e);
    void englishButtonClicked();
    void chineseButtonClicked();

private:
    int m_unused;                   /* +0xc8 not used */
    int m_cur;                      /* +0xcc the marked button, -1: English, 0: Chinese */
    int m_unused2;                  /* +0xd0 not used */
};

#endif
