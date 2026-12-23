/*
 * wblistbox.h: WBListBox, the list of words (a list box with a margin of 8
 * pixels above and below).
 *
 * Reconstructed from the vendor binary.
 */
#ifndef WBLISTBOX_H
#define WBLISTBOX_H

#include <qlistbox.h>

class WBListBox : public QListBox
{
    Q_OBJECT
public:
    WBListBox(QWidget *parent = 0, const char *name = 0);
    ~WBListBox();
};

#endif
