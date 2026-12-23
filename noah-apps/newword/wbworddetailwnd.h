/*
 * wbworddetailwnd.h: WBWordDetailWnd, a window for one word. Nothing in
 * newword opens it (WBWordListWnd shows the entry beside the list).
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's;
 * names are ours.
 */
#ifndef WBWORDDETAILWND_H
#define WBWORDDETAILWND_H

#include <nmqwidget.h>

class QTextView;

class WBWordDetailWnd : public NMQWidget
{
    Q_OBJECT
public:
    WBWordDetailWnd(QWidget *parent = 0, const char *name = 0);
    ~WBWordDetailWnd();
    void refresh();                 /* empty and not called; the name is ours (not in the binary) */

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    QTextView *m_view;              /* +0xc8 */
};

#endif
