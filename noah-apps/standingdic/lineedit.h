/*
 * lineedit.h: LineEdit, a QLineEdit that takes the focus back when it
 * loses it. Part of standingdic's sources, but nothing in the binary creates
 * one (its constructors are there, unreferenced).
 *
 * Reconstructed from the vendor binary (sizeof 208); names are ours.
 */
#ifndef LINEEDIT_H
#define LINEEDIT_H

#include <qlineedit.h>

class LineEdit : public QLineEdit
{
    Q_OBJECT
public:
    LineEdit(QWidget *parent, const char *name = 0);
    ~LineEdit();

protected:
    bool event(QEvent *e);

private:
    bool m_bKeepFocus;              /* +0xcc set by the constructor */
};

#endif
