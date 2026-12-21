/*
 * listbox.h: NTListBox, the headword list of newtech's word list and
 * Chinese->English entry windows: a QListBox that reports Up/Down key
 * releases as signals and ignores Page Up/Page Down.
 *
 * Reconstructed from the vendor binary; no members of its own.
 */
#ifndef LISTBOX_H
#define LISTBOX_H

#include <qlistbox.h>

class NTListBox : public QListBox
{
    Q_OBJECT
public:
    NTListBox(QWidget *parent = 0, const char *name = 0);
    ~NTListBox();

protected:
    bool event(QEvent *e);

signals:
    void keyUp();
    void keyDown();
};

#endif
