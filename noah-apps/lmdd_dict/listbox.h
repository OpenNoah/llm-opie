/*
 * listbox.h: LmddListBox, the list box of the attribute list window
 * (LmddListDlg). It leaves the up/down and page keys to the window: their
 * release is told by keyUp()/keyDown().
 *
 * Reconstructed from the vendor binary.
 */
#ifndef LISTBOX_H
#define LISTBOX_H

#include <qlistbox.h>

class LmddListBox : public QListBox
{
    Q_OBJECT
public:
    LmddListBox(QWidget *parent = 0, const char *name = 0);
    ~LmddListBox();

protected:
    bool event(QEvent *e);

signals:
    void keyUp();
    void keyDown();
};

#endif
